#include "stm32f10x.h" // Device header
#include "Delay.h"
#include "OLED.h"
#include "Serial.h"
#include <string.h>

extern char Serial_TxPacket[100];
extern char Serial_RxPacket[100];

int main(void)
{
  OLED_Init();
  Serial_Init();
  OLED_ShowString(1, 1, "Serial_RxPacket:");


  while (1)
  {

    if (Serial_GetRxFlag() == 1)
    {
      if (strcmp(Serial_RxPacket, "LED_ON") == 0)
      {
        GPIO_ResetBits(GPIOA, GPIO_Pin_1);//控制灯打开
        strcpy(Serial_TxPacket, "LED_ON_OK");
        Serial_SendPacket();
      }
      else if (strcmp(Serial_RxPacket, "LED_OFF") == 0)
      {
        GPIO_SetBits(GPIOA, GPIO_Pin_1);//控制灯熄灭
        strcpy(Serial_TxPacket, "LED_OFF_OK");
        Serial_SendPacket();
      }
      else
      {
        strcpy(Serial_TxPacket, "ERROR");
        Serial_SendPacket();        
      }

    }

  }
}

