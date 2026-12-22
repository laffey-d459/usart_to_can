#include "bsp_tim.h"
#include "stm32f10x_usart.h"

/// @brief tim1初始化
/// @param void
/// @return void
/// @note 定时 0.5ms
void bsp_tim1_init(void)
{
    TIM_TimeBaseInitTypeDef tim_initstruct;
    tim_initstruct.TIM_CounterMode = TIM_CounterMode_Up;
    tim_initstruct.TIM_Period = 100;
    tim_initstruct.TIM_Prescaler = 18000 * 2 - 1;
    tim_initstruct.TIM_ClockDivision = TIM_CKD_DIV1;
    tim_initstruct.TIM_RepetitionCounter = 0;
    TIM_TimeBaseInit(TIM1, &tim_initstruct);

    TIM_SelectOnePulseMode(TIM1, TIM_OPMode_Single);

    TIM_ClearITPendingBit(TIM1, TIM_IT_Update);
    TIM_ITConfig(TIM1, TIM_IT_Update, ENABLE);

    TIM_Cmd(TIM1, DISABLE);
}

/// @brief tim2初始化
/// @param void
/// @return void
/// @note 周期 0.5ms
void bsp_tim2_init(void)
{
    TIM_TimeBaseInitTypeDef tim_initstruct;
    tim_initstruct.TIM_CounterMode = TIM_CounterMode_Up;
    tim_initstruct.TIM_Period = UINT16_MAX;
    tim_initstruct.TIM_Prescaler = 18000 * 2 - 1;
    TIM_TimeBaseInit(TIM2, &tim_initstruct);

    TIM_Cmd(TIM2, ENABLE);
}
