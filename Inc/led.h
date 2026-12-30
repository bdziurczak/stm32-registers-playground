#ifndef LED_H
#define LED_H
#include "stm32l476xx.h"

void ConfigureLED();
void LED_ON();
void LED_OFF();
void LED_TOGGLE();

void LED_PwmPinSetup();

#endif