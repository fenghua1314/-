/**
  ******************************************************************************
  * @file    main.c
  * @brief   STM32F4 Data Logger System - Main Application
  *          温湿度、光敏、土壤、烟雾、火焰数据记录仪
  ******************************************************************************
  */

#include "stm32f4xx.h"
#include "usart.h"
#include "systick.h"
#include "dht11.h"
#include "light.h"
#include "soil.h"
#include "fire.h"
#include "mq.h"
#include "key.h"
#include "rtc.h"
#include "flash.h"
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

/*============================ 外部变量声明 ==================================*/
extern volatile uint8_t usart1_buf[USART_BUF_SIZE];
extern volatile bool usart1_recv;
extern volatile uint8_t usart1_msg_count;

extern volatile uint8_t usart2_buf[USART_BUF_SIZE];
extern volatile bool usart2_recv;
extern volatile uint8_t usart2_msg_count;

extern volatile uint8_t usart3_buf[USART_BUF_SIZE];
extern volatile bool usart3_recv;
extern volatile uint8_t usart3_msg_count;

/*============================ 全局变量定义 ==================================*/
static uint8_t g_recording = 0;     /* 记录模式标志: 0=停止, 1=记录中 */
static uint32_t g_secCnt = 0;       /* 秒计数器，用于定时采集 */

/*============================ 静态函数声明 ==================================*/
static void StartRecording(void);
static void StopRecording(void);
static void ShowRecords(void);
static void ClearRecords(void);
static void RecordOneData(void);
static void ProcessUartCmd(void);
static void ScanKeys(void);
static void SystemInit_All(void);
static void PrintWelcome(void);

/*============================ 功能函数实现 ==================================*/

/**
  * @brief  启动数据记录模式
  * @note   按下KEY1或串口收到"start"时调用
  */
static void StartRecording(void)
{
    if (!g_recording)
    {
        g_recording = 1;
        g_secCnt = 0;
        printf("Recording STARTED.\r\n");
    }
}

/**
  * @brief  停止数据记录模式
  * @note   按下KEY2或串口收到"stop"时调用
  */
static void StopRecording(void)
{
    if (g_recording)
    {
        g_recording = 0;
        printf("Recording STOPPED. Total: %d\r\n", (int)Flash_GetRecordCount());
    }
}

/**
  * @brief  显示所有已保存的数据记录
  * @note   按下KEY3或串口收到"show"时调用
  *         显示格式: [001]2025/02/13 Week 4 19:56:12 Temp=13.0 Huml=83.0 Light=xxxx Soil=xxxx Fire=0 MQ=0
  */
static void ShowRecords(void)
{
    uint32_t count = Flash_GetRecordCount();

    if (count == 0)
    {
        printf("No records found.\r\n");
        return;
    }

    SensorRecord rec;
    for (uint32_t i = 0; i < count; i++)
    {
        Flash_GetRecord(i, &rec);
        printf("[%03d]20%02d/%02d/%02d Week %d %02d:%02d:%02d "
               "Temp=%d.0 Huml=%d.0 Light=%d Soil=%d Fire=%d MQ=%d\r\n",
               rec.index,
               rec.year, rec.month, rec.day, rec.week,
               rec.hour, rec.min, rec.sec,
               rec.temp, rec.humi,
               rec.light, rec.soil, rec.fire, rec.mq);
    }
}

/**
  * @brief  清空所有数据记录
  * @note   按下KEY4或串口收到"clear"时调用
  */
static void ClearRecords(void)
{
    Flash_ClearAll();
    printf("All records CLEARED.\r\n");
}

/**
  * @brief  采集并保存一条传感器数据
  * @note   每秒调用一次，将数据写入FLASH
  */
static void RecordOneData(void)
{
    uint32_t count = Flash_GetRecordCount();

    /* 检查存储是否已满 */
    if (count >= MAX_RECORD_NUM)
    {
        printf("存储已满\r\n");
        g_recording = 0;
        return;
    }

    SensorRecord rec;
    RTC_DateTime dt;
    uint8_t temp = 0, humi = 0;

    /* 读取各传感器数据 */
    DHT11_Read_Data(&temp, &humi);
    RTC_GetDateTime(&dt);

    /* 填充记录结构体 */
    rec.index  = count + 1;
    rec.year   = dt.year - 2000;
    rec.month  = dt.month;
    rec.day    = dt.day;
    rec.week   = dt.week;
    rec.hour   = dt.hour;
    rec.min    = dt.min;
    rec.sec    = dt.sec;
    rec.temp   = temp;
    rec.humi   = humi;
    rec.light  = Light_GetValue();
    rec.soil   = Soil_GetValue();
    rec.fire   = Fire_Detect();
    rec.mq     = MQ_Detect();

    /* 保存到FLASH并打印 */
    if (Flash_SaveRecord(&rec) == 0)
    {
        printf("Record [%03d] saved.\r\n", rec.index);
    }
    else
    {
        printf("存储已满\r\n");
        g_recording = 0;
    }
}

/**
  * @brief  处理串口命令
  * @note   轮询USART1/2/3，解析收到的命令字符串
  */
