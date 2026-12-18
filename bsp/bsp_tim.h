#ifndef _BSP_TIM_H_
#define _BSP_TIM_H_

void bsp_tim2_init(void);

/// @brief 指定的ms级时间转成对应定时器的tick
/// @param MS 指定的ms级时间
/// @return 转换出的定时器的tick
#define TIM_MS_TO_TICK(MS) (uint32_t)(MS * 2)

/// @brief 运行周期任务
/// @param ID 定时任务ID（仅支持任意数字）
/// @param T 任务的周期（单位 ms）（取值 0 ~ 65535/TIM_MS_TO_TICK(1) ）
/// @param FUNC 任务函数指针
/// @return void
/// @note CLOCK_TASK(1, 2){TASK_A();}，代表每 2ms 调用一次 TASK_A
#define CLOCK_TASK(ID, T, FUNC)                                                 \
    do                                                                          \
    {                                                                           \
        static uint16_t s_tick_##ID = 0;                                        \
        uint16_t curr_tick = TIM2->CNT;                                         \
        if ((uint16_t)(curr_tick - s_tick_##ID) >= (uint16_t)TIM_MS_TO_TICK(T)) \
        {                                                                       \
            s_tick_##ID = curr_tick;                                            \
            FUNC();                                                             \
        }                                                                       \
    } while (0)

#endif
