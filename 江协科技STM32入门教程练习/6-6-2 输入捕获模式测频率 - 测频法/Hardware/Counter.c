#include "Counter.h"
#include "Timer.h"

//TIM2作为TIM4脉冲数的计数器
void Counter_Init(void)
{
    Timer_Init();
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);    


    //TIM2通过ITR1接受来自TIM1的信号
    TIM_ITRxExternalClockConfig(TIM2,  TIM_TS_ITR0);
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
    TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
    //一个脉冲记一次数
    TIM_TimeBaseInitStructure.TIM_Period = 65536 - 1;
    TIM_TimeBaseInitStructure.TIM_Prescaler = 1 - 1;
    TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;
    TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStructure);


    TIM_Cmd(TIM2, ENABLE);
}

uint32_t Counter_GetFreq(void)
{
	return TIM_GetCounter(TIM2);		//测频法得到频率
}
