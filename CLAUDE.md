# CLAUDE.md — STM32F103C8T6 软件I2C读取MPU6050

## 技术栈

- **MCU**: STM32F103C8T6（Cortex-M3, 64KB Flash, 20KB SRAM, 72MHz）
- **库**: ST 标准外设库 v3.5.0
- **构建工具**: Keil MDK uVision5 + EIDE (VSCode 插件 `cl.eide`)
- **调试器**: ST-Link (SWD)

## 目录结构

```
├── Start/           CMSIS 启动 + system_stm32f10x
├── Library/         ST 标准外设库 v3.5.0
├── System/          Delay.c/h — SysTick 延时
├── Hardwera/        自定义硬件驱动
│   ├── MyI2C.c/h    ← 软件 I2C 驱动 (PB10 SCL, PB11 SDA)
│   ├── MPU6050.c/h  ← MPU6050 6轴传感器驱动
│   └── OLED.c/h     ← SSD1306 OLED 驱动
├── User/            main.c, stm32f10x_conf.h, stm32f10x_it.c/h
└── build/Objects/Listings/
```

## 硬件引脚映射

| 引脚 | 功能 | 连接目标 |
|------|------|----------|
| PB10 | GPIO Out OD | MPU6050 SCL (软件I2C时钟) |
| PB11 | GPIO Out OD | MPU6050 SDA (软件I2C数据) |
| PB5 | GPIO Out OD | OLED SCL |
| PB6 | GPIO Out OD | OLED SDA |

## 驱动模块

### MyI2C (Hardwera/MyI2C.c/h) — 软件 I2C
- 模拟 I2C 时序 (PB10=SCL, PB11=SDA)
- `MyI2C_Init()` — 初始化 GPIO 开漏输出
- `MyI2C_Start/Stop/SendByte/ReceiveByte/SendAck/ReceiveAck()`
- 经 10μs 延时保证时序

### MPU6050 (Hardwera/MPU6050.c/h)
- I2C 地址: 0xD0 (AD0=GND)
- WHO_AM_I: 0x68
- `MPU6050_Init()` — 初始化传感器 (唤醒+配置)
- `MPU6050_GetID()` — 读取设备 ID
- `MPU6050_GetData(*AX..*GZ)` — 读取 6 轴原始数据
- 加速度量程: ±2g, 陀螺仪量程: ±250°/s

## 功能说明

软件 I2C 驱动 MPU6050 6 轴传感器 (3 轴加速度 + 3 轴陀螺仪)。OLED 第一行显示设备 ID (0x68), 2-4 行显示加速度/陀螺仪原始值。10μs 延时保证 I2C 时序。

## 编码规范
- 函数命名: `模块名_操作()`
- 寄存器地址用 `#define` 宏
- 编码: UTF-8，注释用中文

## Git 规范
```
main              ← 稳定分支
提交: feat:/fix:/docs: 格式
```

## 构建命令
```
Keil:  打开 Project.uvprojx → F7 编译 → F8 烧录
EIDE:  Ctrl+Shift+P → "EIDE: Build"
```

## 注意事项
- `USE_STDPERIPH_DRIVER` + `STM32F10X_MD` 必须定义
- 软件 I2C 使用 GPIO 开漏输出 (OD), 需外部上拉电阻
- MPU6050 初始化需先唤醒 (PWR_MGMT_1 = 0x00)
