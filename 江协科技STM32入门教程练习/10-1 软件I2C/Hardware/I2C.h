#include "stm32f10x.h"

#ifndef __I2C_H
#define __I2C_H

void MyI2C_Init(void);
void MyI2C_W_SCL(uint8_t SCLBit);
void MyI2C_W_SDA(uint8_t SDABit);
uint8_t MyI2C_R_SDA(void);
void MyI2C_Start(void);
void MyI2C_Stop(void);
void MyI2C_SendByte(uint8_t B);
uint8_t MyI2C_ReadByte(void);
void MyI2C_SendAck(uint8_t Ack);
uint8_t MyI2C_ReceiveAck(void);

#endif
