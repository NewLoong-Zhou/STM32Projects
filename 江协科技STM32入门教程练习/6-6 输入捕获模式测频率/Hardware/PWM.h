#include "stm32f10x.h"

#ifndef __PWM_H
#define __PWM_H
void PWM_Init(void);
void PWM_SetCompare(uint16_t Compare);
uint16_t PWM_GetCompare(void);
#endif
