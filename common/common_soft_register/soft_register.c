/********************************************************************************************
 * file description: 软件寄存器
 *
 * Version: V1.0.0
 * Copyright (c) 2026, laffey-d459.
 * Licensed under the MIT License.
 *
 * Modify Record:
 * 2026/12/15  laffey-d459  V1.0.0  初始版本
 ********************************************************************************************/
#include "soft_register.h"

extern SREG_STATE_T __sreg_get_baseaddr(uint16_t reg_addr, sreg_struct_t **baseaddr);

__attribute__((weak)) SREG_STATE_T __sreg_get_baseaddr(uint16_t reg_addr, sreg_struct_t **baseaddr)
{
    return SREG_STATE_CONFLICT;
}

/// @brief 寄存器是否存在
/// @param reg_addr 寄存器导致
/// @retval SREG_OK 寄存器存在
/// @retval SREG_INVAL_ADDR 寄存器不存在
SREG_STATE_T is_reg_exist(uint16_t reg_addr)
{
    if (__sreg_get_baseaddr(reg_addr, 0) != SREG_OK)
    {
        return SREG_INVAL_ADDR;
    }
    return SREG_OK;
}

/// @brief 写软件寄存器数据
/// @param reg_addr 软件寄存器地址
/// @param buf 源数据缓存区
/// @param data_size 源数据的字节大小
/// @retval SREG_OK 写成功
/// @retval SREG_PTR_NULL 空指针
/// @retval SREG_INVAL_ADDR 无效寄存器地址
/// @retval SREG_PERM_DENIED 权限不足，变量只读
/// @retval SREG_SIZE_ERROR 数据大小错误
/// @retval SREG_OVER_RANGE 数据超出范围（数据超出有效范围）
/// @retval SREG_LOCAL_BUSY 状态忙（数据处理/状态管理繁忙）
/// @retval SREG_STATE_CONFLICT 设备状态冲突（当前所处状态/模式，不支持当前操作）
/// @retval SREG_PARA_CONFLICT 参数冲突（已经设置的参数，不兼容当前操作）
/// @note 如果有写回调函数，先调用写回调函数，此时，只有写回调函数返回 SREG_OK 时，才实际写入软件寄存器
SREG_STATE_T sreg_write(uint16_t reg_addr, void *buf, size_t data_size)
{
    if (buf == 0)
    {
        return SREG_PTR_NULL;
    }

    sreg_struct_t *t_hsreg = 0;
    SREG_STATE_T t_state = __sreg_get_baseaddr(reg_addr, &t_hsreg);
    if (t_state != SREG_OK)
    {
        return t_state;
    }

    if (t_hsreg->perm == SREG_PERM_RO)
    {
        return SREG_PERM_DENIED;
    }
    if (t_hsreg->var_size != data_size)
    {
        return SREG_SIZE_ERROR;
    }

    if (t_hsreg->write_callback != 0)
    {
        SREG_STATE_T t_state = t_hsreg->write_callback((void *)t_hsreg, buf, data_size);
        if (t_state != SREG_OK)
        {
            return t_state;
        }
    }
    memcpy((void *)t_hsreg->var_addr, buf, data_size);

    return SREG_OK;
}

/// @brief 读软件寄存器数据
/// @param reg_addr 软件寄存器地址
/// @param buf 存放读取的数据的缓存区
/// @param data_size 数据的字节大小
/// @retval SREG_OK 写成功
/// @retval SREG_PTR_NULL 空指针
/// @retval SREG_INVAL_ADDR 无效寄存器地址
/// @retval SREG_PERM_DENIED 权限不足，变量只写
/// @retval SREG_SIZE_ERROR 数据大小错误
SREG_STATE_T sreg_read(uint16_t reg_addr, void *buf, size_t data_size)
{
    if (buf == 0)
    {
        return SREG_PTR_NULL;
    }

    sreg_struct_t *t_hsreg = 0;
    SREG_STATE_T t_state = __sreg_get_baseaddr(reg_addr, &t_hsreg);
    if (t_state != SREG_OK)
    {
        return t_state;
    }

    if (t_hsreg->perm == SREG_PERM_WO)
    {
        return SREG_PERM_DENIED;
    }
    if (t_hsreg->var_size != data_size)
    {
        return SREG_SIZE_ERROR;
    }

    memcpy(buf, t_hsreg->var_addr, data_size);

    return SREG_OK;
}

/// @brief 获取寄存器内存的字节大小
/// @param reg_addr 软件寄存器地址
/// @param size_buf 读取的内存的字节大小的缓存区
/// @retval SREG_OK 写成功
/// @retval SREG_PTR_NULL 空指针
/// @retval SREG_INVAL_ADDR 无效寄存器地址
SREG_STATE_T sreg_get_mem_size(uint16_t reg_addr, size_t *size_buf)
{
    if (size_buf == 0)
    {
        return SREG_PTR_NULL;
    }

    sreg_struct_t *t_hsreg = 0;
    SREG_STATE_T t_state = __sreg_get_baseaddr(reg_addr, &t_hsreg);
    if (t_state != SREG_OK)
    {
        return t_state;
    }

    *size_buf = t_hsreg->var_size;

    return SREG_OK;
}
