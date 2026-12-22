#include "bsp_config.h"
#include "misc.h"
#include "task_data.h"

/// @brief 板级初始化
/// @param void
/// @return void
void board_init(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_4);
    NVIC_InitTypeDef nvic_init_struct;
    nvic_init_struct.NVIC_IRQChannelCmd = ENABLE;
    nvic_init_struct.NVIC_IRQChannel = USART2_IRQn;
    nvic_init_struct.NVIC_IRQChannelPreemptionPriority = 2;
    nvic_init_struct.NVIC_IRQChannelSubPriority = 0;
    NVIC_Init(&nvic_init_struct);
    nvic_init_struct.NVIC_IRQChannel = USB_HP_CAN1_TX_IRQn;
    nvic_init_struct.NVIC_IRQChannelPreemptionPriority = 3;
    nvic_init_struct.NVIC_IRQChannelSubPriority = 0;
    nvic_init_struct.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&nvic_init_struct);
    nvic_init_struct.NVIC_IRQChannel = USB_LP_CAN1_RX0_IRQn;
    nvic_init_struct.NVIC_IRQChannelPreemptionPriority = 3;
    nvic_init_struct.NVIC_IRQChannelSubPriority = 0;
    NVIC_Init(&nvic_init_struct);
    nvic_init_struct.NVIC_IRQChannel = TIM1_UP_IRQn;
    nvic_init_struct.NVIC_IRQChannelPreemptionPriority = 1;
    nvic_init_struct.NVIC_IRQChannelSubPriority = 0;
    NVIC_Init(&nvic_init_struct);

    bsp_periph_clock_init();

    task_data_init();

    bsp_gpio_usart2_init();
    bsp_gpio_can_init();
    bsp_gpio_key_init();
    bsp_gpio_led_init();

    bsp_dma1_ch6_init();
    bsp_dma1_ch7_init();

    bsp_uart2_init();

    bsp_can_init();

    bsp_tim1_init();
    bsp_tim2_init();
}
