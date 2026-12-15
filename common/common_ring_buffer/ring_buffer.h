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
#ifndef __RING_BUFFER_H
#define __RING_BUFFER_H

#include "ring_buf_def.h"

RBUF_STATE_T ringbuf_init(ringbuf_t *h_rbuf, void *buf, size_t size);
RBUF_STATE_T ringbuf_write(ringbuf_t *h_rbuf, void *buf, size_t size);
RBUF_STATE_T ringbuf_read(ringbuf_t *h_rbuf, void *buf, size_t size);
RBUF_STATE_T ringbuf_submit(ringbuf_t *h_rbuf, uint8_t *is_cover, size_t size);
size_t ringbuf_borrow(ringbuf_t *h_rbuf, void **addr, uint8_t *is_cut, size_t size);
RBUF_STATE_T ringbuf_reback(ringbuf_t *h_rbuf, void **addr, size_t size);
size_t ringbuf_check_borrow_size(ringbuf_t *h_rbuf);
size_t ringbuf_get_stored_size(const ringbuf_t *h_rbuf);
size_t ringbuf_get_space_size(const ringbuf_t *h_rbuf);
uint8_t ringbuf_is_empty(const ringbuf_t *h_rbuf);
uint8_t ringbuf_is_full(const ringbuf_t *h_rbuf);
RBUF_STATE_T ringbuf_clear(ringbuf_t *h_rbuf, size_t size);
RBUF_STATE_T ringbuf_reset(ringbuf_t *h_rbuf);

#endif
