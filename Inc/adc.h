#ifndef ADC_H
#define ADC_H
#include "stm32l476xx.h"


void ADC_Configure();
void ADC_Input0GpioConfigure();
void ADC_ChannelSelection();
void ADC_Conversion();
uint32_t ADC_ReadData();

#endif