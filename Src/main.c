#include "main.h"
#include "uart2.h"
#include "led.h"
#include "timer.h"
#include "sys_tick.h"
#include "adc.h"

#define SECOND (4000000 / 1000)

int main(void) {
  SysTick_Config(SECOND);
  ADC_Configure();
  ADC_Input0GpioConfigure();
  ADC_ChannelSelection();

  uint32_t adcSample;

  while (1) {
    ADC_Conversion();
    adcSample = ADC_ReadData();
  }
}

