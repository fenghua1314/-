#ifndef _USART_H_
#define _USART_H_

#include "stm32f4xx.h"
#include "stdio.h"
#include "stdbool.h"
#include "string.h"

#define USART_BUF_SIZE 256

/*
?????USART1
TX:PA9
RX:PA10
*/
void USART1_Init(u32 baud);
/*
?????USART2
TX:PA2
RX:PA3
*/
void USART2_Init(u32 baud);
/*
?????USART3
TX:PB10
RX:PB11
*/
void USART3_Init(u32 baud);
/*
???????USARTx???????msg
*/
void USART_Send_msg(USART_TypeDef* USARTx , char * msg);

#endif
