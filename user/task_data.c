#include "task_data.h"
#include "task_com.h"
#include "block_ring_buf.h"
#include "soft_register.h"

uint16_t VirtAddVarTab[VADDR_TOTAL] = {
    VADDR_VERSION,
    VADDR_DEVICE_ADDR,
    VADDR_USART_BAUND,
    VADDR_CAN_CLOCK_PSC,
    VADDR_CAN_BIT_TIME};

uint16_t device_version = 0x001;                          // 固件版本
uint16_t can_bit_time = 0x0C | (0x03 << 5) | (0x00 << 9); // CAN 通信位时间

extern uint16_t usart_baund;
extern uint8_t device_addr;
extern CAN_InitTypeDef can_initstruct;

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
        case FUNC_CODE_READ_SINGLE:
            if (sreg_get_mem_size(t_mes->sreg_addr, &mem_size) == SREG_OK)
            {
                if (sreg_read(t_mes->sreg_addr, &tcom_buf[3], mem_size) == SREG_OK)
                {
                    tcom_buf[0] = t_mes->cmd;
                    memcpy(&tcom_buf[1], &t_mes->sreg_addr, 2);
                    if (mem_size != 2)
                    {
                        tcom_buf[4] = 0;
                    }

                    tcom_mes_t tcom_cb_mes;
                    tcom_cb_mes.buf = tcom_buf;
                    tcom_cb_mes.byte_size = 5;
                    t_mes->tdata_mes_callback((void *)&tcom_cb_mes);
                }
            }
            break;
        case FUNC_CODE_WRITE_SINGLE:
            if (sreg_get_mem_size(t_mes->sreg_addr, &mem_size) == SREG_OK)
            {
                if (sreg_write(t_mes->sreg_addr, &t_mes->data, mem_size) == SREG_OK)
                {
                    tcom_buf[0] = t_mes->cmd;
                    memcpy(&tcom_buf[1], &t_mes->sreg_addr, 4);

                    tcom_mes_t tcom_cb_mes;
                    tcom_cb_mes.buf = tcom_buf;
                    tcom_cb_mes.byte_size = 5;
                    t_mes->tdata_mes_callback((void *)&tcom_cb_mes);
                }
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
