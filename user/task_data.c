#include "task_data.h"

uint16_t VirtAddVarTab[VADDR_TOTAL] = {
    VADDR_VERSION,
    VADDR_DEVICE_ADDR,
    VADDR_USART_BAUND,
    VADDR_CAN_CLOCK_PSC,
    VADDR_CAN_BIT_TIME};

uint16_t device_version = 0x001; // 固件版本

extern uint16_t usart_baund;
extern uint16_t device_addr;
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
        t_data = (can_initstruct.CAN_BS1 + 1) |
                 ((can_initstruct.CAN_BS2 + 1) << 5) |
                 ((can_initstruct.CAN_SJW + 1) << 9);
        if (EE_WriteVariable(VADDR_CAN_BIT_TIME, t_data) != FLASH_COMPLETE)
        {
            return;
        }

        EE_WriteVariable(VADDR_VERSION, device_version);
        return;
    }

    // 正常读取配置
    EE_ReadVariable(VADDR_DEVICE_ADDR, &device_addr);
    EE_ReadVariable(VADDR_USART_BAUND, &usart_baund);
    EE_ReadVariable(VADDR_CAN_CLOCK_PSC, &can_initstruct.CAN_Prescaler);
    if (EE_ReadVariable(VADDR_CAN_BIT_TIME, &t_data) == 0)
    {
        can_initstruct.CAN_BS1 = (t_data & 0x1F) - 1;
        can_initstruct.CAN_BS2 = ((t_data >> 5) & 0x0F) - 1;
        can_initstruct.CAN_SJW = ((t_data >> 9) & 0x07) - 1;
    }
}

void task_data(void)
{
}
