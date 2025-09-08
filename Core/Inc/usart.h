//
// Created by lamaper on 2025/9/2.
//

#ifndef __USART_H
#define __USART_H

#include "stm32f1xx_hal.h"
#include "stm32f1xx_hal_uart.h"
#include <string.h>

/* 外部句柄 */
extern UART_HandleTypeDef huart1;
extern DMA_HandleTypeDef hdma_tx;

/* 初始化 */
void USART1_UART_Init(void);

/* 普通发送 */
void UART_SendString(char *str);

/* DMA 发送 */
void UART_SendString_DMA(char *str);

#endif /* __USART_H */
