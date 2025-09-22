#include "MyCAN.h"

void MyCAN_Init(void)
{
    //使能PA11和PA12
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_CAN1, ENABLE);
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    CAN_InitTypeDef CAN_InitStructure;
    CAN_InitStructure.CAN_Mode = CAN_Mode_Normal;
    CAN_InitStructure.CAN_BS1 = CAN_BS1_2tq;
    CAN_InitStructure.CAN_BS2 = CAN_BS2_3tq;
    CAN_InitStructure.CAN_SJW = CAN_SJW_2tq;
    CAN_InitStructure.CAN_Prescaler = 48;
    CAN_InitStructure.CAN_NART = DISABLE;
    CAN_InitStructure.CAN_RFLM = DISABLE;
    CAN_InitStructure.CAN_TTCM = DISABLE;
    CAN_InitStructure.CAN_TXFP = DISABLE;
    CAN_InitStructure.CAN_ABOM = DISABLE;
    CAN_InitStructure.CAN_AWUM = DISABLE;

    CAN_Init(CAN1, &CAN_InitStructure);
    CAN_FilterInitTypeDef CAN_FilterInitStructure;
   
    //没有任何过滤
    CAN_FilterInitStructure.CAN_FilterMode = CAN_FilterMode_IdMask;
    CAN_FilterInitStructure.CAN_FilterScale = CAN_FilterScale_32bit;
    CAN_FilterInitStructure.CAN_FilterIdHigh = 0x0000;
    CAN_FilterInitStructure.CAN_FilterIdLow = 0x0000;
    CAN_FilterInitStructure.CAN_FilterMaskIdHigh = 0x0000;
    CAN_FilterInitStructure.CAN_FilterMaskIdLow = 0x0000;
    CAN_FilterInitStructure.CAN_FilterNumber = 0;
    CAN_FilterInitStructure.CAN_FilterFIFOAssignment = CAN_Filter_FIFO0;
    CAN_FilterInitStructure.CAN_FilterActivation = ENABLE;
    CAN_FilterInit(&CAN_FilterInitStructure);

}


uint8_t MyCAN_SendStdData(uint32_t StdId, uint8_t Length, uint8_t Data[8])
{
    CanTxMsg TxMessage;
    uint8_t i;
    for(i = 0; i < Length; i++)
    {
        TxMessage.Data[i] = Data[i];
    }
    TxMessage.DLC = Length;
    TxMessage.ExtId = 0;
    TxMessage.IDE = CAN_Id_Standard;
    TxMessage.RTR = CAN_RTR_Data;
    TxMessage.StdId = StdId;
    return CAN_Transmit(CAN1, &TxMessage);
}

uint8_t MyCAN_SendStdREMOTE(uint32_t StdId, uint8_t Length)
{
    CanTxMsg TxMessage;
    TxMessage.DLC = Length;
    TxMessage.ExtId = 0;
    TxMessage.IDE = CAN_Id_Standard;
    TxMessage.RTR = CAN_RTR_Remote;
    TxMessage.StdId = StdId;
    return CAN_Transmit(CAN1, &TxMessage);
}
uint8_t MyCAN_SendExtData(uint32_t StdId, uint32_t ExtId, uint8_t Length, uint8_t Data[8])
{
    CanTxMsg TxMessage;
    uint8_t i;
    for(i = 0; i < Length; i++)
    {
        TxMessage.Data[i] = Data[i];
    }
    TxMessage.DLC = Length;
    TxMessage.ExtId = ExtId;
    TxMessage.IDE = CAN_Id_Extended;
    TxMessage.RTR = CAN_RTR_Data;
    TxMessage.StdId = StdId;
    return CAN_Transmit(CAN1, &TxMessage);
}

uint8_t MyCAN_SendExtREMOTE(uint32_t StdId, uint32_t ExtId, uint8_t Length)
{
    CanTxMsg TxMessage;
    TxMessage.DLC = Length;
    TxMessage.ExtId = ExtId;
    TxMessage.IDE = CAN_Id_Extended;
    TxMessage.RTR = CAN_RTR_Remote;
    TxMessage.StdId = StdId;
    return CAN_Transmit(CAN1, &TxMessage);
}

void MyCAN_Receive(CanRxMsg* RxMessage)
{
    //Receive操作已经让FIFO释放了，不需要再加释放代码
    CAN_Receive(CAN1, CAN_FIFO0, RxMessage);
}
