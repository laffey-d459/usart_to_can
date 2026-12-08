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
    .CAN_TXFP = DISABLE, // 报文 ID 越小，越优先发送

    // 500k
    .CAN_BS1 = CAN_BS1_13tq,
    .CAN_BS2 = CAN_BS2_4tq,
    .CAN_SJW = CAN_SJW_1tq,
    .CAN_Prescaler = 4,
};
CAN_FilterInitTypeDef can_filter_initstruct[4] = {
    [0] = {
        .CAN_FilterNumber = 0,
        .CAN_FilterMode = CAN_FilterMode_IdMask,
        .CAN_FilterScale = CAN_FilterScale_16bit,
        .CAN_FilterIdHigh = 0x0000,
        .CAN_FilterIdLow = 0x0000,
        .CAN_FilterMaskIdHigh = 0x0000,
        .CAN_FilterMaskIdLow = 0x0000,
        .CAN_FilterFIFOAssignment = CAN_Filter_FIFO0,
        .CAN_FilterActivation = ENABLE,
    },
    [1] = {
        .CAN_FilterNumber = 1,
        .CAN_FilterMode = CAN_FilterMode_IdMask,
        .CAN_FilterScale = CAN_FilterScale_16bit,
        .CAN_FilterIdHigh = 0x0000,
        .CAN_FilterIdLow = 0x0000,
        .CAN_FilterMaskIdHigh = 0x0000,
        .CAN_FilterMaskIdLow = 0x0000,
        .CAN_FilterFIFOAssignment = CAN_Filter_FIFO0,
        .CAN_FilterActivation = DISABLE,
    },
    [2] = {
        .CAN_FilterNumber = 2,
        .CAN_FilterMode = CAN_FilterMode_IdMask,
        .CAN_FilterScale = CAN_FilterScale_16bit,
        .CAN_FilterIdHigh = 0x0000,
        .CAN_FilterIdLow = 0x0000,
        .CAN_FilterMaskIdHigh = 0x0000,
        .CAN_FilterMaskIdLow = 0x0000,
        .CAN_FilterFIFOAssignment = CAN_Filter_FIFO0,
        .CAN_FilterActivation = DISABLE,
    },
    [3] = {
        .CAN_FilterNumber = 3,
        .CAN_FilterMode = CAN_FilterMode_IdMask,
        .CAN_FilterScale = CAN_FilterScale_16bit,
        .CAN_FilterIdHigh = 0x0000,
        .CAN_FilterIdLow = 0x0000,
        .CAN_FilterMaskIdHigh = 0x0000,
        .CAN_FilterMaskIdLow = 0x0000,
        .CAN_FilterFIFOAssignment = CAN_Filter_FIFO0,
        .CAN_FilterActivation = DISABLE,
    },
};

/// @brief can 初始化
/// @param void
/// @return void
void bsp_can_init(void)
{
    CAN_Init(CAN1, &can_initstruct);

    for (size_t i = 0; i < sizeof(can_filter_initstruct) / sizeof(can_filter_initstruct[0]); i++)
    {
        CAN_FilterInit(&can_filter_initstruct[i]);
    }

    CAN_ITConfig(CAN1, CAN_IT_FMP0, ENABLE);
    CAN_ITConfig(CAN1, CAN_IT_TME, ENABLE);
}

/// @brief can 发送消息（标准帧）
/// @param id 标准帧 ID，范围 0 ~ 0x7FF
/// @param buf 待发数据存放缓冲区指针
/// @param len 数据长度，范围 0 ~ 8
/// @retval 0~3 代表邮箱号, 发送成功
/// @retval 0xFF 代表邮箱已满, 发送失败
uint8_t can_send_msg(uint32_t id, uint8_t *buf, uint8_t len)
{
    CanTxMsg TxMsg;
    TxMsg.StdId = id;
    TxMsg.ExtId = 0;
    TxMsg.IDE = CAN_ID_STD;
    TxMsg.RTR = CAN_RTR_DATA;
    TxMsg.DLC = len;
    memcpy(TxMsg.Data, buf, len);
    return CAN_Transmit(CAN1, &TxMsg);
}

/// @brief  CAN 读取 FIFO0 接收到的报文（标准帧）
/// @param  p_id 收到的标准帧 ID 存放缓存区指针
/// @param  buf 接收数据存放缓冲区指针
/// @param  p_len 收到的数据长度存放缓存区指针
/// @retval 0 代成功读到报文
/// @retval 1 FIFO0 无报文
uint8_t can_receive_fifo0(uint32_t *p_id, uint8_t *buf, uint8_t *p_len)
{
    CanRxMsg RxMsg;

    if (CAN_MessagePending(CAN1, CAN_FIFO0) == 0)
    {
        return 1;
    }

    CAN_Receive(CAN1, CAN_FIFO0, &RxMsg);
    *p_id = RxMsg.StdId;
    *p_len = RxMsg.DLC;
    memcpy(buf, RxMsg.Data, *p_len);

    return 0;
}
