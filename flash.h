#ifndef _flash_h_
#define _flash_h_

#include "stm32f4xx.h"
#include <stdint.h>

#define FLASH_STORAGE_ADDR    0x08060000   // Sector 7 (128KB)
#define FLASH_SECTOR          FLASH_Sector_7
#define MAX_RECORD_NUM        100

typedef struct {
    uint16_t index;      // 序号
    uint8_t year;        // 年 (0-99)
    uint8_t month;
    uint8_t day;
    uint8_t week;
    uint8_t hour;
    uint8_t min;
    uint8_t sec;
    uint8_t temp;        // 温度整数
    uint8_t humi;        // 湿度整数
    uint16_t light;
    uint16_t soil;
    uint8_t fire;
    uint8_t mq;
} SensorRecord;  // 16 bytes

void Flash_Init(void);
uint32_t Flash_GetRecordCount(void);
uint8_t Flash_SaveRecord(SensorRecord *record);
void Flash_GetRecord(uint32_t idx, SensorRecord *record);
void Flash_ClearAll(void);

#endif
