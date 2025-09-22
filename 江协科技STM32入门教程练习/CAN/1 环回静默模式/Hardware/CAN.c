#include "CAN.h"
#include "OLED.h"
void MyCAN_Init(void)
{
    uint8_t CAN_InitStatus;
    uint8_t CAN_ModeStatus;
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_CAN1, ENABLE);

    //让CAN外设进入初始化模式，以配置CAN外设
    CAN_InitTypeDef CAN_Initstructure;
    CAN_Initstructure.CAN_Prescaler = 48;
    CAN_Initstructure.CAN_Mode = CAN_Mode_Silent_LoopBack;
    CAN_Initstructure.CAN_SJW = CAN_SJW_2tq;
    CAN_Initstructure.CAN_BS1 = CAN_BS1_2tq;
    CAN_Initstructure.CAN_BS2 = CAN_BS2_3tq;
    CAN_Initstructure.CAN_TTCM = DISABLE;
    CAN_Initstructure.CAN_ABOM = DISABLE;
    CAN_Initstructure.CAN_AWUM = DISABLE;
    CAN_Initstructure.CAN_NART = DISABLE;
    CAN_Initstructure.CAN_RFLM = DISABLE;
    CAN_Initstructure.CAN_TXFP = DISABLE;
    CAN_InitStatus= CAN_Init(CAN1, &CAN_Initstructure);

    //初始化成功，CAN外设进入正常模式工作CAN_Init()函数封装了CAN总线从初始化模式到正常模式的过程
    if (CAN_InitStatus == CAN_InitStatus_Success)
    {
        OLED_ShowString(4,1,"Start success");
    }
    else 
    {
        OLED_Clear();
        OLED_ShowString(1,1,"Start fail");
    }

    CAN_FilterInitTypeDef CAN_FilterInitStructure;
    //自测用列表即可
    CAN_FilterInitStructure.CAN_FilterMode = CAN_FilterMode_IdList;
    CAN_FilterInitStructure.CAN_FilterScale = CAN_FilterScale_16bit;
    CAN_FilterInitStructure.CAN_FilterNumber = 0;
    CAN_FilterInitStructure.CAN_FilterFIFOAssignment = CAN_Filter_FIFO0;
    //low和FR1有关，high和FR2有关
    CAN_FilterInitStructure.CAN_FilterIdLow = 0x555<<5;
    CAN_FilterInitStructure.CAN_FilterIdHigh = 0x444<<5;
    CAN_FilterInitStructure.CAN_FilterMaskIdLow = 0x333<<5;
    CAN_FilterInitStructure.CAN_FilterMaskIdHigh = 0x222<<5;
    //使能
    CAN_FilterInitStructure.CAN_FilterActivation = ENABLE;
    CAN_FilterInit(&CAN_FilterInitStructure);
}   

//自测模式，回环静默模式，自己给自己发信息
uint8_t MyCAN_SelfSend(uint8_t Data[8])
{
    uint8_t i;
    CanTxMsg CanTxMsgStructure;
    CanTxMsgStructure.StdId = 0x555;
    for (i = 0; i < 2; i++)
    {
        CanTxMsgStructure.Data[i] = Data[i];
    }

    CanTxMsgStructure.DLC = 2;
    CanTxMsgStructure.ExtId = 0;
    CanTxMsgStructure.RTR = CAN_RTR_Data;
    CanTxMsgStructure.IDE = CAN_Id_Standard;
    //返回值是使用的发送邮箱
    return CAN_Transmit(CAN1, &CanTxMsgStructure);
}

void MyCAN_SelfReceive(CanRxMsg* RxMessage)
{
    //Receive操作已经让FIFO释放了，不需要再加释放代码
    CAN_Receive(CAN1, CAN_FIFO0, RxMessage);
}
