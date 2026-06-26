#ifndef __MQ_H
#define __MQ_H

#include "stm32f4xx.h"
#include <stdint.h>

void MQ_Init(void);
uint8_t MQ_Detect(void);

#endif
