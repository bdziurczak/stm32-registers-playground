#ifndef UART_2
#define UART_2
#include "stm32l476xx.h"


void UART2_Config(char *buf, uint32_t buf_len);
void UART2_ConfigureRXNE();
void USART2_IRQHandler();
uint8_t UART2_GetChar(char *ch);
void UART2_SendString(char *str);
void UART2_HandleIncomingStream(void (*action)(void));

#endif