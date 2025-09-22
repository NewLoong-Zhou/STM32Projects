#include "stm32f10x.h"
#include "PWM.h"
#ifndef __SERVO_H
#define __SERVO_H
void Servo_Init(void);
void Servo_SetAngle(float Angle);
float Servo_GetAngle(void);

#endif
