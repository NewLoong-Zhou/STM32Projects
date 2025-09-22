#include "stm32f10x.h" // Device header
#include "Timer.h"

#ifndef __COUNTER_H
#define __COUNTER_H
void Counter_Init(void);
uint32_t Counter_GetFreq(void);

#endif
