#include "timer.h"
#include "stm32l476xx.h"

void TIM3_BaseConfiguration() {
  RCC->APB1ENR1 |= RCC_APB1ENR1_TIM3EN;
  TIM3->PSC = (4 - 1);
  TIM3->ARR = (100 - 1);
}

void TIM3_Start() {
  TIM3->CNT = 0;
  TIM3->CR1 |= TIM_CR1_CEN;
}

void TIM3_InterruptsConfiguration() {
  TIM3->DIER |= TIM_DIER_UIE | TIM_DIER_CC1IE;
  NVIC_SetPriority(TIM3_IRQn, 0);
  NVIC_EnableIRQ(TIM3_IRQn);
}


void TIM3_IRQHandler() {
  if (TIM3->SR & TIM_SR_UIF) {
    TIM3->SR &= ~TIM_SR_UIF;
  }
  
  if (TIM3->SR & TIM_SR_CC1IF) {
    TIM3->SR &= ~TIM_SR_CC1IF;
  }
}

void TIM3_PwmConfiguration() {
  TIM3->CCMR1 |= TIM_CCMR1_OC1M_1 | TIM_CCMR1_OC1M_2;
  TIM3->CCR1 = (50 - 1);
  TIM3->CCER |= TIM_CCER_CC1E;
}