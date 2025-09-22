#include "stm32f10x.h"

#ifndef __MYRTC_H
#define __MYRTC_H

#define INITILIZED 0xA5A5

extern uint16_t MyRTC_Time[];	//定义全局的时间数组，数组内容分别为年、月、日、时、分、秒

void MyRTC_Init(void);
void MyRTC_SetTime(void);
void MyRTC_ReadTime(void);

#endif
