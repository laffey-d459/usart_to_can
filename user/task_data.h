#ifndef __TASK_DATA_H_
#define __TASK_DATA_H_

#include "bsp_config.h"

typedef enum
{
    VADDR_VERSION = 0, // 固件版本

    VADDR_DEVICE_ADDR,   // 设备地址
    VADDR_USART_BAUND,   // USART 波特率
    VADDR_CAN_CLOCK_PSC, // CAN 时钟分频
    VADDR_CAN_BIT_TIME,  // CAN 位时间

    VADDR_TOTAL,
} VIRTUAL_ADDR;

void task_data_init(void);
void task_data(void);

#endif
