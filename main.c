#include "stdio.h"
#include "string.h"
#include "stm32f4xx.h"
#include "systick.h"
#include "usart.h"
#include "esp8266.h"
#include "dht11.h"
#include "light.h"
#include "mq.h"
#include "fire.h"
#include "rtc.h"
#include "flash.h"
#include "key.h"
#include "beep.h"
#include "yd.h"
#include "sit.h"

/* 传感器数据封装 */
typedef struct {
    uint8_t  temp;
    uint8_t  humi;
    uint16_t light;
    uint8_t  soil_pct;
    uint8_t  mq_sta;
    uint8_t  fire_sta;
    uint8_t  dht11_ok;
} SensorData;

/* 报警状态 */
volatile uint8_t g_alarm_smoke = 0;
volatile uint8_t g_alarm_fire = 0;
volatile uint16_t g_alarm_cnt = 0;

/* 看门狗 */
void IWDG_Init(void)
{
    IWDG_WriteAccessCmd(IWDG_WriteAccess_Enable);
    IWDG_SetPrescaler(IWDG_Prescaler_256);
    IWDG_SetReload(625);
    IWDG_ReloadCounter();
    IWDG_Enable();
}
#define FEED_DOG()  IWDG_ReloadCounter()

/* 读取所有传感器 */
void Sensor_ReadAll(SensorData *sd)
{
    uint16_t yd_raw = 0;
    Sensor_Status yd_st;

    /* DHT11 */
    if (DHT11_Read_Data(&sd->temp, &sd->humi) == 0) {
        sd->dht11_ok = 1;
    } else {
        sd->dht11_ok = 0;
    }

    /* 光照：值越大越暗（原始值，不反向） */
    sd->light = Light_GetValue();

    /* 土壤湿度 */
    yd_st = Get_YL_83_Value(&yd_raw);
    if (yd_st == SENSOR_OK) {
        if (yd_raw >= 4095) {
            sd->soil_pct = 0;
        } else if (yd_raw <= 1000) {
            sd->soil_pct = 100;
        } else {
            sd->soil_pct = (uint8_t)((4095 - yd_raw) * 100 / 3095);
        }
    }

    /* MQ-2 烟雾 PA4 */
    sd->mq_sta = MQ_Detect();

    /* 火焰 PC6：硬件0有火，页面要1有火，取反 */
    sd->fire_sta = (Flame_fire_Read() == FIRE_DETECT) ? 1 : 0;
}

/* 打印传感器数据 */
void Sensor_Print(const SensorData *sd)
{
    if (sd->dht11_ok)
        printf("Temp:%dC Hum:%d%% ", sd->temp, sd->humi);
    else
        printf("Temp:%dC Hum:%d%% ", sd->temp, sd->humi);

    printf("Light:%d Soil:%d%% MQ:%d Fire:%d\r\n",
           sd->light, sd->soil_pct, sd->mq_sta, sd->fire_sta);
}

/* 报警处理 */
void Alarm_Process(const SensorData *sd)
{
    if (sd->mq_sta && !g_alarm_smoke) {
        printf("ALARM: Smoke detected!\r\n");
        g_alarm_smoke = 1;
        g_alarm_cnt = 50;
    }

    if (sd->fire_sta && !g_alarm_fire) {
        printf("ALARM: Fire detected!\r\n");
        g_alarm_fire = 1;
        g_alarm_cnt = 50;
    }

    if (g_alarm_smoke || g_alarm_fire) {
        if (g_alarm_cnt > 0) {
            g_alarm_cnt--;
            Beep_Toggle();
            LED1_Toggle();
        } else {
            printf("Alarm auto stop\r\n");
            g_alarm_smoke = 0;
            g_alarm_fire = 0;
            Beep_Off();
            LED1_Off();
        }
    }
}

/* 按键消警 */
void Alarm_Reset(void)
{
    g_alarm_smoke = 0;
    g_alarm_fire = 0;
    g_alarm_cnt = 0;
    Beep_Off();
    LED1_Off();
    printf("Alarm reset by KEY\r\n");
}

