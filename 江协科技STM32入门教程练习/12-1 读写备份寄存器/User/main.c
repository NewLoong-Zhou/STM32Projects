#include "stm32f10x.h" // Device header
#include "Delay.h"
#include "Key.h"
#include "OLED.h"


uint16_t DATA = 0x00;
int main(void)
{

  RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR, ENABLE);
  RCC_APB1PeriphClockCmd(RCC_APB1Periph_BKP, ENABLE);
  PWR_BackupAccessCmd(ENABLE);
  Key_init();
  OLED_Init();
  OLED_ShowString(1, 1, "BKP DATA:");

  while (1)
  {

    if (Key_GetNum() == 1)
    {
      DATA = BKP_ReadBackupRegister(BKP_DR1);
      BKP_WriteBackupRegister(BKP_DR1, ++DATA);
      OLED_ShowHexNum(1, 10, DATA, 4);
    }
  }
}

