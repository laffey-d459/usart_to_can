#include "bsp_config.h"
#include "misc.h"

/// @brief 板级初始化
/// @param void
/// @return void
void board_init(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_4);
    NVIC_InitTypeDef nvic_init_struct;
    nvic_init_struct.NVIC_IRQChannelCmd = ENABLE;
    nvic_init_struct.NVIC_IRQChannel = DMA1_Channel7_IRQn;
    nvic_init_struct.NVIC_IRQChannelPreemptionPriority = 4;
    nvic_init_struct.NVIC_IRQChannelSubPriority = 0;
    NVIC_Init(&nvic_init_struct);
    nvic_init_struct.NVIC_IRQChannel = USART2_IRQn;
    nvic_init_struct.NVIC_IRQChannelPreemptionPriority = 3;
    nvic_init_struct.NVIC_IRQChannelSubPriority = 0;
    NVIC_Init(&nvic_init_struct);

    bsp_periph_clock_init();

    bsp_gpio_usart2_init();
    bsp_gpio_can_init();

    bsp_dma1_ch6_init();
    bsp_dma1_ch7_init();

    bsp_uart2_init();
}
