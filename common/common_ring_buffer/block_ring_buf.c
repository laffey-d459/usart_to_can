/********************************************************************************************
 * file description: 数据块环形缓存区
 *
 * Version: V1.1.0
 * Copyright (c) 2026, laffey-d459.
 * Licensed under the MIT License.
 *
 * Modify Record:
 * 2026/09/17  laffey-d459  V1.0.0  初始版本
 * 2026/12/15  laffey-d459  V1.1.0  添加数据块环形缓存区操作
 ********************************************************************************************/
#include "block_ring_buf.h"

/// @brief 环形缓存区初始化
/// @param h_rb 环形缓存句柄
/// @param p_rb_init 环形缓存初始化结构体
/// @retval RBUF_OK 初始化完成
/// @retval RBUF_INVALID_VALUE 传入的参数无效（p_rb_init.size 必须是 2 的正整数次幂）
RBUF_STATE_T brb_init(brb_t *h_rb, brb_init_t *p_rb_init)
{
    if (h_rb == 0 || p_rb_init == 0 || p_rb_init->buf == 0 || p_rb_init->size < 2 || (p_rb_init->size & (p_rb_init->size - 1)) != 0)
    {
        return RBUF_INVALID_VALUE;
    }

    h_rb->buf = p_rb_init->buf;
    h_rb->size = p_rb_init->size;

    h_rb->head = 0;
    h_rb->tail = 0;
    h_rb->is_reading = 0;
    h_rb->block_num = 0;

    return RBUF_OK;
}

/// @brief 写入数据块（长度前缀与数据连续存放，不跨环尾）
/// @param h_rb 环形缓存句柄
/// @param buf 待写入的数据的缓存区
/// @param size 待写入的数据块的字节大小
/// @retval RBUF_OK 写入成功
/// @retval RBUF_INVALID_VALUE size 为 0、超过 BRB_MAX_BLOCK_SIZE 、超过环形缓存区字节大小
/// @retval RBUF_NOT_ENOUGH 无可用空间
/// @note 数据块整体（长度前缀+数据）地址连续
/// @note 空间不足时，不会写入任何数据
RBUF_STATE_T brb_write(brb_t *h_rb, void *buf, size_t size)
{
    if (h_rb == 0 || h_rb->buf == 0 || h_rb->size == 0 || buf == 0)
    {
        return RBUF_INVALID_VALUE;
    }
    if (size == 0 || size > BRB_MAX_BLOCK_SIZE)
    {
        return RBUF_INVALID_VALUE;
    }

    size_t total = sizeof(RB_STORE_SIZE_T) + size;
    if (total > h_rb->size - 1)
    {
        return RBUF_INVALID_VALUE;
    }

    if (brb_get_stored_size(h_rb) == 0)
    {
        h_rb->head = 0;
        h_rb->tail = 0;
    }

    size_t space_to_end = h_rb->size - h_rb->head;
    uint8_t need_pad = (total > space_to_end) ? 1U : 0U;
    size_t need_size = (need_pad != 0) ? (space_to_end + total) : total;

    if (need_size > brb_get_space_size(h_rb))
    {
        return RBUF_NOT_ENOUGH;
    }

    if (need_pad != 0)
    {
        *(RB_STORE_SIZE_T *)((uint8_t *)h_rb->buf + h_rb->head) = 0;
        h_rb->head = 0;
    }

    *(RB_STORE_SIZE_T *)((uint8_t *)h_rb->buf + h_rb->head) = (RB_STORE_SIZE_T)size;
    memcpy((uint8_t *)h_rb->buf + h_rb->head + sizeof(RB_STORE_SIZE_T), buf, size);
    h_rb->head = RBUF_MOD_POW2(h_rb->head + total, h_rb->size);
    h_rb->block_num++;

    return RBUF_OK;
}

/// @brief 读取数据块（借用缓存区内的连续内存）
/// @param h_rb 环形缓存句柄
/// @param buf 输出数据块的地址（指向缓存区内部）
/// @param psize 输出数据块的字节大小
/// @retval RBUF_OK 读取成功
/// @retval RBUF_INVALID_VALUE 传入的参数无效
/// @retval RBUF_INVALID_STATE 读取中无法再次读取
/// @retval RBUF_NOT_ENOUGH 无可用数据块
/// @note 调用处理完数据后必须调用 brb_reclaim() ，否则无法再次读取或清空缓存区数据
/// @note 读取期间数据块仍占用缓存空间，不会被写入覆盖
RBUF_STATE_T brb_read(brb_t *h_rb, void **buf, size_t *psize)
{
    if (h_rb == 0 || h_rb->buf == 0 || buf == 0 || psize == 0)
    {
        return RBUF_INVALID_VALUE;
    }

    *buf = 0;
    *psize = 0;

    if (h_rb->is_reading != 0)
    {
        return RBUF_INVALID_STATE;
    }
    if (brb_get_stored_size(h_rb) == 0)
    {
        return RBUF_NOT_ENOUGH;
    }

    size_t tail = h_rb->tail;
    RB_STORE_SIZE_T len = *(RB_STORE_SIZE_T *)((uint8_t *)h_rb->buf + tail);

    if (len == 0)
    {
        h_rb->tail = 0;
        if (brb_get_stored_size(h_rb) == 0)
        {
            return RBUF_NOT_ENOUGH;
        }
        tail = 0;
        len = *(RB_STORE_SIZE_T *)((uint8_t *)h_rb->buf + tail);
        if (len == 0)
        {
            return RBUF_INVALID_STATE;
        }
    }

    *buf = (uint8_t *)h_rb->buf + tail + sizeof(RB_STORE_SIZE_T);
    *psize = (size_t)len;
    h_rb->is_reading = 1;

    return RBUF_OK;
}

/// @brief 核销读取的数据块
/// @param h_rb 环形缓存句柄
/// @retval RBUF_OK 核销完成
/// @retval RBUF_INVALID_VALUE 传入的参数无效
/// @retval RBUF_INVALID_STATE 未处于读取状态，无法核销
RBUF_STATE_T brb_reclaim(brb_t *h_rb)
{
    if (h_rb == 0 || h_rb->buf == 0)
    {
        return RBUF_INVALID_VALUE;
    }
    if (h_rb->is_reading == 0)
    {
        return RBUF_INVALID_STATE;
    }

    RB_STORE_SIZE_T len = *(RB_STORE_SIZE_T *)((uint8_t *)h_rb->buf + h_rb->tail);
    if (len == 0)
    {
        return RBUF_INVALID_STATE;
    }

    h_rb->tail = RBUF_MOD_POW2(h_rb->tail + sizeof(RB_STORE_SIZE_T) + (size_t)len, h_rb->size);
    h_rb->is_reading = 0;
    if (h_rb->block_num > 0)
    {
        h_rb->block_num--;
    }

    return RBUF_OK;
}

/// @brief 清空环形缓存区数据
/// @param h_rb 环形缓存句柄
/// @retval RBUF_OK 清除完成
/// @retval RBUF_INVALID_VALUE 传入的参数无效
/// @retval RBUF_INVALID_STATE 读取数据块中，无法清空
RBUF_STATE_T brb_reset(brb_t *h_rb)
{
    if (h_rb == 0)
    {
        return RBUF_INVALID_VALUE;
    }
    if (h_rb->is_reading != 0)
    {
        return RBUF_INVALID_STATE;
    }

    h_rb->head = 0;
    h_rb->tail = 0;
    h_rb->block_num = 0;

    return RBUF_OK;
}
