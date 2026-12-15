#include "task_data.h"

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

void task_data_init(void)
{
    uint16_t t_data = 0;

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
}
