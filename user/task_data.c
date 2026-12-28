#include "task_data.h"
#include "task_com.h"
#include "block_ring_buf.h"
#include "soft_register.h"

uint16_t VirtAddVarTab[VADDR_TOTAL] = {
    VADDR_VERSION,
    VADDR_DEVICE_ADDR,
    VADDR_USART_BAUND,
    VADDR_CAN_CLOCK_PSC,
    VADDR_CAN_BIT_TIME,
    VADDR_CAN_FILTER_ENABLE,
    VADDR_CANID_FILTER0_ID1,
    VADDR_CANID_FILTER0_ID1_MASK,
    VADDR_CANID_FILTER0_ID2,
    VADDR_CANID_FILTER0_ID2_MASK,
    VADDR_CANID_FILTER1_ID1,
    VADDR_CANID_FILTER1_ID1_MASK,
    VADDR_CANID_FILTER1_ID2,
    VADDR_CANID_FILTER1_ID2_MASK,
    VADDR_CANID_FILTER2_ID1,
    VADDR_CANID_FILTER2_ID1_MASK,
    VADDR_CANID_FILTER2_ID2,
    VADDR_CANID_FILTER2_ID2_MASK,
    VADDR_CANID_FILTER3_ID1,
    VADDR_CANID_FILTER3_ID1_MASK,
    VADDR_CANID_FILTER3_ID2,
    VADDR_CANID_FILTER3_ID2_MASK,
    VADDR_CANID_FILTER4_ID1,
    VADDR_CANID_FILTER4_ID1_MASK,
    VADDR_CANID_FILTER4_ID2,
    VADDR_CANID_FILTER4_ID2_MASK,
    VADDR_CANID_FILTER5_ID1,
    VADDR_CANID_FILTER5_ID1_MASK,
    VADDR_CANID_FILTER5_ID2,
    VADDR_CANID_FILTER5_ID2_MASK,
    VADDR_CANID_FILTER6_ID1,
    VADDR_CANID_FILTER6_ID1_MASK,
    VADDR_CANID_FILTER6_ID2,
    VADDR_CANID_FILTER6_ID2_MASK,
    VADDR_CANID_FILTER7_ID1,
    VADDR_CANID_FILTER7_ID1_MASK,
    VADDR_CANID_FILTER7_ID2,
    VADDR_CANID_FILTER7_ID2_MASK,
    VADDR_CANID_FILTER8_ID1,
    VADDR_CANID_FILTER8_ID1_MASK,
    VADDR_CANID_FILTER8_ID2,
    VADDR_CANID_FILTER8_ID2_MASK,
    VADDR_CANID_FILTER9_ID1,
    VADDR_CANID_FILTER9_ID1_MASK,
    VADDR_CANID_FILTER9_ID2,
    VADDR_CANID_FILTER9_ID2_MASK,
    VADDR_CANID_FILTER10_ID1,
    VADDR_CANID_FILTER10_ID1_MASK,
    VADDR_CANID_FILTER10_ID2,
    VADDR_CANID_FILTER10_ID2_MASK,
    VADDR_CANID_FILTER11_ID1,
    VADDR_CANID_FILTER11_ID1_MASK,
    VADDR_CANID_FILTER11_ID2,
    VADDR_CANID_FILTER11_ID2_MASK,
    VADDR_CANID_FILTER12_ID1,
    VADDR_CANID_FILTER12_ID1_MASK,
    VADDR_CANID_FILTER12_ID2,
    VADDR_CANID_FILTER12_ID2_MASK,
    VADDR_CANID_FILTER13_ID1,
    VADDR_CANID_FILTER13_ID1_MASK,
    VADDR_CANID_FILTER13_ID2,
    VADDR_CANID_FILTER13_ID2_MASK,
};

uint16_t device_version = 0x001;                  // 固件版本
uint16_t can_bit_time = 13 | (4 << 5) | (1 << 9); // CAN 通信位时间
uint16_t refactory = 0;                           // 恢复出厂设置
uint16_t rstdevice = 0;                           // 复位设备

extern uint16_t usart_baund;
extern uint8_t device_addr;
extern CAN_InitTypeDef can_initstruct;
extern canid_filter_config_t can_filter_config[CAN_FILTER_BANK_NUM];

brb_t h_rb_tdata = {0};
uint8_t tdata_ring_buf[128] = {0};

