#ifndef TIMER_H
#define TIMER_H
#include "stm32l476xx.h"

void TIM3_BaseConfiguration();
void TIM3_Start();
void TIM3_InterruptsConfiguration();
void TIM3_PwmConfiguration();

#endif