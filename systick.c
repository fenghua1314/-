#include "stm32f4xx.h"
#include "systick.h"

void delay_ms(uint32_t n)
{
    while (n--) {
        SysTick->CTRL = 0;
        SysTick->LOAD = 168000 - 1;
        SysTick->VAL = 0;
        SysTick->CTRL = 5;
        while ((SysTick->CTRL & 0x00010000) == 0);
        SysTick->CTRL = 0;
    }
}

void delay_us(uint32_t n)
{
    SysTick->CTRL = 0;
    SysTick->LOAD = 168 * n - 1;
    SysTick->VAL = 0;
    SysTick->CTRL = 5;
    while ((SysTick->CTRL & 0x00010000) == 0);
    SysTick->CTRL = 0;
}
