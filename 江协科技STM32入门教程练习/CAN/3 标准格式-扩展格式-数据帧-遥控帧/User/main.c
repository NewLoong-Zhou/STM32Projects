#include "stm32f10x.h" // Device header
#include "Delay.h"
#include "OLED.h"
#include "MyCAN.h"
#include "Key.h"

uint8_t Key_Num;
uint32_t StdId = 0x555;
uint32_t ExtId = 0x555;
uint8_t Length = 2;
uint8_t Data[8] = {0x15, 0x25};
CanRxMsg RxMessage;
int main(void)
{
  OLED_Init();
  //按键1发送数据帧，按键2发送遥控帧
  Key_init();
  MyCAN_Init();
  OLED_ShowString(1, 1, "TXID:");
  OLED_ShowString(2, 1, "RXID:");
  OLED_ShowString(3, 1, "TXMSG:");
  OLED_ShowString(4, 1, "RXMSG:");

  while (1)
  {
    Key_Num = Key_GetNum();
    if (CAN_MessagePending(CAN1, CAN_FIFO0) > 0)
    {
      MyCAN_Receive(&RxMessage);
      //如果是遥控帧
      if (RxMessage.RTR == CAN_RTR_Remote)
      {
        //如果是标准帧
        if (RxMessage.IDE == CAN_Id_Standard)
        {
          //按遥控帧要求发送一个符合ID和数据长度要求的遥控帧
          uint8_t TransmitMailbox = MyCAN_SendStdData(RxMessage.StdId, RxMessage.DLC, Data);
          while (CAN_TransmitStatus(CAN1, TransmitMailbox) != CAN_TxStatus_Ok);
          OLED_ShowHexNum(1, 6, StdId, 3);
          uint8_t i;
          for (i = 0; i < RxMessage.DLC; i++)
          {
            OLED_ShowHexNum(3, 7+3*i, Data[i], 2);
            Data[i] += 16;
          }
        }
        else //如果是扩展帧
        {
          uint8_t TransmitMailbox = MyCAN_SendExtData(RxMessage.StdId, RxMessage.ExtId, RxMessage.DLC, Data);
          while (CAN_TransmitStatus(CAN1, TransmitMailbox) != CAN_TxStatus_Ok);
          OLED_ShowHexNum(1, 6, StdId, 3);
          OLED_ShowHexNum(1, 9, ExtId, 3);

          uint8_t i;
          for (i = 0; i < RxMessage.DLC; i++)
          {
            OLED_ShowHexNum(3, 7+3*i, Data[i], 2);
            Data[i] += 16;
          }
        }
      }
      else //如果是数据帧
      {
        //如果是标准帧
        if (RxMessage.IDE == CAN_Id_Standard)
        {
          OLED_ShowHexNum(2, 6, RxMessage.StdId, 3);
          uint8_t i;
          for (i = 0; i < RxMessage.DLC; i++)
          {
            OLED_ShowHexNum(4, 7+3*i, RxMessage.Data[i], 2);
          }
        }
        else //如果是扩展帧
        {
          OLED_ShowHexNum(2, 6, StdId, 3);
          OLED_ShowHexNum(2, 9, ExtId, 3);

          uint8_t i;
          for (i = 0; i < RxMessage.DLC; i++)
          {
            OLED_ShowHexNum(4, 7+3*i, RxMessage.Data[i], 2);
          }
        }
      }

    }

    if (Key_Num == 1) //按下按键1，发送扩展数据帧
    {
      uint8_t TransmitMailbox = MyCAN_SendExtData(StdId, ExtId, Length, Data);
      while (CAN_TransmitStatus(CAN1, TransmitMailbox) != CAN_TxStatus_Ok);
      OLED_ShowHexNum(1, 6, StdId, 3);
      OLED_ShowHexNum(1, 9, ExtId, 3);

      uint8_t i;
      for (i = 0; i < Length; i++)
      {
        OLED_ShowHexNum(3, 7+3*i, Data[i], 2);
        Data[i] += 16;
      }
    }

    if (Key_Num == 2) //按下按键2，发送扩展遥控帧
    {
      uint8_t TransmitMailbox = MyCAN_SendExtREMOTE(StdId, ExtId, Length);
      while (CAN_TransmitStatus(CAN1, TransmitMailbox) != CAN_TxStatus_Ok);
    }
  }
}

