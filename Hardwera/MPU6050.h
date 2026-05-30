#ifndef __MPU6050_H
#define __MPU6050_H

#include "stm32f10x.h"

#define MPU6050_ADDRESS    0xD0  //MPU6050的I2C地址，写入时最低位为0，读取时最低位为1
#define MPU6050_SMPLRT_DIV   0x19  //陀螺仪采样率分频器寄存器
#define MPU6050_CONFIG       0x1A  //陀螺仪配置寄存器
#define MPU6050_GYRO_CONFIG  0x1B  //陀螺仪配置寄存器
#define MPU6050_ACCEL_CONFIG 0x1C  //加速度计配置寄存器
#define MPU6050_ACCEL_XOUT_H 0x3B  //加速度计X轴高字节寄存器地址
#define MPU6050_ACCEL_XOUT_L 0x3C  //加速度计X
#define MPU6050_ACCEL_YOUT_H 0x3D  //加速度计Y轴高字节寄存器地址
#define MPU6050_ACCEL_YOUT_L 0x3E  //加速度计Y轴低字节寄存器地址
#define MPU6050_ACCEL_ZOUT_H 0x3F  //加速度计Z轴高字节寄存器地址

#define MPU6050_ACCEL_ZOUT_L 0x40  //加速度计Z轴低字节寄存器地址
#define	MPU6050_TEMP_OUT_H	 0x41
#define	MPU6050_TEMP_OUT_L	 0x42
#define MPU6050_GYRO_XOUT_H  0x43  //陀螺仪X轴高字节寄存器地址
#define MPU6050_GYRO_XOUT_L  0x44  //陀螺仪X轴低字节寄存器地址
#define MPU6050_GYRO_YOUT_H  0x45  //陀螺仪Y轴高字节寄存器地址
#define MPU6050_GYRO_YOUT_L  0x46  //陀螺仪Y轴低字节寄存器地址
#define MPU6050_GYRO_ZOUT_H  0x47  //陀螺仪Z轴高字节寄存器地址
#define MPU6050_GYRO_ZOUT_L  0x48  //陀螺仪Z轴低字节寄存器地址

#define MPU6050_PWR_MGMT_1   0x6B  //电源管理寄存器1地址
#define MPU6050_PWR_MGMT_2   0x6C  //电源管理寄存器2地址
#define MPU6050_WHO_AM_I     0x75  //设备ID寄存器地址

void MPU6050_Init(void);

void MPU6050_WriteReg(uint8_t reg, uint8_t data);
void MPU6050_WriteRegs(uint8_t reg, uint8_t* data, uint8_t length);
uint8_t MPU6050_ReadReg(uint8_t reg);
void MPU6050_ReadRegs(uint8_t reg, uint8_t* data, uint8_t length);
uint8_t MPU6050_GetID(void);
void MPU6050_GetData(int16_t *AccX, int16_t *AccY, int16_t *AccZ, 
						int16_t *GyroX, int16_t *GyroY, int16_t *GyroZ);



#endif
