#include "bsp_gpio.h"

/// @brief usart2的gpio初始化
/// @param void
/// @return void
void bsp_gpio_usart2_init(void)
{
    GPIO_InitTypeDef gpio_init_struct;

    gpio_init_struct.GPIO_Pin = PIN_USART2_TX;
    gpio_init_struct.GPIO_Mode = GPIO_Mode_AF_PP;
    gpio_init_struct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(PORT_USART2_TX, &gpio_init_struct);
    gpio_init_struct.GPIO_Pin = PIN_USART2_RX;
    gpio_init_struct.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_Init(PORT_USART2_RX, &gpio_init_struct);
}

/// @brief can的gpio初始化
/// @param void
/// @return void
void bsp_gpio_can_init(void)
{
    GPIO_InitTypeDef gpio_init_struct;

    gpio_init_struct.GPIO_Pin = PIN_CAN_TX;
    gpio_init_struct.GPIO_Mode = GPIO_Mode_AF_PP;
    gpio_init_struct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(PORT_CAN_TX, &gpio_init_struct);
    gpio_init_struct.GPIO_Pin = PIN_CAN_RX;
    gpio_init_struct.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_Init(PORT_CAN_RX, &gpio_init_struct);
}

/// @brief 按键的gpio初始化
/// @param void
/// @return void
void bsp_gpio_key_init(void)
{
    GPIO_InitTypeDef gpio_init_struct;

    gpio_init_struct.GPIO_Pin = PIN_KEY;
    gpio_init_struct.GPIO_Mode = GPIO_Mode_IPU;
    gpio_init_struct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(PORT_KEY, &gpio_init_struct);
}

/// @brief led的gpio初始化
/// @param void
/// @return void
void bsp_gpio_led_init(void)
{
    GPIO_InitTypeDef gpio_init_struct;

    GPIO_WriteBit(PORT_LED, PIN_LED, Bit_SET);
    gpio_init_struct.GPIO_Pin = PIN_LED;
    gpio_init_struct.GPIO_Mode = GPIO_Mode_Out_PP;
    gpio_init_struct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(PORT_LED, &gpio_init_struct);
}
