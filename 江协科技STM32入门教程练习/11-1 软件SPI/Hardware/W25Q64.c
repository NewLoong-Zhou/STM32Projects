#include "W25Q64.h"
#include "OLED.h"

void W25Q64_Init(void)
{
    MySPI_Init();//上级模块初始化
}
//读状态寄存器1
uint8_t W25Q64_ReadSR1(void)
{
    uint8_t SR1;
    W25Q64_Start();
    MySPI_SendOnly(Read_SR1);
    SR1 = MySPI_ReceiveOnly();
    W25Q64_End();
    return SR1;

}

uint8_t W25Q64_BUSYbit(void)
{
    return (W25Q64_ReadSR1()) & 1;
}
//NewSatus可选Write_Enable和Write_Disable
void W25Q64_WriteNewStatus(uint8_t NewSatus)
{
    W25Q64_Start();
    MySPI_SendOnly(NewSatus);
    W25Q64_End();
}
void W25Q64_PageProgram(uint8_t Address1, uint8_t Address2, uint8_t Address3, uint8_t B)
{
    W25Q64_Start();
    MySPI_SendOnly(Page_Program);
    MySPI_SendOnly(Address1);//A23-16
    MySPI_SendOnly(Address2);//A15-8
    MySPI_SendOnly(Address3);//A7-0
    MySPI_SendOnly(B);
    W25Q64_End();
}

//指定地址写入单字节，包括写使能，扇区擦除，等待忙碌状态结束，页编程，等待忙碌状态结束，写失能
void W25Q64_WriteOneByte(uint8_t Address1, uint8_t Address2, uint8_t Address3, uint8_t B)
{
    W25Q64_WriteNewStatus(Write_Enable);
    W25Q64_EraseSector(Address1, Address2, Address3);
    //等待擦除工作完成
    while (W25Q64_BUSYbit() == 1)
    {
        OLED_ShowString(3, 1, "Erasing...");
    }
    OLED_ShowString(3, 11, "done");
    //由于WEL会在每一次擦除和页编程后自动清零，这里也要再次使能
    W25Q64_WriteNewStatus(Write_Enable);
    W25Q64_PageProgram(Address1, Address2, Address3, B);
    while (W25Q64_BUSYbit() == 1)
    {
        OLED_ShowString(4, 1, "Writing...");
    }
    OLED_ShowString(4, 11, "done");
}

uint8_t W25Q64_ReadOneByte(uint8_t Address1, uint8_t Address2, uint8_t Address3)
{
    uint8_t B;
    W25Q64_Start();
    MySPI_SendOnly(Read_Data);
    MySPI_SendOnly(Address1);//A23-16
    MySPI_SendOnly(Address2);//A15-8
    MySPI_SendOnly(Address3);//A7-0
    B = MySPI_ReceiveOnly();
    W25Q64_End();
    return B;
}

void W25Q64_Start(void)
{
    MySPI_SS_W(0);//拉低片选电平，开始通信
}
void W25Q64_End(void)
{
    MySPI_SS_W(1);//拉高片选电平，结束通信
}

void W25Q64_EraseSector(uint8_t Address1, uint8_t Address2, uint8_t Address3)
{
    W25Q64_Start();
    MySPI_SendOnly(Sector_Erase);
    MySPI_SendOnly(Address1);//A23-16
    MySPI_SendOnly(Address2);//A15-8
    MySPI_SendOnly(Address3);//A7-0
    W25Q64_End();
}
