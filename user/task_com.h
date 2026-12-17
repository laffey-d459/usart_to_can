#ifndef __TASK_COM_H_
#define __TASK_COM_H_

#include <stdint.h>
#include <string.h>

#define USART_MAX_REBACK_FRAME_SIZE (14) // 响应帧最大的字节大小

#define USART_TX_BUF_SIZE (512)

enum
{
    FUNC_CODE_READ_SINGLE = 0x03,    // 读单个寄存器
    FUNC_CODE_WRITE_SINGLE = 0x06,   // 写单个寄存器
    FUNC_CODE_CAN_RECE_FRAME = 0x64, // 接收单个寄存器
    FUNC_CODE_CAN_SEND_FRAME = 0x65, // 发送单个寄存器
};

typedef struct
{
    uint8_t cmd;       // 指令码
    uint8_t *buf;      // 数据缓存区
    uint8_t byte_size; // 数据字节大小
} tcom_mes_t;

void task_com_init(void);
void task_analy_usart_frame(uint8_t *buf, size_t byte_size);
uint8_t tcom_post_mes(tcom_mes_t *pmes);
void task_send_callback(void);

#endif
