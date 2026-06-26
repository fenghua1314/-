#ifndef _rtc_h_
#define _rtc_h_

#include "stm32f4xx.h"
#include <stdint.h>

typedef struct {
    uint16_t year;
    uint8_t month;
    uint8_t day;
    uint8_t week;
    uint8_t hour;
    uint8_t min;
    uint8_t sec;
} RTC_DateTime;

void My_RTC_Init(void);
void RTC_GetDateTime(RTC_DateTime *dt);

#endif
