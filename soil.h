#ifndef _soil_h_
#define _soil_h_
#include "stm32f4xx.h"
#include <stdint.h>
void Soil_Init(void);
uint16_t Soil_GetValue(void);
#endif
