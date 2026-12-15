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
#ifndef __BLOCK_RING_BUF_H
#define __BLOCK_RING_BUF_H

#include "ring_buf_def.h"

static inline size_t brb_get_stored_size(const brb_t *h_rb) __attribute__((__always_inline__));
static inline size_t brb_get_space_size(const brb_t *h_rb) __attribute__((__always_inline__));

RBUF_STATE_T brb_init(brb_t *h_rb, brb_init_t *p_rb_init);
RBUF_STATE_T brb_write(brb_t *h_rb, void *buf, size_t size);
RBUF_STATE_T brb_read(brb_t *h_rb, void **buf, size_t *psize);
RBUF_STATE_T brb_reclaim(brb_t *h_rb);
RBUF_STATE_T brb_reset(brb_t *h_rb);

/// @brief 计算环形缓存区剩余空间
/// @param h_rb 环形缓存句柄
/// @return 剩余空间的字节大小（最大为 size - 1）
static inline size_t brb_get_space_size(const brb_t *h_rb)
{
    return RBUF_MOD_POW2(h_rb->tail - h_rb->head + h_rb->size - 1, h_rb->size);
}

/// @brief 计算已存数据的字节数
/// @param h_rb 环形缓存句柄
/// @return 已存数据的字节大小
static inline size_t brb_get_stored_size(const brb_t *h_rb)
{
    return RBUF_MOD_POW2(h_rb->head - h_rb->tail + h_rb->size, h_rb->size);
}

#endif
