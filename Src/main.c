
#include "main.h"
#include "stm32l476xx.h"
#include <stdint.h>


// PA2 - usart tx
//PA3 - usart rx

//UART TX COnfiguration
// we use usart2
// set gpioa_mode2 to output mode (01)
// set gpioa_afsel2 to

int main(void) {

  while (1) {
  }
}

void UART2_Config() {
  RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN; // set clock for gpio port

  //PA2 - TX
  GPIOA->MODER &= ~(GPIO_MODER_MODE2_0); // set gpio to alternative mode  
  GPIOA->AFR[0] |= (7U << GPIO_AFRL_AFSEL2_Pos); //set alternate function to af7 - usart2_tx

  //PA3 - RX
  GPIOA->MODER &= ~(GPIO_MODER_MODE3_0); // set gpio to alternative mode
  GPIOA->AFR[0] |= (7U << GPIO_AFRL_AFSEL3_Pos); // set alternate function to af7 - usart2_rx
  GPIOA->OTYPER |= GPIO_OTYPER_OT3; // set open drain

  RCC->APB1ENR1 |= RCC_APB1ENR1_USART2EN; // enable clock for usart2
  USART2->BRR = (4000000U + 115200 / 2U) / 115200U; //set baud rate to 115200

}