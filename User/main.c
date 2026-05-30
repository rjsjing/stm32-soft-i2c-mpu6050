#include "stm32f10x.h"
#include "MyI2C.h"
#include "MPU6050.h"
#include "OLED.h"  
int16_t AX,AY,AZ,GX,GY,GZ;

int main(void)
{
    OLED_Init();      // 初始化OLED显示屏
    MyI2C_Init();     // 初始化I2C接口
	
	MPU6050_Init();   // 初始化MPU6050传感器
	
	OLED_ShowString(1,1,"ID:");
	uint8_t ID = MPU6050_GetID();
	OLED_ShowHexNum(1,4,ID,2);

    while (1)   
    {
        MPU6050_GetData(&AX, &AY, &AZ, &GX, &GY, &GZ);
		OLED_ShowSignedNum(2,1,AX,5);
		OLED_ShowSignedNum(3,1,AY,5);
		OLED_ShowSignedNum(4,1,AZ,5);
		OLED_ShowSignedNum(2,8,GX,5);
		OLED_ShowSignedNum(3,8,GY,5);
		OLED_ShowSignedNum(4,8,GZ,5);
	}
   
}
