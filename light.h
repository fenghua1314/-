#ifndef _light_h_
#define _light_h_
#include "stm32f4xx.h"
#include <stdint.h>
void Light_Init(void);
uint16_t Light_GetValue(void);
#endif
