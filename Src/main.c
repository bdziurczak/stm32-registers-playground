#include "main.h"
#include "stm32l476xx.h"
#include "uart2.h"
#include "led.h"
#include "timer.h"
#include "sys_tick.h"

#define TIMER 200

int main(void) {
  SysTick_Config(4000000 / 1000);
  uint32_t timer = GetSystemTick();
  ConfigureLED();
  LED_PwmPinSetup();

  TIM3_BaseConfiguration();
  TIM3_InterruptsConfiguration();
  TIM3_PwmConfiguration();
  TIM3_Start();
  
  uint32_t percentageBrightness = 0;
  int32_t step = 5;

  while (1) {
    if (GetSystemTick() - timer >= TIMER) {
      timer = GetSystemTick();
      TIM3->CCR1 = (((percentageBrightness * percentageBrightness) / 100) - 1);
      
      if (percentageBrightness == 100) step = -5;
      else if (percentageBrightness == 0) step = 5;
      percentageBrightness += step;
    }
  }
}

