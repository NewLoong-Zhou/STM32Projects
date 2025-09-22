#include "stm32f10x.h" // Device header
#include "Delay.h"
#include "OLED.h"
#include "MPU6050.h"


uint8_t AXH, AXL, AYH, AYL, AZH, AZL, GXH, GXL, GYH, GYL, GZH, GZL;
int main(void)
{

  OLED_Init();
  MPU6050_Init();
  MPU6050_WriteRegister(SMPRT_DIV, 0xa0);
  MPU6050_WriteRegister(GYRO_CONFIG, 0x08);
  MPU6050_WriteRegister(ACCEL_CONFIG, 0x08);
  OLED_ShowString(1, 1, "A:");
  OLED_ShowString(1, 8, "G:");

  while (1)
  {
    AXH = MPU6050_ReadRegister(ACCEL_XOUT_H);
    AXL = MPU6050_ReadRegister(ACCEL_XOUT_L);
    AYH = MPU6050_ReadRegister(ACCEL_YOUT_H);
    AYL = MPU6050_ReadRegister(ACCEL_YOUT_L);
    AZH = MPU6050_ReadRegister(ACCEL_ZOUT_H);
    AZL = MPU6050_ReadRegister(ACCEL_ZOUT_L);
    GXH = MPU6050_ReadRegister(GYRO_XOUT_H);
    GXL = MPU6050_ReadRegister(GYRO_XOUT_L);
    GYH = MPU6050_ReadRegister(GYRO_YOUT_H);
    GYL = MPU6050_ReadRegister(GYRO_YOUT_L);
    GZH = MPU6050_ReadRegister(GYRO_ZOUT_H);
    GZL = MPU6050_ReadRegister(GYRO_ZOUT_L);
    int16_t AX = (int16_t)(((uint16_t)AXH << 8) | AXL);
    int16_t AY = (int16_t)(((uint16_t)AYH << 8) | AYL);
    int16_t AZ = (int16_t)(((uint16_t)AZH << 8) | AYL);
    int16_t GX = (int16_t)(((uint16_t)GXH << 8) | GXL);
    int16_t GY = (int16_t)(((uint16_t)GYH << 8) | GYL);
    int16_t GZ = (int16_t)(((uint16_t)GZH << 8) | GYL);
    OLED_ShowSignedNum(2, 1, AX, 5);
    OLED_ShowSignedNum(3, 1, AY, 5);
    OLED_ShowSignedNum(4, 1, AZ, 5);
    OLED_ShowSignedNum(2, 8, GX, 5);
    OLED_ShowSignedNum(3, 8, GY, 5);
    OLED_ShowSignedNum(4, 8, GZ, 5);
    Delay_ms(500);

  }
}

