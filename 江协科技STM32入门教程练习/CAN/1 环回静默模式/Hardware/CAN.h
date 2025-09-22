#include "stm32f10x.h"
#ifndef __CAN_H
#define __CAN_H
void MyCAN_Init(void);
uint8_t MyCAN_SelfSend(uint8_t Data[8]);
void MyCAN_SelfReceive(CanRxMsg* RxMessage);
#endif
