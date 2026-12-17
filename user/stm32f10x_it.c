#include "bsp_config.h"
#include "task_com.h"
#include "task_can.h"
#include "crc_check.h"

extern uint8_t device_addr;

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

        tcan_send_callback();
    }
}

void USB_LP_CAN1_RX0_IRQHandler(void)
{
    if (CAN1->RF0R & (3 << 0))
    {
        uint8_t can_frame_buf[1 + 1 + TCAN_FRAME_MAX_SIZE + 1];
        if (bsp_can_rece_std(&can_frame_buf[2]) == 0)
        {
            uint8_t t_size = can_frame_buf[3] & 0x0F;
            can_frame_buf[0] = device_addr;
            can_frame_buf[1] = FUNC_CODE_CAN_RECE_FRAME;
            can_frame_buf[1 + 1 + 2 + t_size] = crc8_smbus(can_frame_buf, 1 + 1 + 2 + t_size);
            task_send_usart(can_frame_buf, 1 + 1 + 2 + t_size + 1);
        }
    }
}
