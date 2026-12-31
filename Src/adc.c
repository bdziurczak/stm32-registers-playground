#include "adc.h"
#include "stm32l476xx.h"

void ADC_Configure() {
    // PA0 is connected to ADC channel 5 on ADC1 and ADC2
    RCC->CCIPR |= RCC_CCIPR_ADCSEL;
    RCC->AHB2ENR |= RCC_AHB2ENR_ADCEN;

    ADC1->CR &= ~ADC_CR_DEEPPWD;
    ADC1->CR |= ADC_CR_ADVREGEN;

    ADC1->CR |= ADC_CR_ADCAL;
    while (ADC1->CR & ADC_CR_ADCAL);

    ADC1->SMPR1 |= ADC_SMPR1_SMP5_1 | ADC_SMPR1_SMP5_2; // 247.5 cycles

    ADC1->CR |= ADC_CR_ADEN;
}

void ADC_Input0GpioConfigure() {
   RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;
   GPIOA->ASCR |= GPIO_ASCR_ASC0;
}

void ADC_ChannelSelection() {
    ADC1->SQR1 |= (5U << ADC_SQR1_SQ1_Pos);
}

void ADC_Conversion() {
    ADC1->CR |= ADC_CR_ADSTART;
    while (!(ADC1->ISR & ADC_ISR_EOC));
}

uint32_t ADC_ReadData() {
    return ADC1->DR;
}