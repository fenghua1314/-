#ifndef __FIRE_H
#define __FIRE_H
#include "stm32f4xx.h"

// 硬件引脚：PC6 火焰传感器输入
#define FIRE_PIN    GPIO_Pin_6
#define FIRE_PORT   GPIOC

// 火焰状态定义
#define FIRE_DETECT  0   // 检测到火焰
#define FIRE_SAFE    1   // 无火焰

void fire_Init(void);
u8 Flame_fire_Read(void);

#endif
