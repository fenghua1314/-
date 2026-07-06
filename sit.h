#ifndef _sit_H_
#define _sit_H_

#include <stdint.h>
#include "stm32f4xx.h"

/* 位带宏（保留原有） */
#define PAout(x) (*(volatile uint32_t *)(0x42000000 + (0x40020000 + 0x14 - 0x40000000) * 32 + x * 4))
#define PAin(x)  (*(volatile uint32_t *)(0x42000000 + (0x40020000 + 0x10 - 0x40000000) * 32 + x * 4))
#define PBout(x) (*(volatile uint32_t *)(0x42000000 + (0x40020400 + 0x14 - 0x40000000) * 32 + x * 4))
#define PBin(x)  (*(volatile uint32_t *)(0x42000000 + (0x40020400 + 0x10 - 0x40000000) * 32 + x * 4))
#define PCout(x) (*(volatile uint32_t *)(0x42000000 + (0x40020800 + 0x14 - 0x40000000) * 32 + x * 4))
#define PCin(x)  (*(volatile uint32_t *)(0x42000000 + (0x40020800 + 0x10 - 0x40000000) * 32 + x * 4))
#define PDout(x) (*(volatile uint32_t *)(0x42000000 + (0x40020C00 + 0x14 - 0x40000000) * 32 + x * 4))
#define PDin(x)  (*(volatile uint32_t *)(0x42000000 + (0x40020C00 + 0x10 - 0x40000000) * 32 + x * 4))
#define PEout(x) (*(volatile uint32_t *)(0x42000000 + (0x40021000 + 0x14 - 0x40000000) * 32 + x * 4))
#define PEin(x)  (*(volatile uint32_t *)(0x42000000 + (0x40021000 + 0x10 - 0x40000000) * 32 + x * 4))
#define PFout(x) (*(volatile uint32_t *)(0x42000000 + (0x40021400 + 0x14 - 0x40000000) * 32 + x * 4))
#define PFin(x)  (*(volatile uint32_t *)(0x42000000 + (0x40021400 + 0x10 - 0x40000000) * 32 + x * 4))
#define PGout(x) (*(volatile uint32_t *)(0x42000000 + (0x40021800 + 0x14 - 0x40000000) * 32 + x * 4))
#define PGin(x)  (*(volatile uint32_t *)(0x42000000 + (0x40021800 + 0x10 - 0x40000000) * 32 + x * 4))
#define PHout(x) (*(volatile uint32_t *)(0x42000000 + (0x40021C00 + 0x14 - 0x40000000) * 32 + x * 4))
#define PHin(x)  (*(volatile uint32_t *)(0x42000000 + (0x40021C00 + 0x10 - 0x40000000) * 32 + x * 4))
#define PIout(x) (*(volatile uint32_t *)(0x42000000 + (0x40022000 + 0x14 - 0x40000000) * 32 + x * 4))
#define PIin(x)  (*(volatile uint32_t *)(0x42000000 + (0x40022000 + 0x10 - 0x40000000) * 32 + x * 4))

void led_ON(void);
void Beep(void);
void LED1_On(void);
void LED1_Off(void);
void LED2_On(void);
void LED2_Off(void);
void LED1_Toggle(void);
void LED2_Toggle(void);

#endif
