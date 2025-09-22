#include "stm32f10x.h" // Device header

#ifndef __MYCAN_H
#define __MYCAN_H
void MyCAN_Init(void);
uint8_t MyCAN_Send(uint32_t StdId, uint8_t Length, uint8_t Data[8]);
void MyCAN_Receive(CanRxMsg* RxMessage);
#endif
