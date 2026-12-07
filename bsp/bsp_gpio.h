#ifndef _BSP_GPIO_H_
#define _BSP_GPIO_H_

#include "stm32f10x_gpio.h"

#define PORT_USART2_TX GPIOA
#define PIN_USART2_TX GPIO_Pin_2
#define PORT_USART2_RX GPIOA
#define PIN_USART2_RX GPIO_Pin_3

#define PORT_CAN_TX GPIOA
#define PIN_CAN_TX GPIO_Pin_12
#define PORT_CAN_RX GPIOA
#define PIN_CAN_RX GPIO_Pin_11

void bsp_gpio_usart2_init(void);
void bsp_gpio_can_init(void);

#endif
