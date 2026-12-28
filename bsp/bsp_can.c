#include "bsp_can.h"
#include <string.h>
#include "stm32f10x_can.h"

CAN_InitTypeDef can_initstruct = {
    .CAN_Mode = CAN_Mode_Normal,
    .CAN_TTCM = DISABLE, // 事件触发
    .CAN_ABOM = ENABLE,  // 进入 Bus-Off 后，硬件自动尝试恢复
    .CAN_AWUM = DISABLE, // 保留
    .CAN_NART = DISABLE, // 发送失败自动重发
    .CAN_RFLM = ENABLE,  // FIFO满时，丢弃新报文
    .CAN_TXFP = ENABLE,  // 先入邮箱先发

    // 500k
    .CAN_BS1 = CAN_BS1_13tq,
    .CAN_BS2 = CAN_BS2_4tq,
    .CAN_SJW = CAN_SJW_1tq,
    .CAN_Prescaler = 4,
};
uint16_t can_filter_enable = 0x0001;
canid_filter_config_t can_filter_config[CAN_FILTER_BANK_NUM] = {0};

/// @brief 把软件寄存器格式的过滤项（ID + 掩码）转换成 bxCAN 的 16 位过滤项
/// @param id 寄存器格式的 ID：bit10~bit0 = CANID、bit15~bit11 保留
/// @param mask 寄存器格式的掩码，位段与 id 相同
/// @param reg_id 输出的过滤项 ID 值
/// @param reg_mask 输出的过滤项掩码值
/// @note 转换时强制 IDE 、RTR 位参与匹配且 ID 中为 0，只有标准数据帧能被命中
static void can_filter_item_convert(uint16_t id, uint16_t mask, uint16_t *reg_id, uint16_t *reg_mask)
{
    *reg_id = (uint16_t)(((uint32_t)(id & 0x07FF) << 5) & (~((uint32_t)1 << 4)) & (~((uint32_t)1 << 3)));
    *reg_mask = (uint16_t)(((uint32_t)(mask & 0x07FF) << 5) | ((uint32_t)1 << 4) | ((uint32_t)1 << 3));
}

/// @brief 按当前配置初始化 14 个过滤器组
/// @param void
/// @return void
static void can_filter_apply(void)
{
    CAN_FilterInitTypeDef t_filter_initstruct = {
        .CAN_FilterNumber = 0,
        .CAN_FilterMode = CAN_FilterMode_IdMask,
        .CAN_FilterScale = CAN_FilterScale_16bit,
        .CAN_FilterIdHigh = 0x0000,
        .CAN_FilterIdLow = 0x0000,
        .CAN_FilterMaskIdHigh = 0x0000,
        .CAN_FilterMaskIdLow = 0x0000,
        .CAN_FilterFIFOAssignment = CAN_Filter_FIFO0,
        .CAN_FilterActivation = DISABLE,
    };
    for (uint8_t i = 0; i < CAN_FILTER_BANK_NUM; i++)
    {
        t_filter_initstruct.CAN_FilterNumber = i;

        can_filter_item_convert(can_filter_config[i].filter_id_low, can_filter_config[i].filter_id_low_mask,
                                &t_filter_initstruct.CAN_FilterIdLow, &t_filter_initstruct.CAN_FilterMaskIdLow);
        can_filter_item_convert(can_filter_config[i].filter_id_high, can_filter_config[i].filter_id_high_mask,
                                &t_filter_initstruct.CAN_FilterIdHigh, &t_filter_initstruct.CAN_FilterMaskIdHigh);

        t_filter_initstruct.CAN_FilterActivation = ((can_filter_enable & (uint16_t)(1U << i)) != 0) ? ENABLE : DISABLE;

        CAN_FilterInit(&t_filter_initstruct);
    }
}

/// @brief can 初始化
/// @param void
/// @return void
void bsp_can_init(void)
{
    CAN_Init(CAN1, &can_initstruct);

    can_filter_apply();

    CAN_ITConfig(CAN1, CAN_IT_FMP0, ENABLE);
    CAN_ITConfig(CAN1, CAN_IT_TME, ENABLE);
}

