#ifndef _BSP_CAN_H_
#define _BSP_CAN_H_

#include <stdint.h>

void bsp_can_init(void);
uint8_t can_send_msg(uint32_t id, uint8_t *buf, uint8_t len);
uint8_t can_receive_fifo0(uint32_t *p_id, uint8_t *buf, uint8_t *p_len);

#endif
