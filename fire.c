#include "fire.h"

#define FIRE_GPIO_PORT     GPIOA
#define FIRE_GPIO_PIN      GPIO_Pin_6
#define FIRE_GPIO_CLK      RCC_AHB1Periph_GPIOA

void Fire_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    RCC_AHB1PeriphClockCmd(FIRE_GPIO_CLK, ENABLE);
    GPIO_InitStructure.GPIO_Pin = FIRE_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
    GPIO_Init(FIRE_GPIO_PORT, &GPIO_InitStructure);
}

uint8_t Fire_Detect(void)
{
    if(GPIO_ReadInputDataBit(FIRE_GPIO_PORT, FIRE_GPIO_PIN) == Bit_RESET)
        return 1;
    else
        return 0;
}
