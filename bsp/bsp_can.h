#ifndef _BSP_CAN_H_
#define _BSP_CAN_H_

#include <stdint.h>

void bsp_can_init(void);
uint8_t bsp_can_send_std(uint8_t *buf);
uint8_t bsp_can_rece_std(uint8_t *buf);

#endif
