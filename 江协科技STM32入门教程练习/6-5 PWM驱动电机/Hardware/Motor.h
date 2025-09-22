#include "stm32f10x.h" // Device header
#include "PWM.h"

#ifndef __MOTOR_H
#define __MOTOR_H
void Motor_Init(void);
void Motor_SetSpeed(int16_t Speed);

#endif
