#include "stm32f10x.h" // Device header
#include "Key.h"
#include "Delay.h"
#include "OLED.h"
#include "Serial.h"

extern uint8_t Serial_TxPacket[4];
extern uint8_t Serial_RxPacket[4];
extern uint8_t Serial_RxFlag;

int main(void)
{
  Key_init();
  OLED_Init();
  Serial_Init();
  OLED_ShowString(1, 1, "Rx1:");
  OLED_ShowString(2, 1, "Rx2:");
  OLED_ShowString(3, 1, "Rx3:");
  OLED_ShowString(4, 1, "Rx4:");
  Serial_TxPacket[0] = 0x00;
  Serial_TxPacket[1] = 0x01;
  Serial_TxPacket[2] = 0x02;
  Serial_TxPacket[3] = 0x03;


  while (1)
  {
    if (Key_GetNum() == 1)//检测到按钮按下并弹起
    {
      Serial_TxPacket[0]++;
      Serial_TxPacket[1]++;
      Serial_TxPacket[2]++;
      Serial_TxPacket[3]++;
      Serial_SendPacket();
    }

    if (Serial_GetRxFlag() == 1)
    {
      OLED_ShowHexNum(1, 5, Serial_RxPacket[0], 4);
      OLED_ShowHexNum(2, 5, Serial_RxPacket[1], 4);
      OLED_ShowHexNum(3, 5, Serial_RxPacket[2], 4);
      OLED_ShowHexNum(4, 5, Serial_RxPacket[3], 4);
    }

  }
}

