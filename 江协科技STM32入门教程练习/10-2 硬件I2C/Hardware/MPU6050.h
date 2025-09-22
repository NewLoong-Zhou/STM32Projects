#include "stm32f10x.h"
#include "I2C.h"

#ifndef __MPU6050_H
#define __MPU6050_H

#define PWR_MGMT_1 0x6b
#define SELF_TEST_X 0x0d
#define SELF_TEST_Y 0x0d
#define SELF_TEST_Z 0x0f
#define SELF_TEST_A 0x10
#define SMPRT_DIV 0x19
#define	CONFIG 0x1A
#define GYRO_CONFIG 0x1b
#define ACCEL_CONFIG 0x1c
#define ACCEL_XOUT_H 0x3b
#define ACCEL_XOUT_L 0x3c
#define ACCEL_YOUT_H 0x3d
#define ACCEL_YOUT_L 0x3e
#define ACCEL_ZOUT_H 0x3f
#define ACCEL_ZOUT_L 0x40
#define TEMP_OUT_H 0x41
#define TEMP_OUT_L 0x42
#define GYRO_XOUT_H 0x43
#define GYRO_XOUT_L 0x44
#define GYRO_YOUT_H 0x45
#define GYRO_YOUT_L 0x46
#define GYRO_ZOUT_H 0x47
#define GYRO_ZOUT_L 0x48
#define WHO_AM_I 0x75
void MPU6050_WriteReg(uint8_t Reg_AD, uint8_t SD);
uint8_t MPU6050_ReadReg(uint8_t Reg_AD);
void MPU6050_WaitForEVENT(I2C_TypeDef* I2Cx, uint32_t I2C_EVENT);
void MPU6050_Init(void);
#endif