/* HTTP发送 */
void Http_SendData(const SensorData *sd)
{
    char http_buf[768];
    RTC_DateTime dt;
    RTC_GetDateTime(&dt);

    uint16_t L = (sd->light > 4095) ? 4095 : sd->light;

    sprintf(http_buf,
        "GET /demo?temp=%d&humi=%d&light=%d&soil=%d&mq=%d&fire=%d"
        "&year=%d&mon=%d&day=%d&hour=%d&min=%d&sec=%d HTTP/1.1\r\n"
        "Host: %s:%d\r\n"
        "Connection: keep-alive\r\n"
        "\r\n",
        (int)sd->temp, (int)sd->humi, (int)L,
        (int)sd->soil_pct, (int)sd->mq_sta, (int)sd->fire_sta,
        (int)dt.year, (int)dt.month, (int)dt.day,
        (int)dt.hour, (int)dt.min, (int)dt.sec,
        HTTP_DOMAINNAME, PORT);

    printf("Sending data...\r\n");
    esp8266_send_str(http_buf);
}

/* Flash存储 */
void Data_SaveToFlash(const SensorData *sd)
{
    RTC_DateTime dt;
    RTC_GetDateTime(&dt);

    SensorRecord rec;
    memset(&rec, 0, sizeof(rec));

    uint32_t count = Flash_GetRecordCount();
    rec.index = count + 1;
    rec.year  = dt.year - 2000;
    rec.month = dt.month;
    rec.day   = dt.day;
    rec.week  = dt.week;
    rec.hour  = dt.hour;
    rec.min   = dt.min;
    rec.sec   = dt.sec;
    rec.temp  = sd->temp;
    rec.humi  = sd->humi;
    rec.light = (sd->light > 4095) ? 4095 : sd->light;
    rec.soil  = sd->soil_pct;
    rec.fire  = sd->fire_sta;
    rec.mq    = sd->mq_sta;

    if (Flash_SaveRecord(&rec) != 0) {
        printf("Flash full! Press KEY3 to clear.\r\n");
    } else {
        printf("Flash saved #%d\r\n", rec.index);
    }
}

/* 按键处理 */
void Key_Process(const SensorData *sd)
{
    static uint8_t k1_lock = 0, k2_lock = 0, k3_lock = 0;

    if (KEY1_Pressed()) {
        if (!k1_lock) {
            k1_lock = 1;
            printf("KEY1: Manual send\r\n");
            Http_SendData(sd);
        }
    } else k1_lock = 0;

    if (KEY2_Pressed()) {
        if (!k2_lock) {
            k2_lock = 1;
            Alarm_Reset();
        }
    } else k2_lock = 0;

    if (KEY3_Pressed()) {
        if (!k3_lock) {
            k3_lock = 1;
            printf("KEY3: Clearing Flash...\r\n");
            Flash_ClearAll();
            printf("Flash cleared!\r\n");
        }
    } else k3_lock = 0;
}

int main(void)
{
    SensorData sd = {0};
    int32_t rt;
    uint16_t tick_100ms = 0;

    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

    USART1_Init(115200);
    printf("\r\n========== Boot ==========\r\n");

    IWDG_Init();

    DHT11_Init();
    ADC2_IN6_Init();
    Light_Init();
    MQ_Init();
    fire_Init();
    My_RTC_Init();
    Flash_Init();
    KEY_Init();
    Beep_Init();
    LED1_Off();
    LED2_Off();

    printf("Sensors init OK. Flash records: %d\r\n", Flash_GetRecordCount());

    printf("WiFi connecting...\r\n");
    while (1) {
        FEED_DOG();
        rt = esp8266_http_init();
        if (rt == 0) break;
        printf("WiFi fail, retry...\r\n");
        delay_ms(2000);
        g_esp8266_connet = 0;
        g_esp8266_rx_cnt = 0;
    }

    printf("Server connecting...\r\n");
    while (1) {
        FEED_DOG();
        rt = esp8266_connect_server("TCP", HTTP_DOMAINNAME, PORT);
        if (rt == 0) break;
        printf("Server fail, retry...\r\n");
        delay_ms(2000);
    }

    printf("Transparent mode...\r\n");
    while (1) {
        FEED_DOG();
        rt = esp8266_entry_transparent_transmission();
        if (rt == 0) break;
        printf("Trans fail, retry...\r\n");
        delay_ms(2000);
    }

    printf("========== Ready ==========\r\n");

    while (1)
    {
        FEED_DOG();

        Sensor_ReadAll(&sd);
        Alarm_Process(&sd);
        Key_Process(&sd);

        tick_100ms++;
        if (tick_100ms >= 50) {
            tick_100ms = 0;
            Sensor_Print(&sd);
            Http_SendData(&sd);
            Data_SaveToFlash(&sd);
            printf("---------------- 5s cycle ----------------\r\n\r\n");
        }

        delay_ms(100);
    }
}
