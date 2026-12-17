#ifndef __TASK_CAN_H_
#define __TASK_CAN_H_

#include <stdint.h>
#include <string.h>

#define TCAN_FRAME_MAX_SIZE (10)

#define CAN_RX_BUF_SIZE (1024 * 4)
#define CAN_TX_BUF_SIZE (1024 * 4)

void task_can_init(void);
void tcan_analy_frame(uint8_t *buf, size_t byte_size);
uint8_t tcan_send(uint8_t *buf, size_t byte_size);
void tcan_send_callback(void);

#endif
