#include "mq.h"

#define MQ_GPIO_PORT     GPIOA
#define MQ_GPIO_PIN      GPIO_Pin_4
#define MQ_GPIO_CLK      RCC_AHB1Periph_GPIOA

void MQ_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    RCC_AHB1PeriphClockCmd(MQ_GPIO_CLK, ENABLE);
    GPIO_InitStructure.GPIO_Pin = MQ_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
    GPIO_Init(MQ_GPIO_PORT, &GPIO_InitStructure);
}

uint8_t MQ_Detect(void)
{
    if(GPIO_ReadInputDataBit(MQ_GPIO_PORT, MQ_GPIO_PIN) == Bit_RESET)
        return 1;
    else
        return 0;
}
