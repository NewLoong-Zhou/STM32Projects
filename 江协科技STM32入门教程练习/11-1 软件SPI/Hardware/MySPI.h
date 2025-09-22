#include "stm32f10x.h"
#include "Delay.h"

#ifndef __MySPI_H
#define __MySPI_H

#define MySPI_SS GPIO_Pin_4
#define MySPI_SCK GPIO_Pin_5
#define MySPI_MISO GPIO_Pin_6
#define MySPI_MOSI GPIO_Pin_7
void MySPI_Init(void);
void MySPI_SS_W(uint8_t SS_bit);
uint8_t MySPI_SS_R(void);
void MySPI_SCK_W(uint8_t SCK_bit);
void MySPI_MOSI_W(uint8_t MOSI_bit);
uint8_t MySPI_MISO_R(void);
void MySPI_SendOnly(uint8_t DO);
uint8_t MySPI_ReceiveOnly(void);

#endif
