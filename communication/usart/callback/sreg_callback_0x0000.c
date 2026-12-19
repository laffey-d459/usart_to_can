#include "sreg_callback_0x0000.h"
#include "task_data.h"

/// @brief 0x0001 修改 USART 设备地址回调
/// @param hsreg_table 软件寄存器表句柄
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_OVER_RANGE 数据超出范围
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x0001callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size > 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (t_data > 255)
    {
        return SREG_OVER_RANGE;
    }
    if (EE_WriteVariable(VADDR_DEVICE_ADDR, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x0002 修改 USART 波特率回调
/// @param hsreg_table 软件寄存器表句柄
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_OVER_RANGE 数据超出范围
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x0002callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size > 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (t_data > 20000 || t_data < 96)
    {
        return SREG_OVER_RANGE;
    }
    if (EE_WriteVariable(VADDR_USART_BAUND, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x0004 修改 CAN 时钟分频回调
/// @param hsreg_table 软件寄存器表句柄
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_OVER_RANGE 数据超出范围
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x0004callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size > 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (t_data > 1024 || t_data < 1)
    {
        return SREG_OVER_RANGE;
    }
    if (EE_WriteVariable(VADDR_CAN_CLOCK_PSC, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x0005 修改 CAN 位时间
/// @param hsreg_table 软件寄存器表句柄
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_OVER_RANGE 数据超出范围
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x0005callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    uint16_t t_bs1 = 0;
    uint16_t t_bs2 = 0;
    uint16_t t_sjw = 0;
    if (data_size > 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    t_bs1 = (t_data & 0x1F);
    t_bs2 = ((t_data >> 5) & 0x0F);
    t_sjw = ((t_data >> 9) & 0x07);
    if (t_bs1 > 16 || t_bs1 < 1 ||
        t_bs2 > 8 || t_bs2 < 1 ||
        t_sjw > 4 || t_sjw < 1)
    {
        return SREG_OVER_RANGE;
    }
    if (EE_WriteVariable(VADDR_CAN_BIT_TIME, t_data) != FLASH_COMPLETE)
    {
        return SREG_STATE_CONFLICT;
    }

    return SREG_OK;
}

/// @brief 0x00F0 恢复出厂设置回调
/// @param hsreg_table 软件寄存器表句柄
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_OVER_RANGE 数据超出范围
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x00F0callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (t_data != 0x4641) //'FA'
    {
        return SREG_OVER_RANGE;
    }
    EE_WriteVariable(VADDR_VERSION, 0x0000);

    return SREG_OK;
}

/// @brief 0x00F1 复位设备回调
/// @param hsreg_table 软件寄存器表句柄
/// @retval SREG_OK 操作成功
/// @retval SREG_SIZE_ERROR 数据长度错误
/// @retval SREG_OVER_RANGE 数据超出范围
/// @retval SREG_STATE_CONFLICT FLASH 出错
SREG_STATE_T sreg_0x00F1callback(void *hsreg_table, void *buf, size_t data_size)
{
    uint16_t t_data = 0;
    if (data_size != 2)
    {
        return SREG_SIZE_ERROR;
    }
    memcpy(&t_data, buf, data_size);
    if (t_data != 0x5253) //'RS'
    {
        return SREG_OVER_RANGE;
    }
    __set_FAULTMASK(1);
    NVIC_SystemReset();
    
    return SREG_OK;
}
