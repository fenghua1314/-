#ifndef __MQ_H
#define __MQ_H
#include "stm32f4xx.h"
#include <stdint.h>

#define MQ_GPIO_PORT     GPIOA
#define MQ_GPIO_PIN      GPIO_Pin_4
#define MQ_GPIO_CLK      RCC_AHB1Periph_GPIOA

void MQ_Init(void);
uint8_t MQ_Detect(void);
#endif
