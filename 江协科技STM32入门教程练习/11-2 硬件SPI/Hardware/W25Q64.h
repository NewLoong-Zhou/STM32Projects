#include "stm32f10x.h"

#ifndef __W25Q64_H
#define __W25Q64_H

#define SPI_MISO GPIO_Pin_6

#define Write_Enable 0x06
#define Write_Disable 0x04
#define Read_SR1 0x05
#define Page_Program 0x02
#define Sector_Erase 0x20
#define Read_Data 0x03

void W25Q64_W_CS(uint8_t BitValue);
void W25Q64_Init(void);
uint8_t W25Q64_ReadSR1(void);
uint8_t W25Q64_BUSYbit(void);
void W25Q64_WriteNewStatus(uint8_t NewSatus);
void W25Q64_PageProgram(uint8_t Address1, uint8_t Address2, uint8_t Address3, uint8_t B);
void W25Q64_WriteOneByte(uint8_t Address1, uint8_t Address2, uint8_t Address3, uint8_t B);
uint8_t W25Q64_ReadOneByte(uint8_t Address1, uint8_t Address2, uint8_t Address3);
void W25Q64_Start(void);
void W25Q64_End(void);
void W25Q64_EraseSector(uint8_t Address1, uint8_t Address2, uint8_t Address3);

#endif
