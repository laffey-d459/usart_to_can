#include "task_sensor.h"
#include "bsp_config.h"

#define KEY_TIM_DEBOUNCE (20)          // 消抖时间（单位 ms）
#define KEY_TIM_RESTORE_FACTORY (3000) // 长按阈值--恢复出厂设置（单位 ms）

static uint8_t key_scan(uint16_t call_period);

void task_sensor_init(void)
{
}

void task_sensor(void)
{
    static uint16_t press_time = 0;
    if (key_scan(TASK_SENSOR_PERIOD) == 1)
    {
        press_time += TASK_SENSOR_PERIOD;
    }
    else
    {
        press_time = 0;
    }
    if (press_time >= KEY_TIM_RESTORE_FACTORY)
    {
        EE_WriteVariable(VADDR_VERSION, 0x0000);
        __set_FAULTMASK(1);
        NVIC_SystemReset();
    }
}

/// @brief 按键扫描
/// @param call_period
/// @retval 0 没有按键按下
/// @retval 1 已按下
static uint8_t key_scan(uint16_t call_period)
{
    static uint8_t state_key = 0;
    static uint16_t key_delay = 0;
    switch (state_key)
    {
    case 0:
        if (bsp_gpio_get_key() == 0)
        {
            state_key++;
        }
        break;
    case 1:
        key_delay += call_period;
        if (key_delay >= KEY_TIM_DEBOUNCE)
        {
            key_delay = 0;
            state_key++;
        }
        break;
    case 2:
        if (bsp_gpio_get_key() == 0)
        {
            return 1;
        }
        else
        {
            state_key = 0;
        }
        break;
    default:
        state_key = 0;
        break;
    }
    return 0;
}
