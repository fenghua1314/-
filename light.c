#include "stm32f4xx.h"
#include "light.h"

void Light_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    ADC_InitTypeDef ADC_InitStructure;
    ADC_CommonInitTypeDef ADC_CommonInitStructure;

    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOF, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC3, ENABLE);

    GPIO_InitStructure.GPIO_Pin  = GPIO_Pin_7;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AN;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_Init(GPIOF, &GPIO_InitStructure);

    ADC_CommonInitStructure.ADC_Mode             = ADC_Mode_Independent;
    ADC_CommonInitStructure.ADC_Prescaler        = ADC_Prescaler_Div4;
    ADC_CommonInitStructure.ADC_DMAAccessMode    = ADC_DMAAccessMode_Disabled;
    ADC_CommonInitStructure.ADC_TwoSamplingDelay = ADC_TwoSamplingDelay_5Cycles;
    ADC_CommonInit(&ADC_CommonInitStructure);

    ADC_InitStructure.ADC_Resolution           = ADC_Resolution_12b;
    ADC_InitStructure.ADC_ScanConvMode         = DISABLE;
    ADC_InitStructure.ADC_ContinuousConvMode   = DISABLE;
    ADC_InitStructure.ADC_ExternalTrigConvEdge = ADC_ExternalTrigConvEdge_None;
    ADC_InitStructure.ADC_DataAlign            = ADC_DataAlign_Right;
    ADC_InitStructure.ADC_NbrOfConversion      = 1;
    ADC_Init(ADC3, &ADC_InitStructure);

    ADC_Cmd(ADC3, ENABLE);

    ADC_RegularChannelConfig(ADC3, ADC_Channel_5, 1, ADC_SampleTime_480Cycles);
    ADC_SoftwareStartConv(ADC3);
    while (ADC_GetFlagStatus(ADC3, ADC_FLAG_EOC) == RESET);
    ADC_GetConversionValue(ADC3);
}

uint16_t Light_GetValue(void)
{
    ADC_RegularChannelConfig(ADC3, ADC_Channel_5, 1, ADC_SampleTime_144Cycles);
    ADC_SoftwareStartConv(ADC3);
    while (ADC_GetFlagStatus(ADC3, ADC_FLAG_EOC) == RESET);
    uint16_t val = ADC_GetConversionValue(ADC3);
    return (val > 4095) ? 4095 : val;  /* 原始值：越大越暗 */
}
