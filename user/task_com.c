#include "task_com.h"
#include "bsp_config.h"
#include "crc_check.h"
#include "block_ring_buf.h"
#include "task_can.h"
#include "task_data.h"
#include <string.h>

uint8_t device_addr = 1; // 设备地址

extern brb_t h_rb_can_rx;

brb_t h_rb_usart_tx = {0};
uint8_t usart_tx_buf[USART_TX_BUF_SIZE] = {0};

static volatile uint8_t is_senging = 0; // 发送中标志

void task_com_init(void)
{
    brb_init_t rb_initstruct = {
        .buf = usart_tx_buf,
        .size = USART_TX_BUF_SIZE,
    };
    brb_init(&h_rb_usart_tx, &rb_initstruct);

    start_usart_rx_dma((uint32_t)dma_usart_rx_buf, DMA_USART_RX_BUF_SIZE);
}

/// @brief 解析一帧完整的 USART 帧
/// @param buf 帧缓存区
/// @param byte_size 帧的字节大小
/// @return void
void task_analy_usart_frame(uint8_t *buf, size_t byte_size)
{
    tdata_mes_t tdata_mes;

    if (byte_size < 5)
    {
        return;
    }

    // 匹配设备地址
    if (buf[0] != device_addr)
    {
        return;
    }

    // 帧校验
    if (crc8_smbus(buf, (uint16_t)(byte_size - 1)) != buf[byte_size - 1])
    {
        return;
    }

    // 获取功能码，解析数据
    switch (buf[1])
    {
    case FUNC_CODE_READ_SINGLE:
        if (byte_size > 5)
        {
            return;
        }
        tdata_mes.cmd = TDATA_CMD_TCOM_READ_SREG;
        memcpy(&tdata_mes.sreg_addr, &buf[2], 2);
        tdata_post_mes(&tdata_mes);
        break;
    case FUNC_CODE_WRITE_SINGLE:
        if (byte_size > 7)
        {
            return;
        }
        tdata_mes.cmd = TDATA_CMD_TCOM_WRITE_SREG;
        memcpy(&tdata_mes.sreg_addr, &buf[2], 4);
        tdata_post_mes(&tdata_mes);
        break;
    case FUNC_CODE_CAN_RECE_FRAME:

        break;
    case FUNC_CODE_CAN_SEND_FRAME:
        tcan_send(&buf[2], 10);
        break;
    default:
        break;
    }
}

/// @brief 邮递要通过串口发送的消息
/// @param pmes 消息结构体
/// @retval 0 邮递成功
/// @retval 1 邮递失败
/// @note 内部自动给帧头添加设备地址、功能码，给帧尾添加 CRC8 校验
uint8_t tcom_post_mes(tcom_mes_t *pmes)
{
    uint8_t t_mes[USART_MAX_REBACK_FRAME_SIZE];

    // 组帧：添加设备地址+功能码+CRC8
    t_mes[0] = device_addr;
    t_mes[1] = pmes->cmd;
    memcpy(&t_mes[2], pmes->buf, pmes->byte_size);
    size_t t_data_size = 2 + pmes->byte_size;
    t_mes[t_data_size] = crc8_smbus(t_mes, t_data_size);

    // 写入发送缓存区
    if (brb_write(&h_rb_usart_tx, t_mes, t_data_size + 1) != RBUF_OK)
    {
        return 1;
    }

    // 尝试发送
    if (is_senging != 1)
    {
        uint8_t *t_buf = 0;
        size_t t_size = 0;
        if (brb_read(&h_rb_usart_tx, (void **)&t_buf, &t_size) == RBUF_OK)
        {
            is_senging = 1;
            start_usart_tx_dma((uint32_t)t_buf, t_size);
        }
    }
    return 0;
}

/// @brief 发送完成回调函数
/// @param void
/// @return void
void task_send_callback(void)
{
    uint8_t *t_buf = 0;
    size_t t_size = 0;

    brb_reclaim(&h_rb_usart_tx);
    if (brb_read(&h_rb_usart_tx, (void **)&t_buf, &t_size) == RBUF_OK)
    {
        is_senging = 1;
        start_usart_tx_dma((uint32_t)t_buf, t_size);
    }
    else
    {
        is_senging = 0;
    }
}
