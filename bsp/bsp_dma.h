#ifndef _BSP_DMA_H_
#define _BSP_DMA_H_

#include "stm32f10x_dma.h"

void bsp_dma1_ch6_init(void);
void bsp_dma1_ch7_init(void);

/// @brief 启动uart2_rx的dma通道
/// @param mem_addr 数据地址
/// @param data_size 数据大小
/// @return void
static inline void start_uart2_rx_dma(uint32_t mem_addr, uint16_t data_size)
{
    DMA1_Channel6->CCR &= (uint16_t)(~DMA_CCR6_EN); // 失能

    DMA1_Channel6->CMAR = mem_addr;
    DMA1_Channel6->CNDTR = data_size;

    DMA1_Channel6->CCR |= DMA_CCR6_EN; // 使能
}

/// @brief 启动uart2_tx的dma通道
/// @param mem_addr 数据地址
/// @param data_size 数据大小
/// @return void
static inline void start_uart2_tx_dma(uint32_t mem_addr, uint16_t data_size)
{
    DMA1_Channel7->CCR &= (uint16_t)(~DMA_CCR7_EN); // 失能

    DMA1_Channel7->CMAR = mem_addr;
    DMA1_Channel7->CNDTR = data_size;

    DMA1_Channel7->CCR |= DMA_CCR7_EN; // 使能
}

#endif
