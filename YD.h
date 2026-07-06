#ifndef __YD_H
#define __YD_H
#include "stm32f4xx.h"

// 硬件引脚
#define SOIL_ADC_PIN    GPIO_Pin_6
#define SOIL_ADC_PORT   GPIOA
#define SOIL_ADC        ADC2
#define SOIL_CH         ADC_Channel_6

// 传感器错误码
typedef enum
{
    SENSOR_OK = 0,
    SENSOR_ERR_RANGE = 1    // ADC数值超出0~4095
}Sensor_Status;

void ADC2_IN6_Init(void);
static u16 yd_get_raw(void);
Sensor_Status Get_YL_83_Value(u16 *avg_val);

#endif
