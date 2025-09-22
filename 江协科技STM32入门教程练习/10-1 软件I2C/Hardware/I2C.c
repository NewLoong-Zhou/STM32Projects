#include "I2C.h"
#include "Delay.h"

void MyI2C_W_SCL(uint8_t SCLBit)//STM32完全掌控时钟信号，可只编写SCL的写功能
{
    GPIO_WriteBit(GPIOB, GPIO_Pin_10, (BitAction)SCLBit);
    Delay_us(10);//防止时序超频
}
void MyI2C_W_SDA(uint8_t SDABit)
{
    GPIO_WriteBit(GPIOB, GPIO_Pin_11, (BitAction)SDABit);
    Delay_us(10);//防止时序超频

}
uint8_t MyI2C_R_SDA(void)
{
    uint8_t SDABit;
    SDABit = GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_11);
    Delay_us(10);
    return SDABit;
}
void MyI2C_Init(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    //开漏输出模式，上拉电阻在MPU6050内部
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10 | GPIO_Pin_11;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;

    GPIO_Init(GPIOB, &GPIO_InitStructure);
}

void MyI2C_Start(void)
{
    MyI2C_W_SDA(1);
    MyI2C_W_SCL(1);
    //起始条件：在SCL为高电平时，SDA输出下降沿

    //主机下拉两条线，取得控制权
    MyI2C_W_SDA(0);
    MyI2C_W_SCL(0);
}

void MyI2C_Stop(void)
{
    MyI2C_W_SDA(0);							//拉低SDA，确保SDA为低电平
	MyI2C_W_SCL(1);							//释放SCL，使SCL呈现高电平
	MyI2C_W_SDA(1);							//在SCL高电平期间，释放SDA，产生终止信号
}

void MyI2C_SendByte(uint8_t B)//
{
    uint8_t i;
    for (i = 0; i < 8; i++)
    {
        MyI2C_W_SDA(!!(B&(0x80>>i)));//高位在前
        MyI2C_W_SCL(1);
        /**
         * I2C总线数据传输过程中，时钟信号高电平时，SDA电平不允许改变，
         * 所以在下一个接受下一位数据前，要主动拉低时钟信号
         */
        MyI2C_W_SCL(0);
    }
}

uint8_t MyI2C_ReadByte(void)
{
    uint8_t i,B;
    B = 0x00;
    MyI2C_W_SDA(1);//主机释放SDA线，防止干扰从机传输数据
    for (i = 0; i < 8; i++)
    {
        MyI2C_W_SCL(1);
        B = B | ((MyI2C_R_SDA())*(0x80>>i));
        MyI2C_W_SCL(0);
    }
    return B;
}

void MyI2C_SendAck(uint8_t Ack)
{
    MyI2C_W_SDA(Ack);
    MyI2C_W_SCL(1);
    MyI2C_W_SCL(0);
}

uint8_t MyI2C_ReceiveAck(void)
{
    uint8_t Ack;
    MyI2C_W_SDA(1);//主机释放SDA线，防止干扰从机传输Ack
    MyI2C_W_SCL(1);
    Ack = MyI2C_R_SDA();
    MyI2C_W_SCL(0);
    return Ack;
}
