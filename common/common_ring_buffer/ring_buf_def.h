/********************************************************************************************
 * file description: 环形缓存区相关定义
 *
 * Version: V1.1.0
 * Copyright (c) 2026, laffey-d459.
 * Licensed under the MIT License.
 *
 * Modify Record:
 * 2026/09/17  laffey-d459  V1.0.0  初始版本
 * 2026/12/15  laffey-d459  V1.1.0  添加数据块环形缓存区操作
 ********************************************************************************************/
#ifndef __RING_BUF_DEF_H
#define __RING_BUF_DEF_H

#include <string.h>
#include <stdint.h>

/// @brief 存入环形缓存区，记录数据块字节大小的数据类型，和实际最大数据块的字节大小匹配
/// @note 长度值 0 保留为跳转标记（块不跨环尾时在末尾填充），因此数据块字节大小不能为 0
#define RB_STORE_SIZE_T uint8_t

/// @brief 单个数据块（不含长度前缀）的最大字节大小
#define BRB_MAX_BLOCK_SIZE ((size_t)((RB_STORE_SIZE_T) ~(RB_STORE_SIZE_T)0))

/// @brief 快速取余函数
/// @param x 无符号待求模数值
/// @param N N 模数，必须是 2 的正整数次幂
/// @return 余数
#define RBUF_MOD_POW2(x, N) ((x) & ((N) - 1))

typedef enum
{
    RBUF_OK = 0x00U,    // 操作成功
    RBUF_INVALID_VALUE, // 无效参数
    RBUF_INVALID_STATE, // 所处状态不支持相应操作
    RBUF_NOT_ENOUGH,    // 无足够数据以执行相应操作
} RBUF_STATE_T;

/**
 * @defgroup 环形缓存区
 * @brief 支持任意长度数据操作
 * @{
 */

typedef struct
{
    void *buf;   // 环形缓存区内存地址
    size_t size; // 缓冲区总大小（字节）

    volatile size_t borrowed_size; // 借用的内存大小

    volatile size_t head; // 写入索引
    volatile size_t tail; // 读取索引
} ringbuf_t;

/** @} */

/**
 * @defgroup 变长数据块环形缓存区，不分割数据段
 * @brief 支持变长数据块、不分割式缓存
 * @{
 */

typedef struct
{
    void *buf;   // 分配给环形缓存区管理的缓存区
    size_t size; // 分配给环形缓存区管理的缓存区的字节大小，必须是 2 的正整数次幂

} brb_init_t;

typedef struct
{
    volatile size_t head; // 写入索引
    volatile size_t tail; // 读取索引

    volatile size_t block_num; // 当前区块数量

    void *buf;
    size_t size;

    volatile uint8_t is_reading; // 是否正在读取
} brb_t;

/** @} */

#endif
