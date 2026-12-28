#include "sreg_dict.h"

sreg_struct_t sreg_dict_table[] = {
    {1, SREG_PERM_RW, &device_addr, sreg_0x0001callback}, // 设备地址
    {2, SREG_PERM_RW, &usart_baund, sreg_0x0002callback}, // USART 波特率
    {2, SREG_PERM_RW, &can_initstruct.CAN_Prescaler, sreg_0x0004callback}, // CAN 时钟分频
    {2, SREG_PERM_RW, &can_bit_time, sreg_0x0005callback}, // CAN 位时间
    {2, SREG_PERM_RW, &refactory, sreg_0x00F0callback}, // 恢复出厂设置
    {2, SREG_PERM_RW, &rstdevice, sreg_0x00F1callback}, // 复位设备
    {2, SREG_PERM_RW, &can_filter_enable, sreg_0x1000callback}, // CANID 过滤器组使能
    {2, SREG_PERM_RW, &can_filter_config[0].filter_id_low, sreg_0x1001callback}, // CANID 过滤器0 ID1
    {2, SREG_PERM_RW, &can_filter_config[0].filter_id_low_mask, sreg_0x1002callback}, // CANID 过滤器0 ID1 掩码
    {2, SREG_PERM_RW, &can_filter_config[0].filter_id_high, sreg_0x1003callback}, // CANID 过滤器0 ID2
    {2, SREG_PERM_RW, &can_filter_config[0].filter_id_high_mask, sreg_0x1004callback}, // CANID 过滤器0 ID2 掩码
    {2, SREG_PERM_RW, &can_filter_config[1].filter_id_low, sreg_0x1005callback}, // CANID 过滤器1 ID1
    {2, SREG_PERM_RW, &can_filter_config[1].filter_id_low_mask, sreg_0x1006callback}, // CANID 过滤器1 ID1 掩码
    {2, SREG_PERM_RW, &can_filter_config[1].filter_id_high, sreg_0x1007callback}, // CANID 过滤器1 ID2
    {2, SREG_PERM_RW, &can_filter_config[1].filter_id_high_mask, sreg_0x1008callback}, // CANID 过滤器1 ID2 掩码
    {2, SREG_PERM_RW, &can_filter_config[2].filter_id_low, sreg_0x1009callback}, // CANID 过滤器2 ID1
    {2, SREG_PERM_RW, &can_filter_config[2].filter_id_low_mask, sreg_0x100Acallback}, // CANID 过滤器2 ID1 掩码
    {2, SREG_PERM_RW, &can_filter_config[2].filter_id_high, sreg_0x100Bcallback}, // CANID 过滤器2 ID2
    {2, SREG_PERM_RW, &can_filter_config[2].filter_id_high_mask, sreg_0x100Ccallback}, // CANID 过滤器2 ID2 掩码
    {2, SREG_PERM_RW, &can_filter_config[3].filter_id_low, sreg_0x100Dcallback}, // CANID 过滤器3 ID1
    {2, SREG_PERM_RW, &can_filter_config[3].filter_id_low_mask, sreg_0x100Ecallback}, // CANID 过滤器3 ID1 掩码
    {2, SREG_PERM_RW, &can_filter_config[3].filter_id_high, sreg_0x100Fcallback}, // CANID 过滤器3 ID2
    {2, SREG_PERM_RW, &can_filter_config[3].filter_id_high_mask, sreg_0x1010callback}, // CANID 过滤器3 ID2 掩码
    {2, SREG_PERM_RW, &can_filter_config[4].filter_id_low, sreg_0x1011callback}, // CANID 过滤器4 ID1
    {2, SREG_PERM_RW, &can_filter_config[4].filter_id_low_mask, sreg_0x1012callback}, // CANID 过滤器4 ID1 掩码
    {2, SREG_PERM_RW, &can_filter_config[4].filter_id_high, sreg_0x1013callback}, // CANID 过滤器4 ID2
    {2, SREG_PERM_RW, &can_filter_config[4].filter_id_high_mask, sreg_0x1014callback}, // CANID 过滤器4 ID2 掩码
    {2, SREG_PERM_RW, &can_filter_config[5].filter_id_low, sreg_0x1015callback}, // CANID 过滤器5 ID1
    {2, SREG_PERM_RW, &can_filter_config[5].filter_id_low_mask, sreg_0x1016callback}, // CANID 过滤器5 ID1 掩码
    {2, SREG_PERM_RW, &can_filter_config[5].filter_id_high, sreg_0x1017callback}, // CANID 过滤器5 ID2
    {2, SREG_PERM_RW, &can_filter_config[5].filter_id_high_mask, sreg_0x1018callback}, // CANID 过滤器5 ID2 掩码
    {2, SREG_PERM_RW, &can_filter_config[6].filter_id_low, sreg_0x1019callback}, // CANID 过滤器6 ID1
    {2, SREG_PERM_RW, &can_filter_config[6].filter_id_low_mask, sreg_0x101Acallback}, // CANID 过滤器6 ID1 掩码
    {2, SREG_PERM_RW, &can_filter_config[6].filter_id_high, sreg_0x101Bcallback}, // CANID 过滤器6 ID2
    {2, SREG_PERM_RW, &can_filter_config[6].filter_id_high_mask, sreg_0x101Ccallback}, // CANID 过滤器6 ID2 掩码
    {2, SREG_PERM_RW, &can_filter_config[7].filter_id_low, sreg_0x101Dcallback}, // CANID 过滤器7 ID1
    {2, SREG_PERM_RW, &can_filter_config[7].filter_id_low_mask, sreg_0x101Ecallback}, // CANID 过滤器7 ID1 掩码
    {2, SREG_PERM_RW, &can_filter_config[7].filter_id_high, sreg_0x101Fcallback}, // CANID 过滤器7 ID2
    {2, SREG_PERM_RW, &can_filter_config[7].filter_id_high_mask, sreg_0x1020callback}, // CANID 过滤器7 ID2 掩码
    {2, SREG_PERM_RW, &can_filter_config[8].filter_id_low, sreg_0x1021callback}, // CANID 过滤器8 ID1
    {2, SREG_PERM_RW, &can_filter_config[8].filter_id_low_mask, sreg_0x1022callback}, // CANID 过滤器8 ID1 掩码
    {2, SREG_PERM_RW, &can_filter_config[8].filter_id_high, sreg_0x1023callback}, // CANID 过滤器8 ID2
    {2, SREG_PERM_RW, &can_filter_config[8].filter_id_high_mask, sreg_0x1024callback}, // CANID 过滤器8 ID2 掩码
    {2, SREG_PERM_RW, &can_filter_config[9].filter_id_low, sreg_0x1025callback}, // CANID 过滤器9 ID1
    {2, SREG_PERM_RW, &can_filter_config[9].filter_id_low_mask, sreg_0x1026callback}, // CANID 过滤器9 ID1 掩码
    {2, SREG_PERM_RW, &can_filter_config[9].filter_id_high, sreg_0x1027callback}, // CANID 过滤器9 ID2
    {2, SREG_PERM_RW, &can_filter_config[9].filter_id_high_mask, sreg_0x1028callback}, // CANID 过滤器9 ID2 掩码
    {2, SREG_PERM_RW, &can_filter_config[10].filter_id_low, sreg_0x1029callback}, // CANID 过滤器10 ID1
    {2, SREG_PERM_RW, &can_filter_config[10].filter_id_low_mask, sreg_0x102Acallback}, // CANID 过滤器10 ID1 掩码
    {2, SREG_PERM_RW, &can_filter_config[10].filter_id_high, sreg_0x102Bcallback}, // CANID 过滤器10 ID2
    {2, SREG_PERM_RW, &can_filter_config[10].filter_id_high_mask, sreg_0x102Ccallback}, // CANID 过滤器10 ID2 掩码
    {2, SREG_PERM_RW, &can_filter_config[11].filter_id_low, sreg_0x102Dcallback}, // CANID 过滤器11 ID1
    {2, SREG_PERM_RW, &can_filter_config[11].filter_id_low_mask, sreg_0x102Ecallback}, // CANID 过滤器11 ID1 掩码
    {2, SREG_PERM_RW, &can_filter_config[11].filter_id_high, sreg_0x102Fcallback}, // CANID 过滤器11 ID2
    {2, SREG_PERM_RW, &can_filter_config[11].filter_id_high_mask, sreg_0x1030callback}, // CANID 过滤器11 ID2 掩码
    {2, SREG_PERM_RW, &can_filter_config[12].filter_id_low, sreg_0x1031callback}, // CANID 过滤器12 ID1
    {2, SREG_PERM_RW, &can_filter_config[12].filter_id_low_mask, sreg_0x1032callback}, // CANID 过滤器12 ID1 掩码
    {2, SREG_PERM_RW, &can_filter_config[12].filter_id_high, sreg_0x1033callback}, // CANID 过滤器12 ID2
    {2, SREG_PERM_RW, &can_filter_config[12].filter_id_high_mask, sreg_0x1034callback}, // CANID 过滤器12 ID2 掩码
    {2, SREG_PERM_RW, &can_filter_config[13].filter_id_low, sreg_0x1035callback}, // CANID 过滤器13 ID1
    {2, SREG_PERM_RW, &can_filter_config[13].filter_id_low_mask, sreg_0x1036callback}, // CANID 过滤器13 ID1 掩码
    {2, SREG_PERM_RW, &can_filter_config[13].filter_id_high, sreg_0x1037callback}, // CANID 过滤器13 ID2
    {2, SREG_PERM_RW, &can_filter_config[13].filter_id_high_mask, sreg_0x1038callback}, // CANID 过滤器13 ID2 掩码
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
    case 0x1000: i = 6; break;
    case 0x1001: i = 7; break;
    case 0x1002: i = 8; break;
    case 0x1003: i = 9; break;
    case 0x1004: i = 10; break;
    case 0x1005: i = 11; break;
    case 0x1006: i = 12; break;
    case 0x1007: i = 13; break;
    case 0x1008: i = 14; break;
    case 0x1009: i = 15; break;
    case 0x100A: i = 16; break;
    case 0x100B: i = 17; break;
    case 0x100C: i = 18; break;
    case 0x100D: i = 19; break;
    case 0x100E: i = 20; break;
    case 0x100F: i = 21; break;
    case 0x1010: i = 22; break;
    case 0x1011: i = 23; break;
    case 0x1012: i = 24; break;
    case 0x1013: i = 25; break;
    case 0x1014: i = 26; break;
    case 0x1015: i = 27; break;
    case 0x1016: i = 28; break;
    case 0x1017: i = 29; break;
    case 0x1018: i = 30; break;
    case 0x1019: i = 31; break;
    case 0x101A: i = 32; break;
    case 0x101B: i = 33; break;
    case 0x101C: i = 34; break;
    case 0x101D: i = 35; break;
    case 0x101E: i = 36; break;
    case 0x101F: i = 37; break;
    case 0x1020: i = 38; break;
    case 0x1021: i = 39; break;
    case 0x1022: i = 40; break;
    case 0x1023: i = 41; break;
    case 0x1024: i = 42; break;
    case 0x1025: i = 43; break;
    case 0x1026: i = 44; break;
    case 0x1027: i = 45; break;
    case 0x1028: i = 46; break;
    case 0x1029: i = 47; break;
    case 0x102A: i = 48; break;
    case 0x102B: i = 49; break;
    case 0x102C: i = 50; break;
    case 0x102D: i = 51; break;
    case 0x102E: i = 52; break;
    case 0x102F: i = 53; break;
    case 0x1030: i = 54; break;
    case 0x1031: i = 55; break;
    case 0x1032: i = 56; break;
    case 0x1033: i = 57; break;
    case 0x1034: i = 58; break;
    case 0x1035: i = 59; break;
    case 0x1036: i = 60; break;
    case 0x1037: i = 61; break;
    case 0x1038: i = 62; break;
    default: return SREG_INVAL_ADDR;
    }
    if(baseaddr!=0)
    {
        *baseaddr = &sreg_dict_table[i];
    }

    return SREG_OK;
}
