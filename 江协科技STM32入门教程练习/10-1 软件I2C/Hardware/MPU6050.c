#include "MPU6050.h"

void MPU6050_Init(void)
{
    //配置
    MyI2C_Init();
    //解除睡眠模式，指定地址写
    MPU6050_WriteRegister(PWR_MGMT_1, 0x01);

}

void MPU6050_WriteRegister(uint8_t Reg_AD, uint8_t SD)
{
    MyI2C_Start();//S
    MyI2C_SendByte(0xd0);//AD+W
    while (MyI2C_ReceiveAck() == 1);//RA
    MyI2C_SendByte(Reg_AD);//REG_AD
    while (MyI2C_ReceiveAck() == 1);//RA
    MyI2C_SendByte(SD);//SD
    while (MyI2C_ReceiveAck() == 1);//RA
    MyI2C_Stop();//P
}

uint8_t MPU6050_ReadRegister(uint8_t Reg_AD)
{
    uint8_t SD;
    MyI2C_Start();//S
    MyI2C_SendByte(0xd0);//AD+W
    while (MyI2C_ReceiveAck() == 1);//RA
    MyI2C_SendByte(Reg_AD);//REG_AD
    while (MyI2C_ReceiveAck() == 1);//RA
    MyI2C_Start();//Sr
    MyI2C_SendByte(0xd1);//AD+R
    while (MyI2C_ReceiveAck() == 1);//RA
    SD = MyI2C_ReadByte();
    MyI2C_SendAck(1);//SA
    MyI2C_Stop();//P
    return SD;
}


