#ifndef _BSP_DMA_H_
#define _BSP_DMA_H_

#include "stm32f10x_dma.h"

static inline void start_usart_rx_dma(uint32_t mem_addr, uint16_t data_size) __attribute__((__always_inline__));
static inline void start_usart_tx_dma(uint32_t mem_addr, uint16_t data_size) __attribute__((__always_inline__));

#define DMA_USART_RX_BUF_SIZE 128

extern uint8_t dma_usart_rx_buf[DMA_USART_RX_BUF_SIZE];

void bsp_dma1_ch6_init(void);
void bsp_dma1_ch7_init(void);

/// @brief 启动 usart tx 的 dma 转运
/// @param mem_addr 数据地址
/// @param data_size 数据大小
/// @return void
static inline void start_usart_rx_dma(uint32_t mem_addr, uint16_t data_size)
{
    DMA1_Channel6->CCR &= (uint16_t)(~DMA_CCR6_EN);
    DMA1_Channel6->CMAR = mem_addr;
    DMA1_Channel6->CNDTR = data_size;
    DMA1_Channel6->CCR |= DMA_CCR6_EN;
}

/// @brief 启动 usart tx 的 dma 转运
/// @param mem_addr 数据地址
/// @param data_size 数据大小
/// @return void
static inline void start_usart_tx_dma(uint32_t mem_addr, uint16_t data_size)
{
    DMA1_Channel7->CCR &= (uint16_t)(~DMA_CCR7_EN);
    DMA1_Channel7->CMAR = mem_addr;
    DMA1_Channel7->CNDTR = data_size;
    DMA1_Channel7->CCR |= DMA_CCR7_EN;
}

#endif
