#include "stm32f10x.h"

#ifndef __SERIAL_H
#define __SERIAL_H

void Serial_Init(void);
void Serial_SendByte(uint16_t Data);
uint16_t Serial_Receive(void);


#endif
