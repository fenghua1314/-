#include "key.h"

void KEY_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;
    
    /* KEY1: PA0 */
    RCC_AHB1PeriphClockCmd(KEY1_CLK, ENABLE);
    GPIO_InitStruct.GPIO_Pin = KEY1_PIN;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN;
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_UP;
    GPIO_Init(KEY1_GPIO, &GPIO_InitStruct);
    
    /* KEY2~4: PE2, PE3, PE4 */
    RCC_AHB1PeriphClockCmd(KEY2_CLK | KEY3_CLK | KEY4_CLK, ENABLE);
    GPIO_InitStruct.GPIO_Pin = KEY2_PIN | KEY3_PIN | KEY4_PIN;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN;
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_UP;
    GPIO_Init(KEY2_GPIO, &GPIO_InitStruct);
}

uint8_t KEY1_Pressed(void)
{
    return GPIO_ReadInputDataBit(KEY1_GPIO, KEY1_PIN) == Bit_RESET;
}

uint8_t KEY2_Pressed(void)
{
    return GPIO_ReadInputDataBit(KEY2_GPIO, KEY2_PIN) == Bit_RESET;
}

uint8_t KEY3_Pressed(void)
{
    return GPIO_ReadInputDataBit(KEY3_GPIO, KEY3_PIN) == Bit_RESET;
}

uint8_t KEY4_Pressed(void)
{
    return GPIO_ReadInputDataBit(KEY4_GPIO, KEY4_PIN) == Bit_RESET;
}
