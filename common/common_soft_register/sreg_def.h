/********************************************************************************************
 * file description: 软件寄存器相关定义
 *
 * Version: V1.0.0
 * Copyright (c) 2026, laffey-d459.
 * Licensed under the MIT License.
 *
 * Modify Record:
 * 2026/12/15  laffey-d459  V1.0.0  初始版本
 ********************************************************************************************/
#ifndef __SREG_DEF_H
#define __SREG_DEF_H

#ifdef __cplusplus
extern "C"
{
#endif

#include <string.h>
#include <stdint.h>

    typedef enum
    {
        SREG_OK = 0,         // 操作成功
        SREG_PTR_NULL,       // 空指针
        SREG_INVAL_ADDR,     // 无效寄存器地址
        SREG_SIZE_ERROR,     // 字节大小错误
        SREG_PERM_DENIED,    // 权限不足（写了RO变量/读了WO变量）

        SREG_OVER_RANGE,     // 数据超出范围（数据超出有效范围）
        SREG_LOCAL_BUSY,     // 状态忙（数据处理/状态管理繁忙）
        SREG_STATE_CONFLICT, // 状态冲突（当前所处状态/模式，不兼容当前操作）
        SREG_PARA_CONFLICT,  // 参数冲突（已经设置的参数，不兼容当前操作）

    } SREG_STATE_T;

    typedef enum
    {
        SREG_PERM_RW = 0, // 可读可写
        SREG_PERM_RO,     // 只读
        SREG_PERM_WO,     // 只写

    } SREG_PERM_T;

    typedef SREG_STATE_T (*sreg_func)(void *hsreg_table, void *buf, size_t data_size);

    typedef struct
    {
        const size_t var_size;  // 变量的字节大小
        const SREG_PERM_T perm; // 读写权限
        void * const var_addr;   // 变量地址

        sreg_func write_callback; /**@brief 写寄存器回调函数
                                   * @param hsreg_table (类型 sreg_struct_t*)软件寄存器注册表
                                   * @param buf 源数据缓存区
                                   * @param data_size 源数据字节大小
                                   * @retval 参考 SREG_STATE_T
                                   */

    } sreg_struct_t;

#ifdef __cplusplus
}
#endif

#endif
