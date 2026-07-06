#include "soil.h"
#include "adc.h"

void Soil_Init(void)
{
    /* PC2 模拟模式已在 adc.c 统一配置 */
}

uint16_t Soil_GetValue(void)
{
    return ADC1_GetChannelValue(SOIL_ADC_CHANNEL);
}

/* 返回土壤湿度百分比 0~100% */
uint8_t Soil_GetPercent(void)
{
    uint16_t adc = Soil_GetValue();

    /* 钳制范围 */
    if (adc >= SOIL_ADC_DRY) return 0;    /* 干燥 */
    if (adc <= SOIL_ADC_WET) return 100;  /* 湿润 */

    /* 线性映射：ADC值越小(越湿)，百分比越大 */
    return (uint8_t)(((SOIL_ADC_DRY - adc) * 100) / (SOIL_ADC_DRY - SOIL_ADC_WET));
}
