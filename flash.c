#include "flash.h"

void Flash_Init(void)
{
}

uint32_t Flash_GetRecordCount(void)
{
    SensorRecord *p = (SensorRecord *)FLASH_STORAGE_ADDR;
    for(uint32_t i = 0; i < MAX_RECORD_NUM; i++)
    {
        if(p[i].index == 0xFFFF)
            return i;
    }
    return MAX_RECORD_NUM;
}

uint8_t Flash_SaveRecord(SensorRecord *record)
{
    uint32_t count = Flash_GetRecordCount();
    if(count >= MAX_RECORD_NUM)
        return 1;
    
    uint32_t addr = FLASH_STORAGE_ADDR + count * sizeof(SensorRecord);
    uint32_t *p = (uint32_t *)record;
    
    FLASH_Unlock();
    for(int i = 0; i < (int)(sizeof(SensorRecord) / 4); i++)
    {
        FLASH_ProgramWord(addr + i * 4, p[i]);
    }
    FLASH_Lock();
    
    return 0;
}

void Flash_GetRecord(uint32_t idx, SensorRecord *record)
{
    uint32_t addr = FLASH_STORAGE_ADDR + idx * sizeof(SensorRecord);
    uint32_t *p = (uint32_t *)record;
    for(int i = 0; i < (int)(sizeof(SensorRecord) / 4); i++)
    {
        p[i] = *(uint32_t *)(addr + i * 4);
    }
}

void Flash_ClearAll(void)
{
    FLASH_Unlock();
    FLASH_EraseSector(FLASH_SECTOR, VoltageRange_3);
    FLASH_Lock();
}
