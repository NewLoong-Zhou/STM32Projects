#include "stm32f10x.h" // Device header
#include "Delay.h"
#include "OLED.h"
#include "Servo.h"
#include "Key.h"
float Angle = 0;

int main(void)
{
  OLED_Init();
  Servo_Init();
  Key_init();
  
  OLED_ShowString(1, 1, "Tar_Angle:");
  OLED_ShowString(2, 1, "real_Angle:");

  Servo_SetAngle(0);

  while (1)
  {
    if (Key_GetNum() == 1)
    {
      Angle += 30;
      if (Angle > 180)
      Angle = 0;
    }
    Servo_SetAngle(Angle);
    OLED_ShowNum(1, 11, Angle, 3);
    OLED_ShowNum(2, 12, Servo_GetAngle(), 3);
  }
}

