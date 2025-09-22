#include "Timer.h"
#include "Encoder.h"

void Timer_Init(void)
{
    //使能APB1外设时钟
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);

    //内部时钟，频率1HZ
    TIM_TimeBaseInitTypeDef TimeBasestructure;
    TimeBasestructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TimeBasestructure.TIM_CounterMode = TIM_CounterMode_Up;
    TimeBasestructure.TIM_Period = 10000;
    TimeBasestructure.TIM_Prescaler = 7200;
    TimeBasestructure.TIM_RepetitionCounter = 0;
    TIM_TimeBaseInit(TIM2, &TimeBasestructure);

    TIM_InternalClockConfig(TIM2);
    
    TIM_ClearFlag(TIM2, TIM_FLAG_Update);
    TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    NVIC_InitTypeDef NVICStructure;
    NVICStructure.NVIC_IRQChannel = TIM2_IRQn;
    NVICStructure.NVIC_IRQChannelCmd = ENABLE;
    NVICStructure.NVIC_IRQChannelPreemptionPriority = 1;
    NVICStructure.NVIC_IRQChannelSubPriority = 1;
    NVIC_Init(&NVICStructure);
    TIM_Cmd(TIM2, ENABLE);
}


