#include "stm32f10x.h" // Device header
#include "Delay.h"
#include "OLED.h"
#include "Timer.h"
#include "Counter.h"
#include "Key.h"

uint8_t Num;

int main(void)
{
  OLED_Init();
  Key_init();
  Counter_Init();
  
  OLED_ShowString(1, 1, "Freq:");

  while (1)
  {

    OLED_ShowNum(1, 6, Num, 6);
  }
}

