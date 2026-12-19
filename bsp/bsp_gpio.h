#ifndef _BSP_GPIO_H_
#define _BSP_GPIO_H_

#include "stm32f10x_gpio.h"

static inline uint8_t bsp_gpio_get_key(void) __attribute__((__always_inline__));
static inline void bsp_gpio_set_led(uint8_t state) __attribute__((__always_inline__));
static inline void bsp_gpio_toggle_led(void) __attribute__((__always_inline__));

#define PORT_USART2_TX GPIOA
#define PIN_USART2_TX GPIO_Pin_2
#define PORT_USART2_RX GPIOA
#define PIN_USART2_RX GPIO_Pin_3

#define PORT_CAN_TX GPIOA
#define PIN_CAN_TX GPIO_Pin_12
#define PORT_CAN_RX GPIOA
#define PIN_CAN_RX GPIO_Pin_11

#define PORT_KEY GPIOB
#define PIN_KEY GPIO_Pin_12

#define PORT_LED GPIOA
#define PIN_LED GPIO_Pin_10

void bsp_gpio_usart2_init(void);
void bsp_gpio_can_init(void);
void bsp_gpio_key_init(void);
void bsp_gpio_led_init(void);

/// @brief 获取当前按键引脚电平
/// @param void
/// @retval 0 低电平
/// @retval 1 高电平
static inline uint8_t bsp_gpio_get_key(void)
{
    return ((PORT_KEY->IDR & PIN_KEY) != (uint32_t)Bit_RESET) ? 1 : 0;
}

/// @brief 设置led亮灭
/// @param state 指定的状态：
///         0 灭；
///         1 亮；
/// @return void
static inline void bsp_gpio_set_led(uint8_t state)
{
    if (state == 0)
    {
        PORT_LED->BSRR = PIN_LED;
    }
    else
    {
        PORT_LED->BRR = PIN_LED;
    }
}

/// @brief 翻转led状态
/// @param void
/// @return void
static inline void bsp_gpio_toggle_led(void)
{
    (PORT_LED->ODR ^= PIN_LED);
}

#endif
