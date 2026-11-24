#ifndef MAIN_H
#define MAIN_H

#include "stm32l4xx.h"
#include "stm32l476xx.h"
#include <stdint.h>

#define UART2_TIMER 500

volatile uint32_t Tick;
volatile uint32_t Timer_UART2;

void UART2_Config();
uint32_t GetSystemTick();

#endif