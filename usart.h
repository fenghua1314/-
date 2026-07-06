#ifndef _USART_H_
#define _USART_H_

#include "stm32f4xx.h"
#include "stdio.h"
#include "stdbool.h"
#include "string.h"

#define USART_BUF_SIZE 256

void USART1_Init(u32 baud);
void USART2_Init(u32 baud);
void USART3_Init(u32 baud);
void USART_Send_msg(USART_TypeDef* USARTx, char *msg);
void usart3_send_str(char *str);
void usart3_send_bytes(uint8_t *buf, uint16_t len);

#endif
