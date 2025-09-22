#include "stm32f10x.h"


#ifndef __AD_H
#define __AD_H
void AD_Init(uint16_t AD_Data[4]);
uint16_t AD_GetValue(uint8_t ADC_Channel);

#endif
