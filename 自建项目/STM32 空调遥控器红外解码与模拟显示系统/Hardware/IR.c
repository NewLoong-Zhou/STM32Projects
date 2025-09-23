#include "IR.h"
volatile uint32_t Num;
volatile uint32_t EXTI_Num = 0;
/**
 * 经实验，遥控器发送的红外信号，会让STM32的红外接收引脚（空闲时高电平）发生228次跳变（包括上升沿和下降沿）
 * 包括最开始的一次下降沿（之后保持低电平大约3200微秒），一次上升沿（之后保持高电平大约1340）和再一次下降沿合成的起始信号
 * 112对上升沿和下降沿（对应一段时间的低电平和一段时间的高电平）合成的逻辑信号，
 * 其中约570微秒的低电平加约1050微秒的高电平表示逻辑1，
 * 约570微秒的低电平加约300微秒的高电平表示逻辑0，每一个逻辑占用内存的1bit存储空间，112bit刚好14个字节，
 * 还有最后一次上升沿回归高电平（空闲状态），表示信号结束（3+2*112+1=228）。
 */
//分配14个字节的内存空间用于存储一次红外信号的112个逻辑，也就是红外信号解码后的数据
volatile uint8_t ir_data[14] = {};
volatile uint8_t ir_state = 0; // 该标志置位表示这次红外信号的数据全部缓存进ir_data数组，在主函数里被读取后清零
volatile uint8_t ir_index = 0;
volatile uint32_t ir_last_time = 0;
volatile uint8_t ir_reception1 = 0;
volatile uint8_t ir_reception2 = 0;



void IR_Init(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);


    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU; //必须上拉
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;//输入模式下这个参数没什么意义，但也可以设置
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    //配置GPIO口外部中断功能
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOB, GPIO_PinSource11);

    EXTI_InitTypeDef EXTI_InitStructure;
    EXTI_InitStructure.EXTI_Line = EXTI_Line11;
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising_Falling;//上升+下降沿检测
    EXTI_Init(&EXTI_InitStructure);

    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

    NVIC_InitTypeDef NVIC_InitStructure;
    NVIC_InitStructure.NVIC_IRQChannel = EXTI15_10_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
    NVIC_Init(&NVIC_InitStructure);

    //配置TIM2更新中断，让TIM2的计数作为时间戳，辅助记录红外信号每次高低电平持续时间
    TIM_InternalClockConfig(TIM2);
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
    TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
    //把TIM2当作时间戳，10us记一次数
    TIM_TimeBaseInitStructure.TIM_Period = 10 - 1;
    TIM_TimeBaseInitStructure.TIM_Prescaler = 72 - 1;
    TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;
    TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStructure);
    TIM_ClearFlag(TIM2, TIM_FLAG_Update);
    TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);

    NVIC_InitStructure.NVIC_IRQChannel = TIM2_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
    NVIC_Init(&NVIC_InitStructure);

    TIM_Cmd(TIM2, ENABLE);

}

void TIM2_IRQHandler(void) //这个中断每10us唤醒一次
{
    if (TIM_GetITStatus(TIM2, TIM_IT_Update) == SET)
    {
        Num++;
        TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
    }
}

void EXTI15_10_IRQHandler(void)
{
    //一次红外信号将会触发228次外部中断
    EXTI_ClearITPendingBit(EXTI_Line11);
    EXTI_Num ++;
    volatile uint32_t ir_end_time = Num * 10;
    volatile uint32_t duration = ir_end_time - ir_last_time;
    ir_last_time = ir_end_time;
    if (EXTI_Num == 2 && duration > 2800) { //起始信号低电平持续3200微秒，高电平持续1340微秒左右
        ir_reception1 = 1;
        ir_index = 0;
        return;
    }
    else if (EXTI_Num == 3 && duration < 1500) { 
        ir_reception2 = 1;
        ir_index = 0;
        uint8_t i;
        for (i = 0; i < 14; i++)
        {
            ir_data[i] = 0;
        }
        return;
    }
    if (ir_reception1 && ir_reception2) {

        if (EXTI_Num % 2 == 1 && ir_index < 112) {  //数据段只关注高电平持续时间，300微秒逻辑0，1050微秒逻辑1
            if (duration < 700)//逻辑0
            {
                ir_data[ir_index/8] >>= 1; 
                ir_index ++;
            }
            else {//逻辑1
                ir_data[ir_index/8] = (ir_data[ir_index/8] >> 1) | (0x80);
                ir_index ++;
            }
        }
        else if (ir_index >= 112){
            ir_reception1 = 0;
            ir_reception2 = 0;
        }
    }
    if (EXTI_Num == 228) {
        EXTI_Num = 0;
        ir_state = 1;
    }
        
}
