#include "stm32f10x.h" // Device header
#include "Delay.h"
#include "OLED.h"
#include "Key.h"


int main(void)
{

  Key_init();
  OLED_Init();
  IWDG_WriteAccessCmd(IWDG_WriteAccess_Enable);
  IWDG_SetPrescaler(IWDG_Prescaler_32);
  IWDG_SetReload(4096-1);
  IWDG_ReloadCounter();//别忘了初始化后也要reload
  IWDG_Enable();
  OLED_ShowString(1, 1, "STATUS: NORMAL");
  if (RCC_GetFlagStatus(RCC_FLAG_IWDGRST) == SET)
  {
    OLED_ShowString(1, 1, "STATUS: TIMEOUT");
    
    RCC_ClearFlag();
  }



  while (1)
  {

    //按下按钮喂狗
    if (Key_GetNum() == 1)
      IWDG_ReloadCounter();
  }
}

