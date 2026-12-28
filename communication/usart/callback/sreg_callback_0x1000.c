#include "sreg_callback_0x1000.h"
#include "task_data.h"

/// @brief 0x1000 修改 CANID 过滤器组使能回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x1000callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CAN_FILTER_ENABLE, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x1001 修改 CANID 过滤器0 ID1 回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x1001callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER0_ID1, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x1002 修改 CANID 过滤器0 ID1 掩码回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x1002callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER0_ID1_MASK, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x1003 修改 CANID 过滤器0 ID2 回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x1003callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER0_ID2, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x1004 修改 CANID 过滤器0 ID2 掩码回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x1004callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER0_ID2_MASK, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x1005 修改 CANID 过滤器1 ID1 回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x1005callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER1_ID1, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x1006 修改 CANID 过滤器1 ID1 掩码回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x1006callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER1_ID1_MASK, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x1007 修改 CANID 过滤器1 ID2 回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x1007callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER1_ID2, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x1008 修改 CANID 过滤器1 ID2 掩码回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x1008callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER1_ID2_MASK, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x1009 修改 CANID 过滤器2 ID1 回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x1009callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER2_ID1, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x100A 修改 CANID 过滤器2 ID1 掩码回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x100Acallback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER2_ID1_MASK, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x100B 修改 CANID 过滤器2 ID2 回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x100Bcallback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER2_ID2, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x100C 修改 CANID 过滤器2 ID2 掩码回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x100Ccallback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER2_ID2_MASK, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x100D 修改 CANID 过滤器3 ID1 回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x100Dcallback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER3_ID1, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x100E 修改 CANID 过滤器3 ID1 掩码回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x100Ecallback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER3_ID1_MASK, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x100F 修改 CANID 过滤器3 ID2 回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x100Fcallback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER3_ID2, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x1010 修改 CANID 过滤器3 ID2 掩码回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x1010callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER3_ID2_MASK, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x1011 修改 CANID 过滤器4 ID1 回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x1011callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER4_ID1, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x1012 修改 CANID 过滤器4 ID1 掩码回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x1012callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER4_ID1_MASK, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x1013 修改 CANID 过滤器4 ID2 回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x1013callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER4_ID2, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x1014 修改 CANID 过滤器4 ID2 掩码回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x1014callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER4_ID2_MASK, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x1015 修改 CANID 过滤器5 ID1 回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x1015callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER5_ID1, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x1016 修改 CANID 过滤器5 ID1 掩码回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x1016callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER5_ID1_MASK, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x1017 修改 CANID 过滤器5 ID2 回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x1017callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER5_ID2, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x1018 修改 CANID 过滤器5 ID2 掩码回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x1018callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER5_ID2_MASK, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x1019 修改 CANID 过滤器6 ID1 回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x1019callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER6_ID1, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x101A 修改 CANID 过滤器6 ID1 掩码回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x101Acallback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER6_ID1_MASK, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x101B 修改 CANID 过滤器6 ID2 回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x101Bcallback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER6_ID2, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x101C 修改 CANID 过滤器6 ID2 掩码回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x101Ccallback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER6_ID2_MASK, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x101D 修改 CANID 过滤器7 ID1 回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x101Dcallback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER7_ID1, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x101E 修改 CANID 过滤器7 ID1 掩码回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x101Ecallback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER7_ID1_MASK, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x101F 修改 CANID 过滤器7 ID2 回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x101Fcallback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER7_ID2, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x1020 修改 CANID 过滤器7 ID2 掩码回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x1020callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER7_ID2_MASK, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x1021 修改 CANID 过滤器8 ID1 回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x1021callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER8_ID1, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x1022 修改 CANID 过滤器8 ID1 掩码回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x1022callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER8_ID1_MASK, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x1023 修改 CANID 过滤器8 ID2 回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x1023callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER8_ID2, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x1024 修改 CANID 过滤器8 ID2 掩码回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x1024callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER8_ID2_MASK, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x1025 修改 CANID 过滤器9 ID1 回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x1025callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER9_ID1, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x1026 修改 CANID 过滤器9 ID1 掩码回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x1026callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER9_ID1_MASK, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x1027 修改 CANID 过滤器9 ID2 回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x1027callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER9_ID2, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x1028 修改 CANID 过滤器9 ID2 掩码回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x1028callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER9_ID2_MASK, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x1029 修改 CANID 过滤器10 ID1 回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x1029callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER10_ID1, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x102A 修改 CANID 过滤器10 ID1 掩码回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x102Acallback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER10_ID1_MASK, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x102B 修改 CANID 过滤器10 ID2 回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x102Bcallback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER10_ID2, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x102C 修改 CANID 过滤器10 ID2 掩码回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x102Ccallback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER10_ID2_MASK, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x102D 修改 CANID 过滤器11 ID1 回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x102Dcallback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER11_ID1, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x102E 修改 CANID 过滤器11 ID1 掩码回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x102Ecallback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER11_ID1_MASK, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x102F 修改 CANID 过滤器11 ID2 回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x102Fcallback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER11_ID2, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x1030 修改 CANID 过滤器11 ID2 掩码回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x1030callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER11_ID2_MASK, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x1031 修改 CANID 过滤器12 ID1 回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x1031callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER12_ID1, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x1032 修改 CANID 过滤器12 ID1 掩码回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x1032callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER12_ID1_MASK, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x1033 修改 CANID 过滤器12 ID2 回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x1033callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER12_ID2, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x1034 修改 CANID 过滤器12 ID2 掩码回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x1034callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER12_ID2_MASK, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x1035 修改 CANID 过滤器13 ID1 回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x1035callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER13_ID1, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x1036 修改 CANID 过滤器13 ID1 掩码回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x1036callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER13_ID1_MASK, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x1037 修改 CANID 过滤器13 ID2 回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x1037callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER13_ID2, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x1038 修改 CANID 过滤器13 ID2 掩码回调
/// @param hsreg_table 软件寄存器注册表
/// @param buf 源数据缓存区
/// @param data_size 源数据字节大小
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x1038callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (EE_WriteVariable(VADDR_CANID_FILTER13_ID2_MASK, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}