/// @brief CAN 发送标准帧
/// @param buf 待发数据存放缓冲区指针
/// @retval 0 发送成功
/// @retval 1 发送失败
/// @note buf 大小必须不小于 10;
/// @note 格式：CANID[11 : 0]+长度[15 : 12]+数据1[23 : 16]+...+数据8[79: 72];
uint8_t bsp_can_send_std(uint8_t *buf)
{
    if ((CAN1->TSR & CAN_TSR_TME0) != CAN_TSR_TME0)
    {
        return 1;
    }

    uint32_t StdId = buf[0] | ((buf[1] & 0x70) << 4);
    CAN1->sTxMailBox[0].TIR &= 0x01;
    CAN1->sTxMailBox[0].TIR |= ((StdId << 21) |
                                CAN_RTR_DATA);

    uint32_t DLC = buf[1] & 0x0F;
    CAN1->sTxMailBox[0].TDTR &= (uint32_t)0xFFFFFFF0;
    CAN1->sTxMailBox[0].TDTR |= DLC;

    CAN1->sTxMailBox[0].TDLR = ((buf[2 + 3] << 24) |
                                (buf[2 + 2] << 16) |
                                (buf[2 + 1] << 8) |
                                (buf[2 + 0]));
    CAN1->sTxMailBox[0].TDHR = ((buf[2 + 7] << 24) |
                                (buf[2 + 6] << 16) |
                                (buf[2 + 5] << 8) |
                                (buf[2 + 4]));

    CAN1->sTxMailBox[0].TIR |= 0x01;

    return 0;
}

/// @brief CAN 读取接收到的标准帧
/// @param buf 存放读取的数据的缓冲区
/// @retval 0 成功读到报文
/// @retval 1 FIFO0 无报文
/// @note buf 大小必须不小于 10;
/// @note 格式：CANID[11 : 0]+长度[15 : 12]+数据1[23 : 16]+...+数据8[79: 72];
uint8_t bsp_can_rece_std(uint8_t *buf)
{
    if ((uint8_t)(CAN1->RF0R & (uint32_t)0x03) == 0)
    {
        return 1;
    }

    uint32_t StdId = (uint32_t)0x000007FF & (CAN1->sFIFOMailBox[CAN_FIFO0].RIR >> 21);
    uint8_t DLC = (uint8_t)0x0F & CAN1->sFIFOMailBox[CAN_FIFO0].RDTR;
    buf[0] = StdId & 0xFF;
    buf[1] = ((StdId >> 4) & 0x70) | (DLC & 0x0F);
    buf[2 + 0] = (uint8_t)0xFF & CAN1->sFIFOMailBox[CAN_FIFO0].RDLR;
    buf[2 + 1] = (uint8_t)0xFF & (CAN1->sFIFOMailBox[CAN_FIFO0].RDLR >> 8);
    buf[2 + 2] = (uint8_t)0xFF & (CAN1->sFIFOMailBox[CAN_FIFO0].RDLR >> 16);
    buf[2 + 3] = (uint8_t)0xFF & (CAN1->sFIFOMailBox[CAN_FIFO0].RDLR >> 24);
    buf[2 + 4] = (uint8_t)0xFF & CAN1->sFIFOMailBox[CAN_FIFO0].RDHR;
    buf[2 + 5] = (uint8_t)0xFF & (CAN1->sFIFOMailBox[CAN_FIFO0].RDHR >> 8);
    buf[2 + 6] = (uint8_t)0xFF & (CAN1->sFIFOMailBox[CAN_FIFO0].RDHR >> 16);
    buf[2 + 7] = (uint8_t)0xFF & (CAN1->sFIFOMailBox[CAN_FIFO0].RDHR >> 24);
    CAN1->RF0R |= CAN_RF0R_RFOM0;

    return 0;
}
