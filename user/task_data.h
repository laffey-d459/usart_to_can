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

typedef uint8_t (*tdata_mes_callback_t)(void *pdata);

typedef struct
{
    uint8_t cmd;        // 指令码
    uint16_t sreg_addr; // 软件寄存器地址
    uint16_t data;      // 软件寄存器数据

    tdata_mes_callback_t tdata_mes_callback; /**
                                              * @brief 操作完成回调函数
                                              * @param pdata 函数需要的参数
                                              * @retval 0 回调成功
                                              * @retval 1 回调失败
                                              */
} tdata_mes_t;

void task_data_init(void);
void task_data(void);
uint8_t tdata_post_mes(tdata_mes_t *pmes);

#endif
