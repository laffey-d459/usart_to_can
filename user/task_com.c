#include "task_com.h"
#include "bsp_config.h"
#include "crc_check.h"
#include "block_ring_buf.h"
#include "soft_register.h"
#include "task_can.h"
#include "task_data.h"
#include <string.h>

uint8_t device_addr = 1; // 设备地址

extern brb_t h_rb_can_rx;

brb_t h_rb_usart_tx = {0};
uint8_t usart_tx_buf[USART_TX_BUF_SIZE] = {0};

static volatile uint8_t is_senging = 0; // 发送中标志

static uint8_t tcom_tdata_callback(void *ptdata_mes);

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
        tdata_mes.cmd = FUNC_CODE_READ_SINGLE;
        memcpy(&tdata_mes.sreg_addr, &buf[2], 2);
        tdata_mes.tdata_mes_callback = tcom_tdata_callback;
        tdata_post_mes(&tdata_mes);
        break;
    case FUNC_CODE_WRITE_SINGLE:
        if (byte_size > 7)
        {
            return;
        }
        tdata_mes.cmd = FUNC_CODE_WRITE_SINGLE;
        memcpy(&tdata_mes.sreg_addr, &buf[2], 4);
        tdata_mes.tdata_mes_callback = tcom_tdata_callback;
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

/// @brief 发送一帧完整的 USART 帧
/// @param buf 帧缓存区
/// @param byte_size 帧的字节大小
/// @retval 0 发送成功
/// @retval 1 发送失败
uint8_t task_send_usart(uint8_t *buf, size_t byte_size)
{
    if (brb_write(&h_rb_usart_tx, buf, byte_size) == RBUF_OK)
    {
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
    return 1;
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

/// @brief 寄存器操作回调
/// @param ptdata_mes 回调消息
/// @retval 0 回调成功
/// @retval 1 回调失败
static uint8_t tcom_tdata_callback(void *ptdata_mes)
{
    uint8_t t_mes[USART_MAX_REBACK_FRAME_SIZE];
    tcom_mes_t *t_ptdata_mes = (tcom_mes_t *)ptdata_mes;

    t_mes[0] = device_addr;
    memcpy(&t_mes[1], t_ptdata_mes->buf, t_ptdata_mes->byte_size);
    size_t t_data_size = 1 + t_ptdata_mes->byte_size;
    t_mes[t_data_size] = crc8_smbus(t_mes, t_data_size);
    return task_send_usart(t_mes, t_data_size + 1);
}
