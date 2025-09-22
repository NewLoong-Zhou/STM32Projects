#include "Key.h"

void Key_init(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;//输入模式下这个参数没什么意义，但也可以设置

    GPIO_Init(GPIOB, &GPIO_InitStructure);
}

uint8_t Key_GetNum(void)
{
    uint8_t Key_Num = 0;
    if(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_0) == 0) 
    {
        Delay_ms(20);//拖掉按下时的机械抖动时间
        while(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_0) == 0);//等到PB0弹起才结束
        Delay_ms(20);//拖掉弹起时的机械抖动时间
        Key_Num = 1;
    }

    return Key_Num;//有按下事件返回1，否则返回0
}
