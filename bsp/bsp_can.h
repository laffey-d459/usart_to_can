#ifndef _BSP_CAN_H_
#define _BSP_CAN_H_

#include <stdint.h>

#include "stm32f10x_can.h"

// 过滤器组数量
#define CAN_FILTER_BANK_NUM (14U)

typedef struct
{
    uint16_t filter_id_low;
    uint16_t filter_id_low_mask;
    uint16_t filter_id_high;
    uint16_t filter_id_high_mask;
} canid_filter_config_t;

extern CAN_InitTypeDef can_initstruct;
extern uint16_t can_filter_enable;

void bsp_can_init(void);
uint8_t bsp_can_send_std(uint8_t *buf);
uint8_t bsp_can_rece_std(uint8_t *buf);

#endif
