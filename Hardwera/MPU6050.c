#include "stm32f10x.h"
#include "MPU6050.h"
#include "MyI2C.h"

#define MPU6050_ADDRESS    0xD0

// 单字节写入
void MPU6050_WriteReg(uint8_t reg, uint8_t data)
{
    MyI2C_Start();
    MyI2C_SendByte(MPU6050_ADDRESS);
    MyI2C_ReceiveAck();
    
    MyI2C_SendByte(reg);
    MyI2C_ReceiveAck();
    
    MyI2C_SendByte(data);
    MyI2C_ReceiveAck();
    
    MyI2C_Stop();
}

// 连续写入
void MPU6050_WriteRegs(uint8_t reg, uint8_t* data, uint8_t length)
{
    MyI2C_Start();
    MyI2C_SendByte(MPU6050_ADDRESS);
    MyI2C_ReceiveAck();
    
    MyI2C_SendByte(reg);
    MyI2C_ReceiveAck();
    
    for(uint8_t i=0; i<length; i++)
    {
        MyI2C_SendByte(data[i]);
        MyI2C_ReceiveAck();
    }
    MyI2C_Stop();
}

// 单字节读取 
uint8_t MPU6050_ReadReg(uint8_t reg)
{
    uint8_t data;
    
    MyI2C_Start();
    MyI2C_SendByte(MPU6050_ADDRESS);
    MyI2C_ReceiveAck();
    
    MyI2C_SendByte(reg);
    MyI2C_ReceiveAck();
    
    MyI2C_Start();
    MyI2C_SendByte(MPU6050_ADDRESS | 0x01);
    MyI2C_ReceiveAck();

    data = MyI2C_ReceiveByte();
    MyI2C_SendAck(1);            // NACK

    MyI2C_Stop();
    return data;
}

// 连续读取
void MPU6050_ReadRegs(uint8_t reg, uint8_t* data, uint8_t length)
{
    MyI2C_Start();
    MyI2C_SendByte(MPU6050_ADDRESS);
    MyI2C_ReceiveAck();
    
    MyI2C_SendByte(reg);
    MyI2C_ReceiveAck();
    
    MyI2C_Start();
    MyI2C_SendByte(MPU6050_ADDRESS | 0x01);
    MyI2C_ReceiveAck();
    
    for(uint8_t i=0; i<length; i++)
    {
        data[i] = MyI2C_ReceiveByte();  
        
        if(i < length-1)
            MyI2C_SendAck(0);  // ACK 继续
        else
            MyI2C_SendAck(1);  // NACK 结束
    }
    MyI2C_Stop();
}

// 初始化
void MPU6050_Init(void)
{
    MPU6050_WriteReg(MPU6050_PWR_MGMT_1,   0x01);
    MPU6050_WriteReg(MPU6050_PWR_MGMT_2,   0x00);
    MPU6050_WriteReg(MPU6050_SMPLRT_DIV,  0x09);
    MPU6050_WriteReg(MPU6050_CONFIG,      0x06);
    MPU6050_WriteReg(MPU6050_GYRO_CONFIG, 0x18);
    MPU6050_WriteReg(MPU6050_ACCEL_CONFIG,0x18);
}

// 读ID
uint8_t MPU6050_GetID(void)
{
    return MPU6050_ReadReg(MPU6050_WHO_AM_I);
}

// 逐个读取6轴数据
void MPU6050_GetData(int16_t *AccX, int16_t *AccY, int16_t *AccZ, 
						int16_t *GyroX, int16_t *GyroY, int16_t *GyroZ)
{
	uint8_t DataH, DataL;
	
	DataH = MPU6050_ReadReg(MPU6050_ACCEL_XOUT_H);
	DataL = MPU6050_ReadReg(MPU6050_ACCEL_XOUT_L);
	*AccX = (DataH << 8) | DataL;
	
	DataH = MPU6050_ReadReg(MPU6050_ACCEL_YOUT_H);
	DataL = MPU6050_ReadReg(MPU6050_ACCEL_YOUT_L);
	*AccY = (DataH << 8) | DataL;
	
	DataH = MPU6050_ReadReg(MPU6050_ACCEL_ZOUT_H);
	DataL = MPU6050_ReadReg(MPU6050_ACCEL_ZOUT_L);
	*AccZ = (DataH << 8) | DataL;
	
	DataH = MPU6050_ReadReg(MPU6050_GYRO_XOUT_H);
	DataL = MPU6050_ReadReg(MPU6050_GYRO_XOUT_L);
	*GyroX = (DataH << 8) | DataL;
	
	DataH = MPU6050_ReadReg(MPU6050_GYRO_YOUT_H);
	DataL = MPU6050_ReadReg(MPU6050_GYRO_YOUT_L);
	*GyroY = (DataH << 8) | DataL;
	
	DataH = MPU6050_ReadReg(MPU6050_GYRO_ZOUT_H);
	DataL = MPU6050_ReadReg(MPU6050_GYRO_ZOUT_L);
	*GyroZ = (DataH << 8) | DataL;
}