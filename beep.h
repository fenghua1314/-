#ifndef _beep_h_
#define _beep_h_
#include <stdint.h>
void Beep_Init(void);
void Beep_On(void);
void Beep_Off(void);
void Beep_Toggle(void);
void Beep_Alarm(uint16_t ms);
#endif
