#include "dht11.h"
#include "stm32f4xx.h"
#include "systick.h"

#define DHT11_GPIO_PORT    GPIOG
#define DHT11_GPIO_PIN     GPIO_Pin_9
#define DHT11_GPIO_CLK     RCC_AHB1Periph_GPIOG

static void DHT11_IO_OUT(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Pin = DHT11_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_Init(DHT11_GPIO_PORT, &GPIO_InitStructure);
}

static void DHT11_IO_IN(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Pin = DHT11_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
    GPIO_Init(DHT11_GPIO_PORT, &GPIO_InitStructure);
}

static uint8_t DHT11_Read_Bit(void)
{
    uint8_t retry = 0;
    while(GPIO_ReadInputDataBit(DHT11_GPIO_PORT, DHT11_GPIO_PIN) == Bit_RESET && retry < 100)
    {
        retry++;
        delay_us(1);
    }
    delay_us(40);
    if(GPIO_ReadInputDataBit(DHT11_GPIO_PORT, DHT11_GPIO_PIN) == Bit_SET)
    {
        retry = 0;
        while(GPIO_ReadInputDataBit(DHT11_GPIO_PORT, DHT11_GPIO_PIN) == Bit_SET && retry < 100)
        {
            retry++;
            delay_us(1);
        }
        return 1;
    }
    return 0;
}

static uint8_t DHT11_Read_Byte(void)
{
    uint8_t i, dat = 0;
    for(i = 0; i < 8; i++)
    {
        dat <<= 1;
        dat |= DHT11_Read_Bit();
    }
    return dat;
}

void DHT11_Init(void)
{
    RCC_AHB1PeriphClockCmd(DHT11_GPIO_CLK, ENABLE);
    DHT11_IO_OUT();
    GPIO_SetBits(DHT11_GPIO_PORT, DHT11_GPIO_PIN);
    delay_ms(1000);
}

uint8_t DHT11_Read_Data(uint8_t *temp, uint8_t *humi)
{
    uint8_t buf[5];
    uint8_t i;
    uint8_t retry = 0;

    DHT11_IO_OUT();
    GPIO_ResetBits(DHT11_GPIO_PORT, DHT11_GPIO_PIN);
    delay_ms(20);          // 【修正】原来是 delay_us(20)，必须至少 18ms！
    GPIO_SetBits(DHT11_GPIO_PORT, DHT11_GPIO_PIN);
    delay_us(30);          // 拉高 20-40us
    DHT11_IO_IN();

    while(GPIO_ReadInputDataBit(DHT11_GPIO_PORT, DHT11_GPIO_PIN) == Bit_SET && retry < 100)
    {
        retry++;
        delay_us(1);
    }
    if(retry >= 100) return 1;

    retry = 0;
    while(GPIO_ReadInputDataBit(DHT11_GPIO_PORT, DHT11_GPIO_PIN) == Bit_RESET && retry < 100)
    {
        retry++;
        delay_us(1);
    }
    if(retry >= 100) return 2;

    retry = 0;
    while(GPIO_ReadInputDataBit(DHT11_GPIO_PORT, DHT11_GPIO_PIN) == Bit_SET && retry < 100)
    {
        retry++;
        delay_us(1);
    }
    if(retry >= 100) return 3;

    for(i = 0; i < 5; i++)
        buf[i] = DHT11_Read_Byte();

    DHT11_IO_OUT();
    GPIO_SetBits(DHT11_GPIO_PORT, DHT11_GPIO_PIN);

    if((buf[0] + buf[1] + buf[2] + buf[3]) != buf[4])
        return 4;

    *humi = buf[0];
    *temp = buf[2];

    return 0;
}
