#include "task_can.h"
#include "bsp_config.h"
#include "block_ring_buf.h"
#include "task_com.h"

extern uint8_t device_addr;

brb_t h_rb_can_rx = {0};
brb_t h_rb_can_tx = {0};
uint8_t can_rx_buf[CAN_RX_BUF_SIZE] = {0};
uint8_t can_tx_buf[CAN_TX_BUF_SIZE] = {0};

static volatile uint8_t is_senging = 0; // 发送中标志

void task_can_init(void)
{
    brb_init_t rb_initstruct;
    rb_initstruct.buf = can_rx_buf,
    rb_initstruct.size = CAN_RX_BUF_SIZE,
    brb_init(&h_rb_can_rx, &rb_initstruct);
    rb_initstruct.buf = can_tx_buf;
    rb_initstruct.size = CAN_TX_BUF_SIZE;
    brb_init(&h_rb_can_tx, &rb_initstruct);
}

/// @brief 解析一帧完整的 CAN 帧
/// @param buf 帧缓存区
/// @param byte_size 帧的字节大小
/// @return void
void tcan_analy_frame(uint8_t *buf, size_t byte_size)
{
    tcom_mes_t tcom_mes;
    tcom_mes.cmd = FUNC_CODE_CAN_RECE_FRAME;
    tcom_mes.buf = buf;
    tcom_mes.byte_size = byte_size;
    tcom_post_mes(&tcom_mes);
}

/// @brief 发送一帧完整的 CAN 帧
/// @param buf 帧缓存区
/// @param byte_size 帧的字节大小
/// @retval 0 发送成功
/// @retval 1 发送失败
uint8_t tcan_send(uint8_t *buf, size_t byte_size)
{
    if (brb_write(&h_rb_can_tx, buf, byte_size) == RBUF_OK)
    {
        if (is_senging != 1)
        {
            uint8_t *t_buf = 0;
            size_t t_size = 0;
            if (brb_read(&h_rb_can_tx, (void **)&t_buf, &t_size) == RBUF_OK)
            {
                is_senging = 1;
                bsp_can_send_std(t_buf);
            }
        }
        return 0;
    }
    return 1;
}

/// @brief 发送完成回调函数
/// @param void
/// @return void
void tcan_send_callback(void)
{
    uint8_t *t_buf = 0;
    size_t t_size = 0;

    brb_reclaim(&h_rb_can_tx);
    if (brb_read(&h_rb_can_tx, (void **)&t_buf, &t_size) == RBUF_OK)
    {
        is_senging = 1;
        bsp_can_send_std(t_buf);
    }
    else
    {
        is_senging = 0;
    }
}
