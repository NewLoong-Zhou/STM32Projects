#include "Key.h"

void Key_init(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;//输入模式下这个参数没什么意义，但也可以设置

    GPIO_Init(GPIOA, &GPIO_InitStructure);
}

uint8_t Key_GetNum(void)
{
    uint8_t Key_Num = 0;
    if(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_2) == 0) 
    {
        Delay_ms(20);
        while(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_2) == 0);
        Delay_ms(20);
        Key_Num = 1;
    }
    return Key_Num;
}
