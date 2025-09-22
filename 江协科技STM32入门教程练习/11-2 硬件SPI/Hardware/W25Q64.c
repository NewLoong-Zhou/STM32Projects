#include "W25Q64.h"
#include "OLED.h"
void W25Q64_W_CS(uint8_t BitValue)
{
	GPIO_WriteBit(GPIOA, GPIO_Pin_4, (BitAction)BitValue);		//根据BitValue，设置SS引脚的电平
}
void W25Q64_Start(void)
{
    W25Q64_W_CS(0);
}
void W25Q64_End(void)
{
    W25Q64_W_CS(1);

}
void W25Q64_Init(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_SPI1, ENABLE);

    //SCK, MOSI信号线均为复用推挽输出
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5 | GPIO_Pin_7;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    //SS为推挽输出，NSS预备应用软件模式
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    //MISO信号线为上拉输入
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    SPI_InitTypeDef SPI_InitStructure;
    SPI_InitStructure.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_8;
    SPI_InitStructure.SPI_CPHA = SPI_CPHA_1Edge;
    SPI_InitStructure.SPI_CPOL = SPI_CPOL_Low;
    SPI_InitStructure.SPI_CRCPolynomial = 7;
    SPI_InitStructure.SPI_DataSize = SPI_DataSize_8b;
    SPI_InitStructure.SPI_Direction = SPI_Direction_2Lines_FullDuplex;
    SPI_InitStructure.SPI_FirstBit = SPI_FirstBit_MSB;
    SPI_InitStructure.SPI_Mode = SPI_Mode_Master;
    SPI_InitStructure.SPI_NSS = SPI_NSS_Soft;

    SPI_Init(SPI1, &SPI_InitStructure);

    SPI_Cmd(SPI1, ENABLE);
    W25Q64_W_CS(1);

}

uint8_t W25Q64_SwapData(uint8_t SendData)
{
    while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_TXE) != SET);	//等待发送数据寄存器空
	
	SPI_I2S_SendData(SPI1, SendData);								//写入数据到发送数据寄存器，开始产生时序
	
	while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_RXNE) != SET);	//等待接收数据寄存器非空
	
	return SPI_I2S_ReceiveData(SPI1);								//读取接收到的数据并返回
}

//读W25Q64的状态寄存器1
uint8_t W25Q64_ReadSR1(void)
{
    uint8_t SR1;
    W25Q64_Start();
    W25Q64_SwapData(Read_SR1);
    SR1 = W25Q64_SwapData(0xff);//读取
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
    W25Q64_SwapData(Write_Enable);
    W25Q64_End();
}
void W25Q64_PageProgram(uint8_t Address1, uint8_t Address2, uint8_t Address3, uint8_t B)
{
    W25Q64_Start();
    W25Q64_SwapData(Page_Program);
    W25Q64_SwapData(Address1);
    W25Q64_SwapData(Address2);
    W25Q64_SwapData(Address3);
    W25Q64_SwapData(B);
    W25Q64_End();

}

//指定地址写入单字节，包括写使能，扇区擦除，等待忙碌状态结束，写使能，页编程，等待忙碌状态结束


void W25Q64_EraseSector(uint8_t Address1, uint8_t Address2, uint8_t Address3)
{
    W25Q64_Start();
    W25Q64_SwapData(Sector_Erase);
    W25Q64_SwapData(Address1);
    W25Q64_SwapData(Address2);
    W25Q64_SwapData(Address3);

    W25Q64_End();

}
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
    W25Q64_SwapData(Read_Data);
    W25Q64_SwapData(Address1);
    W25Q64_SwapData(Address2);
    W25Q64_SwapData(Address3);
    B = W25Q64_SwapData(0xff);//读取
    W25Q64_End();
    return B;
}
