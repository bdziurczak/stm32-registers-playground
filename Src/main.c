#include "main.h"
#include "uart2.h"

#define UART2_TIMER 500
#define PC13 (1 << 13)

static inline void LED_ON() { 
  GPIOA->BSRR = GPIO_BSRR_BS6; 
}

static inline void LED_OFF() { 
  GPIOA->BSRR = GPIO_BSRR_BR6; 
}

static inline void LED_TOGGLE() { 
  GPIOA->ODR ^= GPIO_ODR_OD6; 
}

volatile uint32_t Tick;
uint32_t Timer_UART2;

#define BUFFER_LENGTH 15
char buffer[BUFFER_LENGTH];

int main(void) {
  // 1s = 4000000
  SysTick_Config(4000000 / 1000);
  Timer_UART2 = GetSystemTick();

  UART2_Config(buffer, BUFFER_LENGTH);
  UART2_ConfigureRXNE();
  ConfigureLED();
  LED_OFF();

  while (1) {
    UART2_HandleIncomingStream(LED_ON);
  }
}

void SysTick_Handler() { Tick++; }

uint32_t GetSystemTick() { return Tick; }

void ConfigureLED(void) {
  RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;

  GPIOA->MODER |= GPIO_MODER_MODE6_0;
  GPIOA->MODER &= ~(GPIO_MODER_MODE6_1);

  GPIOA->OTYPER &= ~(GPIO_OTYPER_OT6);
  GPIOA->OSPEEDR &= ~(GPIO_OSPEEDER_OSPEEDR6);

  GPIOA->PUPDR &= ~(GPIO_PUPDR_PUPD6);
}

