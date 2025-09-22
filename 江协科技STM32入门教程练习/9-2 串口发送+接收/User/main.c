#include "stm32f10x.h" // Device header
#include "Delay.h"
#include "OLED.h"
#include "Serial.h"


uint16_t Data;
int main(void)
{

  OLED_Init();
  Serial_Init();
  OLED_ShowString(1, 1, "Receive:");

  while (1)
  {
    Data = Serial_Receive();
    OLED_ShowNum(1, 9, Data, 5);
    Serial_SendByte(Data);
  }
}

