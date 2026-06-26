#include "rtc.h"

#define RTC_INIT_FLAG    0xA5A5

void My_RTC_Init(void)
{
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR, ENABLE);
    PWR_BackupAccessCmd(ENABLE);
    
    if(RTC_ReadBackupRegister(RTC_BKP_DR0) != RTC_INIT_FLAG)
    {
        RCC_BackupResetCmd(ENABLE);
        RCC_BackupResetCmd(DISABLE);
        
        RCC_LSEConfig(RCC_LSE_ON);
        while(RCC_GetFlagStatus(RCC_FLAG_LSERDY) == RESET);
        
        RCC_RTCCLKConfig(RCC_RTCCLKSource_LSE);
        RCC_RTCCLKCmd(ENABLE);
        
        RTC_WaitForSynchro();
        RTC_EnterInitMode();
        
        RTC_InitTypeDef RTC_InitStruct;
        RTC_StructInit(&RTC_InitStruct);
        RTC_InitStruct.RTC_HourFormat = RTC_HourFormat_24;
        RTC_InitStruct.RTC_AsynchPrediv = 0x7F;
        RTC_InitStruct.RTC_SynchPrediv = 0xFF;
        RTC_Init(&RTC_InitStruct);
        
        RTC_TimeTypeDef RTC_TimeStruct;
        RTC_TimeStructInit(&RTC_TimeStruct);
        RTC_TimeStruct.RTC_Hours = 0;
        RTC_TimeStruct.RTC_Minutes = 0;
        RTC_TimeStruct.RTC_Seconds = 0;
        RTC_SetTime(RTC_Format_BIN, &RTC_TimeStruct);
        
        RTC_DateTypeDef RTC_DateStruct;
        RTC_DateStructInit(&RTC_DateStruct);
        RTC_DateStruct.RTC_Year = 25;
        RTC_DateStruct.RTC_Month = RTC_Month_January;
        RTC_DateStruct.RTC_Date = 1;
        RTC_DateStruct.RTC_WeekDay = RTC_Weekday_Monday;
        RTC_SetDate(RTC_Format_BIN, &RTC_DateStruct);
        
        RTC_ExitInitMode();
        RTC_WriteBackupRegister(RTC_BKP_DR0, RTC_INIT_FLAG);
    }
    
    PWR_BackupAccessCmd(DISABLE);
}

void RTC_GetDateTime(RTC_DateTime *dt)
{
    RTC_TimeTypeDef RTC_TimeStruct;
    RTC_DateTypeDef RTC_DateStruct;
    
    RTC_GetTime(RTC_Format_BIN, &RTC_TimeStruct);
    RTC_GetDate(RTC_Format_BIN, &RTC_DateStruct);
    
    dt->year = 2000 + RTC_DateStruct.RTC_Year;
    dt->month = RTC_DateStruct.RTC_Month;
    dt->day = RTC_DateStruct.RTC_Date;
    dt->week = RTC_DateStruct.RTC_WeekDay;
    dt->hour = RTC_TimeStruct.RTC_Hours;
    dt->min = RTC_TimeStruct.RTC_Minutes;
    dt->sec = RTC_TimeStruct.RTC_Seconds;
}
