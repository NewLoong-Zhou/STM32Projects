#include "stm32f10x.h" // Device header
#include "Delay.h"
#include "OLED.h"
#include "Timer.h"


int main(void)
{

  OLED_Init();
  //每55ms喂一次狗
  Timer_Init(30);//喂狗间隔

  //下面是WWDG的初始化操作
  RCC_APB1PeriphClockCmd(RCC_APB1Periph_WWDG, ENABLE);
  WWDG_SetPrescaler(WWDG_Prescaler_8);
  WWDG_SetWindowValue(0x60);
  WWDG_Enable(0x7F);
  OLED_ShowString(1,1,"STATUS: NORMAL ");
  if (RCC_GetFlagStatus(RCC_FLAG_WWDGRST) == SET)
  {
    OLED_ShowString(1,1,"STATUS: WWDGRST");
  }
  while (1)
  {

  }
}

void TIM2_IRQHandler(void)
{
    if (TIM_GetITStatus(TIM2, TIM_IT_Update) == SET)
    {
        WWDG_SetCounter(0x7F);
        TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
    }
}
