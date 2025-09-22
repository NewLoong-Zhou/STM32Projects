#include "stm32f10x.h" // Device header
#include "Delay.h"
#include "OLED.h"
#include "AD.h"

uint16_t AD_Data[4];			//定义AD值变量

int main(void)
{

  	OLED_Init();
	AD_Init(AD_Data);				//AD初始化
	
	/*显示静态字符串*/
	OLED_ShowString(1, 1, "ADValue1:");
	OLED_ShowString(2, 1, "ADValue2:");
	OLED_ShowString(3, 1, "ADValue3:");
	OLED_ShowString(4, 1, "ADValue4:");
	
	while (1)
	{
		OLED_ShowNum(1, 10, AD_Data[0], 4);				//显示AD值

		OLED_ShowNum(2, 10, AD_Data[1], 4);				//显示AD值

		OLED_ShowNum(3, 10, AD_Data[2], 4);				//显示AD值

		OLED_ShowNum(4, 10, AD_Data[3], 4);				//显示AD值
		
		Delay_ms(100);			//延时100ms，手动增加一些转换的间隔时间
	}
}

