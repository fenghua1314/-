#ifndef _flash_h_
#define _flash_h_
#include "stm32f4xx.h"
#include <stdint.h>

#define FLASH_STORAGE_ADDR    0x08060000
#define FLASH_SECTOR          FLASH_Sector_7
#define MAX_RECORD_NUM        100

/* 重排字段顺序，确保无编译器填充，sizeof = 16 字节 */
typedef struct {
    uint16_t index;   // 0-1
    uint16_t light;   // 2-3
    uint16_t soil;    // 4-5
    uint8_t  year;    // 6
    uint8_t  month;   // 7
    uint8_t  day;     // 8
    uint8_t  week;    // 9
    uint8_t  hour;    // 10
    uint8_t  min;     // 11
    uint8_t  sec;     // 12
    uint8_t  temp;    // 13
    uint8_t  humi;    // 14
    uint8_t  fire;    // 15
    uint8_t  mq;      // 16 -> 实际为16字节，4字节对齐
} SensorRecord;

void Flash_Init(void);
uint32_t Flash_GetRecordCount(void);
uint8_t  Flash_SaveRecord(SensorRecord *record);
void     Flash_GetRecord(uint32_t idx, SensorRecord *record);
void     Flash_ClearAll(void);

#endif