void task_data_init(void)
{
    uint16_t t_data = 0;

    brb_init_t rb_initstruct = {
        .buf = tdata_ring_buf,
        .size = sizeof(tdata_ring_buf),
    };
    brb_init(&h_rb_tdata, &rb_initstruct);

    if (EE_Init() != FLASH_COMPLETE)
    {
        return;
    }

    // 确认是否恢复出厂参数
    EE_ReadVariable(VADDR_VERSION, &t_data);
    if (t_data != device_version)
    {
        if (EE_WriteVariable(VADDR_DEVICE_ADDR, device_addr) != FLASH_COMPLETE)
        {
            return;
        }
        if (EE_WriteVariable(VADDR_USART_BAUND, usart_baund) != FLASH_COMPLETE)
        {
            return;
        }
        if (EE_WriteVariable(VADDR_CAN_CLOCK_PSC, can_initstruct.CAN_Prescaler) != FLASH_COMPLETE)
        {
            return;
        }
        if (EE_WriteVariable(VADDR_CAN_BIT_TIME, can_bit_time) != FLASH_COMPLETE)
        {
            return;
        }
        if (EE_WriteVariable(VADDR_CAN_FILTER_ENABLE, can_filter_enable) != FLASH_COMPLETE)
        {
            return;
        }
        for (uint8_t i = 0; i < CAN_FILTER_BANK_NUM; i++)
        {
            if (EE_WriteVariable(VADDR_CANID_FILTER(i, CANID_FILTER_FIELD_ID1), can_filter_config[i].filter_id_low) != FLASH_COMPLETE)
            {
                return;
            }
            if (EE_WriteVariable(VADDR_CANID_FILTER(i, CANID_FILTER_FIELD_ID1_MASK), can_filter_config[i].filter_id_low_mask) != FLASH_COMPLETE)
            {
                return;
            }
            if (EE_WriteVariable(VADDR_CANID_FILTER(i, CANID_FILTER_FIELD_ID2), can_filter_config[i].filter_id_high) != FLASH_COMPLETE)
            {
                return;
            }
            if (EE_WriteVariable(VADDR_CANID_FILTER(i, CANID_FILTER_FIELD_ID2_MASK), can_filter_config[i].filter_id_high_mask) != FLASH_COMPLETE)
            {
                return;
            }
        }

        EE_WriteVariable(VADDR_VERSION, device_version);
        return;
    }

    // 正常读取配置
    if (EE_ReadVariable(VADDR_DEVICE_ADDR, &t_data) == 0)
    {
        device_addr = t_data;
    }
    EE_ReadVariable(VADDR_USART_BAUND, &usart_baund);
    EE_ReadVariable(VADDR_CAN_CLOCK_PSC, &can_initstruct.CAN_Prescaler);
    if (EE_ReadVariable(VADDR_CAN_BIT_TIME, &can_bit_time) == 0)
    {
        can_initstruct.CAN_BS1 = (can_bit_time & 0x1F) - 1;
        can_initstruct.CAN_BS2 = ((can_bit_time >> 5) & 0x0F) - 1;
        can_initstruct.CAN_SJW = ((can_bit_time >> 9) & 0x07) - 1;
    }
    EE_ReadVariable(VADDR_CAN_FILTER_ENABLE, &can_filter_enable);
    for (uint8_t i = 0; i < CAN_FILTER_BANK_NUM; i++)
    {
        EE_ReadVariable(VADDR_CANID_FILTER(i, CANID_FILTER_FIELD_ID1), &can_filter_config[i].filter_id_low);
        EE_ReadVariable(VADDR_CANID_FILTER(i, CANID_FILTER_FIELD_ID1_MASK), &can_filter_config[i].filter_id_low_mask);
        EE_ReadVariable(VADDR_CANID_FILTER(i, CANID_FILTER_FIELD_ID2), &can_filter_config[i].filter_id_high);
        EE_ReadVariable(VADDR_CANID_FILTER(i, CANID_FILTER_FIELD_ID2_MASK), &can_filter_config[i].filter_id_high_mask);
    }
}

void task_data(void)
{
    uint8_t tcom_buf[64];
    tdata_mes_t *t_mes;
    size_t t_size;
    size_t mem_size;

    while (brb_read(&h_rb_tdata, (void **)&t_mes, &t_size) == RBUF_OK)
    {
        switch (t_mes->cmd)
        {
        case TDATA_CMD_TCOM_READ_SREG:
            if (sreg_get_mem_size(t_mes->sreg_addr, &mem_size) == SREG_OK)
            {
                if (sreg_read(t_mes->sreg_addr, &tcom_buf[2], mem_size) == SREG_OK)
                {
                    memcpy(tcom_buf, &t_mes->sreg_addr, 2);
                    if (mem_size != 2)
                    {
                        tcom_buf[3] = 0;
                    }

                    tcom_mes_t tcom_cb_mes;
                    tcom_cb_mes.cmd = FUNC_CODE_READ_SINGLE;
                    tcom_cb_mes.buf = tcom_buf;
                    tcom_cb_mes.byte_size = 4;
                    tcom_post_mes(&tcom_cb_mes);
                }
            }
            break;
        case TDATA_CMD_TCOM_WRITE_SREG:
            if (sreg_get_mem_size(t_mes->sreg_addr, &mem_size) == SREG_OK)
            {
                if (sreg_write(t_mes->sreg_addr, &t_mes->data, mem_size) == SREG_OK)
                {
                    memcpy(tcom_buf, &t_mes->sreg_addr, 4);

                    tcom_mes_t tcom_cb_mes;
                    tcom_cb_mes.cmd = FUNC_CODE_WRITE_SINGLE;
                    tcom_cb_mes.buf = tcom_buf;
                    tcom_cb_mes.byte_size = 4;
                    tcom_post_mes(&tcom_cb_mes);
                }
            }
            break;
        case TDATA_CMD_INTE_WRITE_SREG:
            if (sreg_get_mem_size(t_mes->sreg_addr, &mem_size) == SREG_OK)
            {
                sreg_write(t_mes->sreg_addr, &t_mes->data, mem_size);
            }
            break;

        default:
            break;
        }

        brb_reclaim(&h_rb_tdata);
    }
}

/// @brief 邮递寄存器操作操作消息
/// @param pmes 消息结构体
/// @retval 0 邮递成功
/// @retval 1 邮递失败
uint8_t tdata_post_mes(tdata_mes_t *pmes)
{
    if (brb_write(&h_rb_tdata, pmes, sizeof(tdata_mes_t)) != RBUF_OK)
    {
        return 1;
    }
    return 0;
}
