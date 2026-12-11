#include "main.h"

#define UART2_TIMER 500

volatile uint32_t Tick;
uint32_t Timer_UART2;

#define LED_ON (GPIOA->BSRR = GPIO_BSRR_BS6)
#define LED_OFF (GPIOA->BSRR = GPIO_BSRR_BR6)
#define LED_TOGGLE (GPIOA->ODR ^= GPIO_ODR_OD6)
#define PC13 (1 << 13)

char buffer[1000];
uint32_t buffer_index = 0;

void UART2_SendString(char *str);

int8_t isUartSending;

int main(void) {
  // 1s = 4000000
  SysTick_Config(4000000 / 1000);
  Timer_UART2 = GetSystemTick();

  UART2_Config();
  UART2_ConfigureRXNE();
  ConfigureLED();

  isUartSending = 1;

  while (1) {
    if (!isUartSending) {
      LED_ON;
      memset(buffer, 0, sizeof(buffer));
    }
    // if (isUartSending) {
    //  uint8_t status_getchar = UART2_GetChar(&receive_ch);
    // }
    // if (!status_getchar) {
    //   if (receive_ch == '1') {
    //     LED_ON;
    //   } else if (receive_ch == '0') {
    //     LED_OFF;
    //   }
    // }
  }
}

uint8_t UART2_GetChar(char *ch) {
  if (USART2->ISR & USART_ISR_RXNE) {
    *ch = USART2->RDR;
    return 0; // Data received
  }
  return 1; // Data not received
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

// Przerwanie które mnie ciekawei to USART RXNE z bitem enable control RXNEIE
void UART2_ConfigureRXNE() {
  USART2->CR1 |= USART_CR1_RXNEIE; // odblokuj przerwanie
  // jest w rejestrze USART_ISR pole RXNE, obczaj to
  // dane pobieram z USART_RDR
  NVIC_SetPriority(USART2_IRQn, 0);
  NVIC_EnableIRQ(USART2_IRQn);
}

void USART2_IRQHandler() {
  if (USART2->ISR & USART_ISR_RXNE) { // to jest chyba niepotrzebne totalnie
    char fetched = USART2->RDR;

    // obsługa '\0'
    if (!fetched) {
      isUartSending = 0;
      // wyłącz pobieranie
      return;
    }

    buffer[buffer_index % (sizeof(buffer) / sizeof(char))] = fetched;
  }
}