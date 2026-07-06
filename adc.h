#ifndef _adc_h_
#define _adc_h_
#include "stm32f4xx.h"
#include <stdint.h>

/* ADC1 只保留土壤通道 */
#define SOIL_ADC_CHANNEL    ADC_Channel_12  // PC2

void ADC1_Init(void);
uint16_t ADC1_GetChannelValue(uint8_t channel);

#endif
