#include "uart2.h"
#include <string.h>

volatile uint32_t buffer_index = 0;
volatile int8_t isUartSending = 1;
static char *buffer;
static int buffer_len;

void UART2_Config(char *buf, uint32_t buf_len) {
  buffer = buf;
  buffer_len = buf_len;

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

  GPIOA->OTYPER &= ~GPIO_OTYPER_OT3; // set open drain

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
  if (USART2->ISR & USART_ISR_ORE) {
    USART2->ICR = USART_ICR_ORECF;
  }
  if (USART2->ISR & USART_ISR_RXNE) { 
    char fetched = USART2->RDR;

    // handling '\0'
    if (!fetched || fetched == '\r' || fetched == '\n') {
      isUartSending = 0;
      buffer[buffer_len - 1] = '\0';
      return;
    }

    // -1 to accomodate for last \0 element
    buffer[buffer_index % (buffer_len - 1)] = fetched;
    buffer_index++;
  }
}

void UART2_HandleIncomingStream(void (*action)(void)) {
    if(isUartSending) { 
      return; 
    }
    
    if (action != NULL) {
      action(); 
    }

    memset(buffer, 0, sizeof(buffer));
    isUartSending = 1;
    buffer_index = 0;
}