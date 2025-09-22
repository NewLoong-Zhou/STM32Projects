#include "stm32f10x.h" // Device header

#ifndef __MYCAN_H
#define __MYCAN_H
void MyCAN_Init(void);
uint8_t MyCAN_SendStdData(uint32_t StdId, uint8_t Length, uint8_t Data[8]);
uint8_t MyCAN_SendStdREMOTE(uint32_t StdId, uint8_t Length);
uint8_t MyCAN_SendExtData(uint32_t StdId, uint32_t ExtId, uint8_t Length, uint8_t Data[8]);
uint8_t MyCAN_SendExtREMOTE(uint32_t StdId, uint32_t ExtId, uint8_t Length);
void MyCAN_Receive(CanRxMsg* RxMessage);
#endif
