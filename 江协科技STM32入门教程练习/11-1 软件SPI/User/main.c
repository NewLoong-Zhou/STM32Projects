#include "stm32f10x.h" // Device header
#include "Delay.h"
#include "OLED.h"
#include "W25Q64.h"
#include "MySPI.h"

uint8_t Address1, Address2, Address3;
uint8_t Data;
int main(void)
{
  Address1 = 0x10;
  Address2 = 0x00;
  Address3 = 0x00;
  Data = 0x68;

  W25Q64_Init();
  OLED_Init();
  OLED_ShowString(1, 1, "Data:");
  W25Q64_WriteOneByte(Address1, Address2, Address3, Data);
  OLED_ShowHexNum(1, 6, W25Q64_ReadOneByte(Address1, Address2, Address3),2);
  
  while (1)
  {
  }
}

