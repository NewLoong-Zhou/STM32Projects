#include "stm32f10x.h" // Device header
#include "Delay.h"
#include "OLED.h"
#include "CAN.h"
#include "Key.h"

uint8_t Data[8] = {0x11,0x22};
CanRxMsg RxMessage;
uint8_t Key_Num;
int main(void)
{

  OLED_Init();
  Key_init();
  MyCAN_Init();
  OLED_ShowString(1, 1, "ID:");
  OLED_ShowString(2, 1, "TX:");
  OLED_ShowString(3, 1, "RX:");



  while (1)
  {
    Key_Num = Key_GetNum();
    //按键1自增数据
    if (Key_Num == 2)
    {
      Data[0]++;
      Data[1]++;
    }
    //按键2CAN总线发送
    if (Key_Num == 1)
    {
      uint8_t TransmitMailbox = MyCAN_SelfSend(Data);

      while (CAN_TransmitStatus(CAN1, TransmitMailbox) != CAN_TxStatus_Ok);

      if (CAN_MessagePending(CAN1, CAN_FIFO0) > 0)
      {
        MyCAN_SelfReceive(&RxMessage);
      }
      OLED_ShowHexNum(1, 4, RxMessage.StdId,4);
      OLED_ShowHexNum(2, 4, Data[0],2);
      OLED_ShowHexNum(2, 8, Data[1],2);
      OLED_ShowHexNum(3, 4, RxMessage.Data[0],2);
      OLED_ShowHexNum(3, 8, RxMessage.Data[1],2);
    }

  }
}

