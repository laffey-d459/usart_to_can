#include "task_sensor.h"
#include "bsp_config.h"
#include "task_com.h"

#define KEY_TIM_DEBOUNCE (20)          // 消抖时间（单位 ms）
#define KEY_TIM_RESTORE_FACTORY (3000) // 长按阈值--恢复出厂设置（单位 ms）

static void task_key(uint16_t call_period);
static void task_led(uint16_t call_period);
static uint8_t key_scan(uint16_t call_period);

void task_sensor_init(void)
{
}

void task_sensor(void)
{
    task_key(TASK_SENSOR_PERIOD);
    task_led(TASK_SENSOR_PERIOD);
}

/// @brief LED 任务
/// @param call_period 任务调用周期
/// @return void
static void task_led(uint16_t call_period)
{
    static uint8_t state_key = 0;
    static uint16_t led_time = 0;

    switch (state_key)
    {
    case 0:
        led_time++;
        if (led_time % 100 == 0)
        {
            bsp_gpio_toggle_led();
        }
        if (led_time > 600)
        {
            led_time = 0;
            state_key++;
        }

        break;
    case 1:
        bsp_gpio_set_led(1);
        break;
    default:
        state_key = 0;
        break;
    }
}

/// @brief 按键任务
/// @param call_period 任务调用周期
/// @return void
static void task_key(uint16_t call_period)
{
    static uint8_t state_key = 0;
    static uint16_t press_time = 0;
    tdata_mes_t t_mes;

    switch (state_key)
    {
    case 0:
        if (key_scan(call_period) == 1)
        {
            press_time += call_period;
        }
        else
        {
            press_time = 0;
        }
        if (press_time >= KEY_TIM_RESTORE_FACTORY)
        {
            state_key++;
        }
        break;
    case 1:
        // 请求恢复出厂设置
        t_mes.cmd = TDATA_CMD_INTE_WRITE_SREG;
        t_mes.data = 0x4641;
        t_mes.sreg_addr = 0x00F0;
        if (tdata_post_mes(&t_mes) == 0)
        {
            state_key++;
        }
        else
        {
            break;
        }
    case 2:
        // 请求复位
        t_mes.cmd = TDATA_CMD_INTE_WRITE_SREG;
        t_mes.data = 0x5253;
        t_mes.sreg_addr = 0x00F1;
        if (tdata_post_mes(&t_mes) == 0)
        {
            state_key = 0;
        }
        break;
    default:
        state_key = 0;
        break;
    }
}

/// @brief 按键扫描
/// @param call_period 任务调用周期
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
