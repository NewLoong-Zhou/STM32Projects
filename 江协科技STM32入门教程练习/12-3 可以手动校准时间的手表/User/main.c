#include "stm32f10x.h" // Device header
#include "Delay.h"
#include "OLED.h"
#include "Key.h"
#include "MyRTC.h"
#include "Encoder.h"


int16_t Encoder_Time_Adjust;
uint8_t EnterAdjustMode;
int main(void)
{

	EnterAdjustMode = 0;
  	OLED_Init();
 	MyRTC_Init();
  	Encoder_Init();
	Key_init();
 	OLED_ShowString(1, 1, "Date:XXXX-XX-XX");
	OLED_ShowString(2, 1, "Time:XX:XX:XX");
	OLED_ShowString(3, 1, "CNT :");

  while (1)
  {
		MyRTC_ReadTime();							//RTC读取时间，最新的时间存储到MyRTC_Time数组中
		
		OLED_ShowNum(1, 6, MyRTC_Time[0], 4);		//显示MyRTC_Time数组中的时间值，年
		OLED_ShowNum(1, 11, MyRTC_Time[1], 2);		//月
		OLED_ShowNum(1, 14, MyRTC_Time[2], 2);		//日
		OLED_ShowNum(2, 6, MyRTC_Time[3], 2);		//时
		OLED_ShowNum(2, 9, MyRTC_Time[4], 2);		//分
		OLED_ShowNum(2, 12, MyRTC_Time[5], 2);		//秒
		
		OLED_ShowNum(3, 6, RTC_GetCounter(), 10);	//显示32位的秒计数器
		if (Key_GetNum() == 1)
		{
			EnterAdjustMode = 1 - EnterAdjustMode;
			if (EnterAdjustMode == 1)
			{
				OLED_ShowString(4,1,"Adjustable");//表示时间可以调节
			}
			else
			{
				OLED_Clear();
				OLED_ShowString(1, 1, "Date:XXXX-XX-XX");
				OLED_ShowString(2, 1, "Time:XX:XX:XX");
				OLED_ShowString(3, 1, "CNT :");
			}
		}

		Encoder_Time_Adjust = Encoder_Get();
		if (Encoder_Time_Adjust != 0 && EnterAdjustMode == 1)//如果当前处于调节模式，则可调节时间
		{
			RTC_SetCounter(RTC_GetCounter() + Encoder_Time_Adjust);
			RTC_WaitForLastTask();
		}
  }
}

