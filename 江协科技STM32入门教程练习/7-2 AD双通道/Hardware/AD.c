#include "AD.h"

void AD_Init(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

    /*设置ADC时钟*/
	RCC_ADCCLKConfig(RCC_PCLK2_Div6);						//选择时钟6分频，ADCCLK = 72MHz / 6 = 12MHz


    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
    
    ADC_InitTypeDef ADC_InitStructure;
    ADC_StructInit(&ADC_InitStructure);
    ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;
    ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;
    ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;//软件触发，不需要外部触发
    //independent，每个通道自己转自己的
    ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;
    //要启用4个通道
    ADC_InitStructure.ADC_NbrOfChannel = 4;
    //失能扫描模式
    ADC_InitStructure.ADC_ScanConvMode = DISABLE;    
    ADC_Init(ADC1, &ADC_InitStructure);

    ADC_Cmd(ADC1, ENABLE);

    //下面四行是固定流程，复位校准寄存器，开启校准寄存器
    ADC_ResetCalibration(ADC1);//开始复位校准寄存器
    while(ADC_GetResetCalibrationStatus(ADC1) == SET);//循环直至复位校准寄存器完成
    ADC_StartCalibration(ADC1);//开启校准寄存器
    while(ADC_GetCalibrationStatus(ADC1) == SET);//循环直至校准结束

}

//参数指定转换通道
uint16_t AD_GetValue(uint8_t ADC_Channel)
{
    //软件触发转换
    ADC_SoftwareStartConvCmd(ADC1, ENABLE);
    ADC_RegularChannelConfig(ADC1, ADC_Channel, 1, ADC_SampleTime_55Cycles5);

    //转换未完成，则等待
    while(ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC) == RESET);
    return ADC_GetConversionValue(ADC1);					//读数据寄存器，得到AD转换的结果

}