static void ProcessUartCmd(void)
{
    char cmd[32] = {0};
    uint8_t len = 0;
    uint8_t port = 0;

    /* 检查USART1 */
    if (usart1_recv)
    {
        len = usart1_msg_count;
        if (len > 31) len = 31;
        memcpy(cmd, (char *)usart1_buf, len);
        cmd[len] = '\0';
        usart1_recv = false;
        usart1_msg_count = 0;
        memset((char *)usart1_buf, 0, USART_BUF_SIZE);
        port = 1;
    }
    /* 检查USART2 */
    else if (usart2_recv)
    {
        len = usart2_msg_count;
        if (len > 31) len = 31;
        memcpy(cmd, (char *)usart2_buf, len);
        cmd[len] = '\0';
        usart2_recv = false;
        usart2_msg_count = 0;
        memset((char *)usart2_buf, 0, USART_BUF_SIZE);
        port = 2;
    }
    /* 检查USART3 */
    else if (usart3_recv)
    {
        len = usart3_msg_count;
        if (len > 31) len = 31;
        memcpy(cmd, (char *)usart3_buf, len);
        cmd[len] = '\0';
        usart3_recv = false;
        usart3_msg_count = 0;
        memset((char *)usart3_buf, 0, USART_BUF_SIZE);
        port = 3;
    }

    if (port == 0)
    {
        return;
    }

    /* 命令解析 */
    if (strcmp(cmd, "start") == 0)
    {
        StartRecording();
    }
    else if (strcmp(cmd, "stop") == 0)
    {
        StopRecording();
    }
    else if (strcmp(cmd, "show") == 0)
    {
        ShowRecords();
    }
    else if (strcmp(cmd, "clear") == 0)
    {
        ClearRecords();
    }
    else
    {
        printf("Unknown cmd: %s\r\n", cmd);
    }
}

/**
  * @brief  扫描按键状态并处理
  * @note   支持KEY1(PA0), KEY2(PE2), KEY3(PE3), KEY4(PE4)
  *         采用边沿检测+软件消抖
  */
static void ScanKeys(void)
{
    static uint8_t k1_last = 1, k2_last = 1, k3_last = 1, k4_last = 1;

    uint8_t k1 = KEY1_Pressed();
    uint8_t k2 = KEY2_Pressed();
    uint8_t k3 = KEY3_Pressed();
    uint8_t k4 = KEY4_Pressed();

    /* KEY1: 启动记录 */
    if (k1_last == 1 && k1 == 0)
    {
        delay_ms(20);
        if (KEY1_Pressed() == 0)
        {
            StartRecording();
        }
    }

    /* KEY2: 停止记录 */
    if (k2_last == 1 && k2 == 0)
    {
        delay_ms(20);
        if (KEY2_Pressed() == 0)
        {
            StopRecording();
        }
    }

    /* KEY3: 显示记录 */
    if (k3_last == 1 && k3 == 0)
    {
        delay_ms(20);
        if (KEY3_Pressed() == 0)
        {
            ShowRecords();
        }
    }

    /* KEY4: 清空记录 */
    if (k4_last == 1 && k4 == 0)
    {
        delay_ms(20);
        if (KEY4_Pressed() == 0)
        {
            ClearRecords();
        }
    }

    /* 更新上一次状态 */
    k1_last = k1;
    k2_last = k2;
    k3_last = k3;
    k4_last = k4;
}

/**
  * @brief  初始化所有外设
  */
static void SystemInit_All(void)
{
    DHT11_Init();
    Light_Init();
    Soil_Init();
    Fire_Init();
    MQ_Init();
    KEY_Init();
    My_RTC_Init();
    Flash_Init();

    USART1_Init(115200);
    USART2_Init(115200);
    USART3_Init(115200);
}

/**
  * @brief  打印系统欢迎信息
  */
static void PrintWelcome(void)
{
    printf("\r\n");
    printf("========================================\r\n");
    printf("     STM32 Data Logger System\r\n");
    printf("========================================\r\n");
    printf("Sensors: Temp/Humi, Light, Soil, Fire, MQ\r\n");
    printf("Commands: start, stop, show, clear\r\n");
    printf("Keys: KEY1(PA0)-Start, KEY2(PE2)-Stop\r\n");
    printf("      KEY3(PE3)-Show, KEY4(PE4)-Clear\r\n");
    printf("Max records: %d\r\n", MAX_RECORD_NUM);
    printf("Sample rate: 1 second\r\n");
    printf("========================================\r\n");
    printf("\r\n");
}

/*============================ 主函数 ==================================*/

/**
  * @brief  主函数
  * @note   系统主循环：扫描按键 -> 处理串口 -> 定时采集数据
  */
int main(void)
{
    /* 初始化所有外设 */
    SystemInit_All();

    /* 打印欢迎信息 */
    PrintWelcome();

    /* 主循环 */
    while (1)
    {
        ScanKeys();
        ProcessUartCmd();

        /* 记录模式：每秒采集一次 */
        if (g_recording)
        {
            g_secCnt++;
            if (g_secCnt >= 10)   /* 100ms * 10 = 1s */
            {
                g_secCnt = 0;
                RecordOneData();
            }
        }

        delay_ms(100);
    }
}
