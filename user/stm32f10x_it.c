#include "bsp_config.h"
#include "task_com.h"

void NMI_Handler(void)
{
}

void HardFault_Handler(void)
{
    while (1)
    {
    }
}

void MemManage_Handler(void)
{
    while (1)
    {
    }
}

void BusFault_Handler(void)
{
    while (1)
    {
    }
}

void UsageFault_Handler(void)
{
    while (1)
    {
    }
}

void SVC_Handler(void)
{
}

void DebugMon_Handler(void)
{
}

void PendSV_Handler(void)
{
}

void SysTick_Handler(void)
{
}

void USART2_IRQHandler(void)
{
    uint32_t t_sr = USART2->SR;

    if ((t_sr & (1 << 4)) != 0) // IDLE
    {
        (void)USART2->SR;
        (void)USART2->DR;

        DMA1_Channel6->CCR &= (uint16_t)(~DMA_CCR6_EN);
        task_analy_usart_frame(dma_usart_rx_buf, sizeof(dma_usart_rx_buf) - DMA1_Channel6->CNDTR);
        start_usart_rx_dma((uint32_t)dma_usart_rx_buf, DMA_USART_RX_BUF_SIZE);
    }

    if ((t_sr & (1 << 6)) != 0) // TC
    {
        USART2->SR &= ~(1 << 6);

        task_send_callback();
    }
}

void USB_HP_CAN1_TX_IRQHandler(void)
{
    if (CAN1->TSR & ((1 << 0) | (1 << 8) | (1 << 16)))
    {

        CAN1->TSR |= ((1 << 0) | (1 << 8) | (1 << 16));
    }
}

void USB_LP_CAN1_RX0_IRQHandler(void)
{
    if (CAN1->RF0R & (3 << 0))
    {

        CAN1->RF0R |= (1 << 5);
    }
}
