#include "stm32f4xx.h"
#include "sit.h"
#include "systick.h"

void led_ON(void)
{
    PFout(9)  = 1; delay_ms(500);
    PFout(9)  = 0; delay_ms(500);
    PFout(10) = 1; delay_ms(500);
    PFout(10) = 0; delay_ms(500);
}

void Beep(void) { PFout(8) = 0; }

void LED1_On(void)     { PFout(9)  = 1; }
void LED1_Off(void)    { PFout(9)  = 0; }
void LED2_On(void)     { PFout(10) = 1; }
void LED2_Off(void)    { PFout(10) = 0; }
void LED1_Toggle(void) { PFout(9)  = !PFout(9); }
void LED2_Toggle(void) { PFout(10) = !PFout(10); }
