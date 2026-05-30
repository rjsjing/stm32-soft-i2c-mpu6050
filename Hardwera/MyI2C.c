#include "stm32f10x.h"
#include "Delay.h"

void MyI2C_W_SCL(uint8_t BitValue)
{
    GPIO_WriteBit(    //GPIO_WriteBit：STM32 标准库函数，用于控制单个 GPIO 引脚输出高低电平
    GPIOB,        // 端口：B组
    GPIO_Pin_10,  // 引脚：PB10（你的SCL引脚）
    (BitAction)BitValue  // 输出电平：0=低，1=高   强制类型转换，把 0/1 转换成库函数需要的枚举类型 BitAction
    );
    Delay_us(10); // 延时，确保信号稳定
}

void MyI2C_W_SDA(uint8_t BitValue)
{
    GPIO_WriteBit(GPIOB, GPIO_Pin_11, (BitAction)BitValue); // 控制PB11（SDA引脚）的电平
    Delay_us(10); // 延时，确保信号稳定
}

uint8_t MyI2C_R_SDA(void)
{
    // 1. 定义一个8位无符号变量，用来存储读到的SDA电平值
    uint8_t BitValue;
    // 2. 读取PB11引脚的输入电平，存入变量BitValue
    // GPIO_ReadInputDataBit是STM32标准库函数，返回值为0（低电平）或1（高电平）
    BitValue = GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_11);
    // 3. 延时10微秒
    Delay_us(10);
    // 4. 返回读到的电平值（0/1）
    return BitValue;
}

void MyI2C_Init(void)
{
    // 软件读取I2C引脚的时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10 | GPIO_Pin_11; // SCL和SDA
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD; // 开漏输出
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    GPIO_SetBits(GPIOB, GPIO_Pin_10 | GPIO_Pin_11); // 释放总线

}
void MyI2C_Start(void)
{
    MyI2C_W_SDA(1); // SDA=1
    MyI2C_W_SCL(1); // SCL=1
    MyI2C_W_SDA(0); // SDA=0，产生起始条件
    MyI2C_W_SCL(0); // SCL=0，准备发送数据
}

void MyI2C_Stop(void)
{
    MyI2C_W_SDA(0); // SDA=0
    MyI2C_W_SCL(1); // SCL=1
    MyI2C_W_SDA(1); // SDA=1，产生停止条件
}

void MyI2C_SendByte(uint8_t Byte)
{
	uint8_t i;
	for (i = 0; i < 8; i ++)				//循环8次，主机依次发送数据的每一位
	{
		/*两个!可以对数据进行两次逻辑取反，作用是把非0值统一转换为1，即：!!(0) = 0，!!(非0) = 1*/
		MyI2C_W_SDA(!!(Byte & (0x80 >> i)));//使用掩码的方式取出Byte的指定一位数据并写入到SDA线
		MyI2C_W_SCL(1);						//释放SCL，从机在SCL高电平期间读取SDA
		MyI2C_W_SCL(0);						//拉低SCL，主机开始发送下一位数据
	}
}

uint8_t MyI2C_ReceiveByte(void)
{
	uint8_t i, Byte = 0x00;
	MyI2C_W_SDA(1);
	for (i = 0; i < 8; i ++)
	{
		MyI2C_W_SCL(1);
		if (MyI2C_R_SDA())
		{
			Byte |= (0x80 >> i);  // 直接放到对应高位
		}
		MyI2C_W_SCL(0);
	}
	return Byte;
}

void MyI2C_SendAck(uint8_t AckBit)
{
    MyI2C_W_SDA(AckBit); // 发送ACK（0）或NACK（1）
    MyI2C_W_SCL(1); // SCL=1，数据有效
    MyI2C_W_SCL(0); // SCL=0，准备发送下一位
}
uint8_t MyI2C_ReceiveAck(void)
{
    uint8_t AckBit;
    MyI2C_W_SDA(1); // 释放SDA线，准备接收ACK
    MyI2C_W_SCL(1); // SCL=1，数据有效
    AckBit = MyI2C_R_SDA(); // 读取SDA线的电平，判断是否收到ACK,0=ACK，1=NACK
    MyI2C_W_SCL(0); // SCL=0，准备发送下一位
    return AckBit; // 返回ACK状态（0=ACK，1=NACK）
}
