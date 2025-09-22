#include "stm32f10x.h" // Device header
#include "Delay.h"
#include "OLED.h"
#include "Key.h"
#include "MyCAN.h"

uint32_t StdId = 0x444;
uint8_t Length = 2;
uint8_t Data[8] = {0x14, 0x24};
CanRxMsg RxMessage;
uint8_t Key_Num;
int main(void)
{
  OLED_Init();
  Key_init();
  MyCAN_Init();
  OLED_ShowString(1, 1, "TXID:");
  OLED_ShowString(2, 1, "RXID:");
  OLED_ShowString(3, 1, "TXMSG:");
  OLED_ShowString(4, 1, "RXMSG:");
  /**
   * 你猜错了，事实上我修改完代码后，按键1和2都无比灵敏，
   * 说明问题主要出现在按键检测有延迟上。我并不介意按下按键2收到的是旧报文，
   * 因为这只是我的一个小作业，不是实际工程，我介意的是按下按键2，芯片没有任何反应，
   * 也就是说明明FIFO邮箱里有报文，按了按键2却不释放。我猜测其原因是，最初的代码里，
   * 对按键按下的检测是存在问题的。我这么修改后，每个主循环只调用一次Key_GetNum()，
   * 并把结果缓存到Key_Num用于下面两次if判断，大大减少了错过按键按下的可能，
   * 而原来的代码则是每次if判断都要调用一次Key_GetNum()，并且结果不缓存，
   * 每次判断用的都是实时性的按键状态，如果代码执行到if(Key_GetNum() == 2)，
   * 但我恰好按了按键1，那么这次按键1就等于白按了，芯片自然不会执行发送功能，
   * 只有多按几次，直到按下按键1时，代码刚好执行到if(Key_GetNum() == 1)，
   * 我才能实现预想的发送功能
   */

  while (1)
  {
    Key_Num = Key_GetNum();
    if (Key_Num == 1)
    {
      uint8_t TransmitMailbox = MyCAN_Send(StdId, Length, Data);
      while (CAN_TransmitStatus(CAN1, TransmitMailbox) != CAN_TxStatus_Ok);

      OLED_ShowHexNum(1, 6, StdId, 3);
      uint8_t i;
      for (i = 0; i < Length; i++)
      {
        OLED_ShowHexNum(3, 7+3*i, Data[i], 2);
        Data[i] += 16;
      }
    }
    if (Key_Num == 2)
    {
      if (CAN_MessagePending(CAN1, CAN_FIFO0) > 0)
      {
        MyCAN_Receive(&RxMessage);
        OLED_ShowHexNum(2, 6, RxMessage.StdId, 3);
        uint8_t i;
        for (i = 0; i < RxMessage.DLC; i++)
        {
          OLED_ShowHexNum(4, 7+3*i, RxMessage.Data[i], 2);
        }
      }
    }
  }
}

