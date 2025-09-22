#include "MPU6050.h"

void MPU6050_Init(void)
{
    //配置
    MyI2C_Init();
    //解除睡眠模式，指定地址写
/*MPU6050寄存器初始化，需要对照MPU6050手册的寄存器描述配置，此处仅配置了部分重要的寄存器*/
	MPU6050_WriteReg(PWR_MGMT_1, 0x01);				//电源管理寄存器1，取消睡眠模式，选择时钟源为X轴陀螺仪
	MPU6050_WriteReg(SMPRT_DIV, 0x09);				//采样率分频寄存器，配置采样率
	MPU6050_WriteReg(CONFIG, 0x06);					//配置寄存器，配置DLPF
	MPU6050_WriteReg(GYRO_CONFIG, 0x18);			//陀螺仪配置寄存器，选择满量程为±2000°/s
	MPU6050_WriteReg(ACCEL_CONFIG, 0x18);			//加速度计配置寄存器，选择满量程为±16g


}

void MPU6050_WaitForEVENT(I2C_TypeDef* I2Cx, uint32_t I2C_EVENT)
{
    uint32_t Timeout = 10000;
    while (I2C_CheckEvent(I2C2, I2C_EVENT) != SUCCESS)
    {
        Timeout--;
        if (Timeout == 0)
        {
            //如果超时，点亮LED，作为错误指示
            GPIO_ResetBits(GPIOA, GPIO_Pin_1);
            break;
        }
    }
}
void MPU6050_WriteReg(uint8_t Reg_AD, uint8_t SD)
{
    MyI2C_Start();//S
    MPU6050_WaitForEVENT(I2C2, I2C_EVENT_MASTER_MODE_SELECT);//EV5
    I2C_Send7bitAddress(I2C2, (0x68<<1), I2C_Direction_Transmitter);
    MPU6050_WaitForEVENT(I2C2, I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED);//EV6
    I2C_SendData(I2C2, Reg_AD);
    MPU6050_WaitForEVENT(I2C2, I2C_EVENT_MASTER_BYTE_TRANSMITTING);//EV8
    I2C_SendData(I2C2, SD);//写入DR，清除EV8
    MPU6050_WaitForEVENT(I2C2, I2C_EVENT_MASTER_BYTE_TRANSMITTED);//等待EV8_2
	I2C_GenerateSTOP(I2C2, ENABLE);//硬件I2C生成终止条件，终止后硬件清除EV8_2
}

uint8_t MPU6050_ReadReg(uint8_t Reg_AD)
{
    uint8_t SD;
    MyI2C_Start();//S
    MPU6050_WaitForEVENT(I2C2, I2C_EVENT_MASTER_MODE_SELECT);

    I2C_Send7bitAddress(I2C2, (0x68<<1), I2C_Direction_Transmitter);
    MPU6050_WaitForEVENT(I2C2, I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED);

    I2C_SendData(I2C2, Reg_AD);
    MPU6050_WaitForEVENT(I2C2, I2C_EVENT_MASTER_BYTE_TRANSMITTED);

    MyI2C_Start();//Sr
    MPU6050_WaitForEVENT(I2C2, I2C_EVENT_MASTER_MODE_SELECT);

    I2C_Send7bitAddress(I2C2, (0x68<<1), I2C_Direction_Receiver);
    MPU6050_WaitForEVENT(I2C2, I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED);//其实这条指令结束后，STM32就开始接收MPU6050的数据了，而不是等到调用ReceiveData函数

    I2C_AcknowledgeConfig(I2C2, DISABLE);
	I2C_GenerateSTOP(I2C2, ENABLE);		//在接收最后一个字节之前提前申请停止条件
    									
	MPU6050_WaitForEVENT(I2C2, I2C_EVENT_MASTER_BYTE_RECEIVED);				//等待EV7
	SD = I2C_ReceiveData(I2C2);											//读取DR，其实更应该翻译成read
	
	I2C_AcknowledgeConfig(I2C2, ENABLE);									//将应答恢复为使能，为了不影响后续可能产生的读取多字节操作
	
	return SD;
}


