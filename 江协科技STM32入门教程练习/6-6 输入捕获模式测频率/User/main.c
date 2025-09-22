#include "stm32f10x.h" // Device header
#include "Delay.h"
#include "OLED.h"
#include "IC.h"
#include "Key.h"


int main(void)
{
  OLED_Init();
  Key_init();
  IC_Init();
  
  OLED_ShowString(1, 1, "Freq:");

  while (1)
  {
    OLED_ShowNum(1, 6, IC_GetFreq(), 6);
  }
}

