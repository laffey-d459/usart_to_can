#ifndef _BSP_CONFIG_H_
#define _BSP_CONFIG_H_

#include "stm32f10x.h"

#include "bsp_clock.h"
#include "bsp_gpio.h"
#include "bsp_dma.h"
#include "bsp_uart.h"
#include "bsp_can.h"
#include "bsp_eeprom.h"
#include "bsp_tim.h"

void board_init(void);

#endif
