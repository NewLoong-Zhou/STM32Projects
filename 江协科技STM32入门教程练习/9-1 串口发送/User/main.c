#include "stm32f10x.h" // Device header
#include "Delay.h"
#include "OLED.h"
#include "Serial.h"


uint8_t Key_Num;
int main(void)
{

  OLED_Init();
  Serial_Init();
  OLED_ShowString(1, 3, "Hello World!");
  Serial_Send((uint16_t)0x41);

  while (1)
  {
  }
}

