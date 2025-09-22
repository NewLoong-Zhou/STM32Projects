#include "stm32f10x.h" // Device header
#include "Delay.h"
#include "OLED.h"
#include "PWM.h"
#include "PWMI.h"

int main(void)
{
  OLED_Init();
  PWM_Init();
  PWMI_Init();
  OLED_ShowString(1, 1, "Freq:000000Hz");
  OLED_ShowString(2, 1, "Duty:00%");
  PWM_SetCompare(30);

  while (1)
  {
    OLED_ShowNum(1, 6, PWMI_GetFreq(), 6);
    OLED_ShowNum(2, 6, PWMI_GetDuty(), 2);
  }
}

