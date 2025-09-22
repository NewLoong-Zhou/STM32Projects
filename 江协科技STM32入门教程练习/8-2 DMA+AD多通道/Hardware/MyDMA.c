#include "MyDMA.h"

void MyDMA_Init(uint16_t AD_Data[4])
{
    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1, ENABLE);
    DMA_InitTypeDef DMA_InitStructure;
    //赋默认值
    DMA_StructInit(&DMA_InitStructure);
    DMA_InitStructure.DMA_PeripheralBaseAddr = (uint32_t)&(ADC1->DR);
    DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_HalfWord;
    DMA_InitStructure.DMA_MemoryBaseAddr = (uint32_t)AD_Data;
    DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_HalfWord;
    //硬件触发（外设寄存器至存储器），不是存储器到存储器
    DMA_InitStructure.DMA_M2M = DMA_M2M_Disable;
    //缓冲四个数据（此次传输目的地为存储器，所以单位为存储器数据大小）
    DMA_InitStructure.DMA_BufferSize = 4;
    //外设是数据来源
    DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralSRC;
    //外设寄存器地址固定，不自增
    DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
    //存储器位置自增
    DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;
    //配合ADC的连续模式使用
    DMA_InitStructure.DMA_Mode = DMA_Mode_Circular;
    //该DMA通道中等优先级
    DMA_InitStructure.DMA_Priority = DMA_Priority_Medium;
    DMA_Init(DMA1_Channel1, &DMA_InitStructure);
    // DMA_Cmd(DMA1_Channel1, DISABLE);
    // DMA_Init函数中已经通过DMA_BufferSize的值把计数器数据数目设置为4了，下面那条代码是冗余操作
    // DMA_SetCurrDataCounter(DMA1_Channel1, 4);
    DMA_Cmd(DMA1_Channel1, ENABLE);

}
