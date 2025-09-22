#include "Servo.h"

void Servo_Init(void)
{
    PWM_Init();
}

void Servo_SetAngle(float Angle)//Compare:1000~5000, Angle:0~180
{
    PWM_SetCompare((Angle)*4000/180+1000);
}

float Servo_GetAngle(void)
{
    return (PWM_GetCompare()-1000)*180/4000;
}
