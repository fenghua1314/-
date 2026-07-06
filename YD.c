#include "yd.h"

/**
 * @brief ADC2通道6 PA6 土壤湿度初始化
 */
void ADC2_IN6_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;
    ADC_InitTypeDef  ADC_InitStruct;
    ADC_CommonInitTypeDef ADC_CommonInitStruct;

    // 时钟使能
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC2, ENABLE);

    // GPIO模拟输入
    GPIO_InitStruct.GPIO_Pin = SOIL_ADC_PIN;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AN;
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_Init(SOIL_ADC_PORT, &GPIO_InitStruct);

    // ADC基础配置
    ADC_InitStruct.ADC_Resolution = ADC_Resolution_12b;
    ADC_InitStruct.ADC_ScanConvMode = DISABLE;
    ADC_InitStruct.ADC_ContinuousConvMode = DISABLE;
    ADC_InitStruct.ADC_ExternalTrigConvEdge = ADC_ExternalTrigConvEdge_None;
    ADC_InitStruct.ADC_DataAlign = ADC_DataAlign_Right;
    ADC_InitStruct.ADC_NbrOfConversion = 1;
    ADC_Init(SOIL_ADC, &ADC_InitStruct);

    // ADC公共独立模式配置
    ADC_CommonInitStruct.ADC_Mode = ADC_Mode_Independent;
    ADC_CommonInitStruct.ADC_Prescaler = ADC_Prescaler_Div8;
    ADC_CommonInitStruct.ADC_DMAAccessMode = ADC_DMAAccessMode_Disabled;
    ADC_CommonInitStruct.ADC_TwoSamplingDelay = ADC_TwoSamplingDelay_5Cycles;
    ADC_CommonInit(&ADC_CommonInitStruct);

    // 规则通道配置
    ADC_RegularChannelConfig(SOIL_ADC, SOIL_CH, 1, ADC_SampleTime_15Cycles);

    // 使能ADC2（修正原注释ADC3笔误）
    ADC_Cmd(SOIL_ADC, ENABLE);
}

/**
 * @brief 单次读取ADC原始值
 */
static u16 yd_get_raw(void)
{
    u16 val;
    ADC_SoftwareStartConv(SOIL_ADC);
    while(!ADC_GetFlagStatus(SOIL_ADC, ADC_FLAG_EOC));
    val = ADC_GetConversionValue(SOIL_ADC);
    ADC_ClearFlag(SOIL_ADC, ADC_FLAG_EOC);
    return val;
}

/**
 * @brief 多次采样取均值滤波，输出稳定ADC值
 * @param avg_val 输出均值
 * @retval SENSOR_OK正常 / SENSOR_ERR_RANGE数值异常
 */
Sensor_Status Get_YL_83_Value(u16 *avg_val)
{
    uint32_t sum = 0;
	u8 sample_cnt;
	u8 i;
	u16 tmp;
    sample_cnt = 10;  // 采样10次平均
    for( i=0; i<sample_cnt; i++)
    {
        tmp = yd_get_raw();
        if(tmp > 4095)
            return SENSOR_ERR_RANGE;
        sum += tmp;
    }
    *avg_val = sum / sample_cnt;
    return SENSOR_OK;
}
