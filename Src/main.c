#include "main.h"
// PA2 - usart tx
// PA3 - usart rx

// UART TX Configuration
//  we use usart2
//  set gpioa_mode2 to output mode (01)
//  set gpioa_afsel2 to

char data_to_transmit[] = {'B', 'a', 'r', 't', 'e', 'k', ' '};
int main(void) {
  // 1s = 4000000
  SysTick_Config(4000000 / 1000);
  Timer_UART2 = GetSystemTick();

  uint32_t index = 0;
  UART2_Config();
  while (1) {
    if ((GetSystemTick() - Timer_UART2) > UART2_TIMER) {
      Timer_UART2 = GetSystemTick();
      
      while (!(USART2->ISR & USART_ISR_TXE)) {
      }

      // put data to transfer register
      USART2->TDR = data_to_transmit[index++];
      index %= (sizeof(data_to_transmit) / sizeof(data_to_transmit[0]));
    }
  }
}

void UART2_Config() {
  RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN; // set clock for gpio port

  // PA2 - TX
  // PA3 - RX
  GPIOA->MODER &= ~(GPIO_MODER_MODE2 | GPIO_MODER_MODE3); // set gpio to alternative mode
  GPIOA->MODER |= (GPIO_MODER_MODE2_1 | GPIO_MODER_MODE3_1);
  
  GPIOA->AFR[0] |=
      (7U << GPIO_AFRL_AFSEL2_Pos); // set alternate function to af7 - usart2_tx


  GPIOA->AFR[0] |=
      (7U << GPIO_AFRL_AFSEL3_Pos); // set alternate function to af7 - usart2_rx
  
  GPIOA->OTYPER |= GPIO_OTYPER_OT3; // set open drain

  RCC->APB1ENR1 |= RCC_APB1ENR1_USART2EN;           // enable clock for usart2
  USART2->BRR = (4000000U + 115200 / 2U) / 115200U; // set baud rate to 115200

  // USART_CR1 - M1, M0 already set to 0 at reset
  USART2->CR1 |= USART_CR1_UE | USART_CR1_TE | USART_CR1_RE; // Enable UART
}

void SysTick_Handler() { Tick++; }

uint32_t GetSystemTick() { return Tick; }