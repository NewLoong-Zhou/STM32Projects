#include "stm32f10x.h"

#ifndef __PWMI_H
#define __PWMI_H
void PWMI_Init(void);
uint16_t PWMI_GetFreq(void);
uint16_t PWMI_GetDuty(void);

#endif
