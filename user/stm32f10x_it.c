#include "bsp_config.h"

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

void DMA1_Channel7_IRQHandler(void)
{
    if (DMA1->ISR & (1 << 25))
    {

        DMA1->IFCR = (1 << 25);
    }
}

void USART2_IRQHandler(void)
{
    if (USART2->SR & (1 << 4))
    {

        (void)USART2->SR;
        (void)USART2->DR;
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
