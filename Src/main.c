#include "main.h"
#include "stm32l476xx.h"
// PA2 - usart tx
// PA3 - usart rx

// UART TX Configuration
//  we use usart2
//  set gpioa_mode2 to output mode (01)
//  set gpioa_afsel2 to

#define UART2_TIMER 500

volatile uint32_t Tick;
uint32_t Timer_UART2;

#define LED_ON (GPIOA->BSRR = GPIO_BSRR_BS6)
#define LED_OFF (GPIOA->BSRR = GPIO_BSRR_BR6)

#define PC13 (1 << 13)

void UART2_SendString(char *str);
void ConfigureButtonEXTI();

int main(void) {
  // 1s = 4000000
  SysTick_Config(4000000 / 1000);
  Timer_UART2 = GetSystemTick();

  UART2_Config();
  ConfigureLED();
  ConfigureButtonB1();

  char receive_ch;
  while (1) {

    if ((GetSystemTick() - Timer_UART2) > UART2_TIMER) {
      Timer_UART2 = GetSystemTick();
      UART2_SendString("ZUZANNA\r\n");
    }

    uint8_t status_getchar = UART2_GetChar(&receive_ch);

    if (!status_getchar) {
      if (receive_ch == '1') {
        LED_ON;
      } else if (receive_ch == '0') {
        LED_OFF;
      }
    }

    // SYSCFG_EXTICR4 - there is EXTI4, we want to run it for button connected
    // to PC13 GPIO
    SYSCFG_EXTICR4_
  }
}

void UART2_Config() {
  RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN; // set clock for gpio port

  // PA2 - TX
  // PA3 - RX
  GPIOA->MODER &=
      ~(GPIO_MODER_MODE2 | GPIO_MODER_MODE3); // set gpio to alternative mode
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

uint8_t UART2_GetChar(char *ch) {
  if (USART2->ISR & USART_ISR_RXNE) {
    *ch = USART2->RDR;
    return 0; // Data received
  }
  return 1; // Data not received
}

void UART2_SendChar(char ch) {
  Timer_UART2 = GetSystemTick();
  while (!(USART2->ISR & USART_ISR_TXE)) {
  }
  USART2->TDR = ch;
}

void UART2_SendString(char *str) {
  while (*str != '\0') {
    UART2_SendChar(*str++);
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

void ConfigureButtonB1(void) {
  RCC->AHB2ENR |= RCC_AHB2ENR_GPIOCEN;
  GPIOC->MODER &= ~(GPIO_MODER_MODE13);
  GPIOC->PUPDR &= ~(GPIO_PUPDR_PUPD13);
}

void ConfigureButtonEXTI() {
  // SYSCFG_EXTICR4 - there is EXTI4, we want to run it for button connected to
  // PC13 GPIO
  SYSCFG->EXTICR[3] |= SYSCFG_EXTICR4_EXTI13_PC; // set on 0010
  EXTI->IMR1 |= EXTI_IMR1_IM13;                  // unmask interrupt;
  // falling edge because when pressed button pin changes state from 1 to 0
  EXTI->FTSR1 |= EXTI_FTSR1_FT13;
}

uint32_t ReadButtonB1() {
  uint32_t isPushed = !(GPIOC->IDR & PC13);
  return isPushed;
}