#ifndef _key_h_
#define _key_h_

#include "stm32f4xx.h"

#define KEY1_PIN    GPIO_Pin_0
#define KEY1_GPIO   GPIOA
#define KEY1_CLK    RCC_AHB1Periph_GPIOA

#define KEY2_PIN    GPIO_Pin_2
#define KEY2_GPIO   GPIOE
#define KEY2_CLK    RCC_AHB1Periph_GPIOE

#define KEY3_PIN    GPIO_Pin_3
#define KEY3_GPIO   GPIOE
#define KEY3_CLK    RCC_AHB1Periph_GPIOE

#define KEY4_PIN    GPIO_Pin_4
#define KEY4_GPIO   GPIOE
#define KEY4_CLK    RCC_AHB1Periph_GPIOE

void KEY_Init(void);
uint8_t KEY1_Pressed(void);
uint8_t KEY2_Pressed(void);
uint8_t KEY3_Pressed(void);
uint8_t KEY4_Pressed(void);

#endif
