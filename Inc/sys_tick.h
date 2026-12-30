#ifndef SYSTICK_H
#define SYSTICK_H
#include <stdint.h>

void SysTick_Handler();
uint32_t GetSystemTick();
#endif