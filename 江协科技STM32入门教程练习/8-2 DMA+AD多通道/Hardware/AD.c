#include "AD.h"
#include "MyDMA.h"

void AD_Init(uint16_t AD_Data[4])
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
    //开启连续模式和DMA的连续模式配合
    ADC_InitStructure.ADC_ContinuousConvMode = ENABLE;
    ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;
    ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;//软件触发，不需要外部触发
    //independent，每个通道自己转自己的
    ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;
    //要启用4个通道
    ADC_InitStructure.ADC_NbrOfChannel = 4;
    //开启扫描模式
    ADC_InitStructure.ADC_ScanConvMode = ENABLE;    
    ADC_Init(ADC1, &ADC_InitStructure);

    ADC_RegularChannelConfig(ADC1, ADC_Channel_0, 1, ADC_SampleTime_55Cycles5);
    ADC_RegularChannelConfig(ADC1, ADC_Channel_1, 2, ADC_SampleTime_55Cycles5);
    ADC_RegularChannelConfig(ADC1, ADC_Channel_2, 3, ADC_SampleTime_55Cycles5);
    ADC_RegularChannelConfig(ADC1, ADC_Channel_3, 4, ADC_SampleTime_55Cycles5);

    ADC_Cmd(ADC1, ENABLE);
    MyDMA_Init(AD_Data);
    //使能ADC1的DMA请求，注意ADC2不能发起DMA请求
    ADC_DMACmd(ADC1, ENABLE);

    //下面四行是固定流程，复位校准寄存器，开启校准寄存器
    ADC_ResetCalibration(ADC1);//开始复位校准寄存器
    while(ADC_GetResetCalibrationStatus(ADC1) == SET);//循环直至复位校准寄存器完成
    ADC_StartCalibration(ADC1);//开启校准寄存器
    while(ADC_GetCalibrationStatus(ADC1) == SET);//循环直至校准结束
	/*ADC触发*/
	ADC_SoftwareStartConvCmd(ADC1, ENABLE);	//软件触发ADC开始工作，由于ADC处于连续转换模式，故触发一次后ADC就可以一直连续不断地工作
}

