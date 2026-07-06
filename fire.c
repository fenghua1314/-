#include "fire.h"

/**
 * @brief 火焰传感器PC6初始化 上拉输入
 */
void fire_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;
    // 使能GPIOC时钟
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE);

    GPIO_InitStruct.GPIO_Pin = FIRE_PIN;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN;    // 输入模式
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_UP;    // 内部上拉
    // 输入模式无需配置 OType、Speed，删除冗余参数

    GPIO_Init(FIRE_PORT, &GPIO_InitStruct);
}

/**
 * @brief 读取火焰传感器电平
 * @retval FIRE_DETECT(0)有火焰 / FIRE_SAFE(1)无火焰
 */
u8 Flame_fire_Read(void)
{
    return GPIO_ReadInputDataBit(FIRE_PORT, FIRE_PIN);
}
