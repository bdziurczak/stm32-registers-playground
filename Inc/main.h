#ifndef MAIN_H
#define MAIN_H

#include "stm32l4xx.h"
#include "stm32l476xx.h"
#include <stdint.h>
#include <string.h>

// PA5 - LD2
void ConfigureLED(void);

void ConfigureButtonB1(void);
uint32_t ReadButtonB1(void);

void UART2_Config();
uint32_t GetSystemTick();


uint8_t UART2_GetChar(char *ch);
void UART2_SendChar(char ch);
void UART2_ConfigureRXNE();
#endif