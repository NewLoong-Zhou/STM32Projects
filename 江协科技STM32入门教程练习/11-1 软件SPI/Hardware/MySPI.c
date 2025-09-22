#include "MySPI.h"

void MySPI_Init(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

    //SS, SCK, MOSI信号线均为推挽输出
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_7;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;

    GPIO_Init(GPIOA, &GPIO_InitStructure);

    //MISO信号线为上拉输入
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;

    GPIO_Init(GPIOA, &GPIO_InitStructure);

    //空闲时，从机片选信号高电平，时钟信号低电平，以模拟SPI模式0
    GPIO_SetBits(GPIOA, MySPI_SS);
    GPIO_ResetBits(GPIOA, MySPI_SCK);
}


void MySPI_SS_W(uint8_t SS_bit) //低电平表示和对应信号线连接的从机通信开始
{
    GPIO_WriteBit(GPIOA, MySPI_SS, (BitAction)!!(SS_bit));
    Delay_us(10);

}
uint8_t MySPI_SS_R(void) //低电平表示和对应信号线连接的从机通信开始
{
    return GPIO_ReadInputDataBit(GPIOA, MySPI_SS);
}


void MySPI_SCK_W(uint8_t SCK_bit)
{
    GPIO_WriteBit(GPIOA, MySPI_SCK, (BitAction)!!(SCK_bit));
    Delay_us(10);
}

void MySPI_MOSI_W(uint8_t MOSI_bit)
{
    GPIO_WriteBit(GPIOA, MySPI_MOSI, (BitAction)!!(MOSI_bit));
    Delay_us(10);

}

uint8_t MySPI_MISO_R(void)
{
    return GPIO_ReadInputDataBit(GPIOA, MySPI_MISO);
}

void MySPI_SendOnly(uint8_t DO) //主机向从机发送指定数据，不在意从机发过来的数据
{
    uint8_t DO_bit;
    int i;
    while (MySPI_SS_R() == 1); //通信未开始，便等待
    //SS低电平后，数据信号线移出第一个数据
    //模拟移出操作，此时MOSI线的电平会更新
    DO_bit = (DO >> 7) & 1; //取DO最高位
    MySPI_MOSI_W(DO_bit);
    MySPI_SCK_W(1);//手动产生第一个时钟沿，模拟移入操作，MOSI信号线上的电平将被从机接收
    for (i = 6; i >= 0; i--)
    {
        MySPI_SCK_W(0);//手动产生第二个时钟沿，模拟移出操作
        DO_bit = (DO >> i) & 1;
        MySPI_MOSI_W(DO_bit);
        MySPI_SCK_W(1);//模拟移入
    }

    MySPI_SCK_W(0);//回归空闲，注意包括以上所有流程仅有空闲时可以在MOSI信号线上写入数据
}

uint8_t MySPI_ReceiveOnly(void) //主机从从机读取数据，不在意向从机发送了什么
{
    uint8_t DI, DI_bit;
    int i;
    DI = 0x00;
    while (MySPI_SS_R() == 1); //通信未开始，便等待
    DI_bit = MySPI_MISO_R();
    DI = DI | (DI_bit << 7);
    MySPI_SCK_W(1);//手动产生第一个时钟沿，模拟移入操作，MISO信号线上的电平将被主机接收
    for (i = 6; i >= 0; i--)
    {
        MySPI_SCK_W(0);//手动产生第二个时钟沿，模拟移出操作
        DI_bit = MySPI_MISO_R();
        DI = DI | (DI_bit << i);    
        MySPI_SCK_W(1);//模拟移入
    }
    MySPI_SCK_W(0);//回归空闲，注意包括以上所有流程仅有空闲时可以在MISO信号线上读取数据
    return DI;
}
