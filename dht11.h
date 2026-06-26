#ifndef _dht11_h_
#define _dht11_h_
#include <stdint.h>
void DHT11_Init(void);
uint8_t DHT11_Read_Data(uint8_t *temp, uint8_t *humi);
#endif
