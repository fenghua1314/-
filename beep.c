#include "beep.h"
#include "stm32f4xx.h"
#include "sit.h"
#include "systick.h"

void Beep_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOF, ENABLE);
    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_8;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
    GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_UP;
    GPIO_Init(GPIOF, &GPIO_InitStructure);
    PFout(8) = 0;
}

void Beep_On(void)     { PFout(8) = 1; }
void Beep_Off(void)    { PFout(8) = 0; }
void Beep_Toggle(void) { PFout(8) = !PFout(8); }

void Beep_Alarm(uint16_t ms)
{
    Beep_On();
    delay_ms(ms);
    Beep_Off();
}
