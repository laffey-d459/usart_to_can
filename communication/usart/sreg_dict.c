#include "sreg_dict.h"

sreg_struct_t sreg_dict_table[] = {
    {1, SREG_PERM_RW, &device_addr, sreg_0x0001callback}, // 设备地址
    {2, SREG_PERM_RW, &usart_baund, sreg_0x0002callback}, // USART 波特率
    {2, SREG_PERM_RW, &can_initstruct.CAN_Prescaler, sreg_0x0004callback}, // CAN 时钟分频
    {2, SREG_PERM_RW, &can_bit_time, sreg_0x0005callback}, // CAN 位时间
    {2, SREG_PERM_RW, &refactory, sreg_0x00F0callback}, // 恢复出厂设置
    {2, SREG_PERM_RW, &rstdevice, sreg_0x00F1callback}, // 复位设备
};

SREG_STATE_T __sreg_get_baseaddr(uint16_t reg_addr, sreg_struct_t **baseaddr)
{
    uint16_t i = 0;
    switch (reg_addr)
    {
    case 0x0001: i = 0; break;
    case 0x0002: i = 1; break;
    case 0x0004: i = 2; break;
    case 0x0005: i = 3; break;
    case 0x00F0: i = 4; break;
    case 0x00F1: i = 5; break;
    default: return SREG_INVAL_ADDR;
    }
    if(baseaddr!=0)
    {
        *baseaddr = &sreg_dict_table[i];
    }

    return SREG_OK;
}
