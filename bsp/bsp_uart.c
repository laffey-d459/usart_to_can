#include "bsp_uart.h"
#include "stm32f10x_usart.h"

uint16_t usart_baund = 1152; // 串口波特率

/// @brief uart2初始化
/// @param void
/// @return void
void bsp_uart2_init(void)
{
    USART_InitTypeDef uart_init_struct;

    uart_init_struct.USART_BaudRate = usart_baund * 100;
    uart_init_struct.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    uart_init_struct.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
    uart_init_struct.USART_Parity = USART_Parity_No;
    uart_init_struct.USART_StopBits = USART_StopBits_1;
    uart_init_struct.USART_WordLength = USART_WordLength_8b;
    USART_Init(USART2, &uart_init_struct);

    USART_DMACmd(USART2, USART_DMAReq_Rx | USART_DMAReq_Tx, ENABLE);

    USART_ClearITPendingBit(USART2, USART_IT_IDLE);
    USART_ITConfig(USART2, USART_IT_IDLE, ENABLE);
    USART_ClearITPendingBit(USART2, USART_IT_TC);
    USART_ITConfig(USART2, USART_IT_TC, ENABLE);

    USART_Cmd(USART2, ENABLE);
}
