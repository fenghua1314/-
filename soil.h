#ifndef _soil_h_
#define _soil_h_
#include <stdint.h>

/* 土壤湿度校准值：空气中(干燥)和水中(湿润)的ADC值 */
#define SOIL_ADC_DRY    3800   /* 空气中未插入土内的ADC值 */
#define SOIL_ADC_WET    1000   /* 插入湿润土壤中的ADC值 */

void Soil_Init(void);
uint16_t Soil_GetValue(void);
uint8_t  Soil_GetPercent(void);
#endif
