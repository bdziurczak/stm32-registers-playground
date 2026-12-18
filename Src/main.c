#include "main.h"
#include "uart2.h"
#include "led.h"

#define UART2_TIMER 500

volatile uint32_t Tick;
uint32_t Timer_UART2 = 0;


void SysTick_Handler();
uint32_t GetSystemTick();


int main(void) {

  SysTick_Config(4000000 / 1000);

  ConfigureLED();

  while (1) {
    if(GetSystemTick() - Timer_UART2 >= UART2_TIMER) {
      Timer_UART2 = GetSystemTick();
      LED_TOGGLE();
    }
  }
}

void SysTick_Handler() { Tick++; }

uint32_t GetSystemTick() { return Tick; }


