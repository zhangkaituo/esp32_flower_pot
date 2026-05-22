# ESP32-S3 Smart Flower Pot

基于 ESP32-S3 N16R8 的智能花盆环境监测站，自己做着玩。

## 功能

- SHT20 温湿度监测
- GY-30 (BH1750) 光照强度监测
- 电容式土壤湿度监测
- ILI9341 TFT 屏幕实时显示（待接入）

## 硬件清单

| 部件 | 说明 |
|------|------|
| ESP32-S3 N16R8 | 主控 |
| SHT20 | 温湿度传感器 (I2C) |
| GY-30 (BH1750) | 光照传感器 (I2C) |
| 电容式土壤湿度传感器 | ADC |
| ILI9341 IPS 显示屏 | SPI (待接入) |

## 项目结构

```
esp32_flower_pot/
├── esp32_flower_pot.ino   # 主程序
├── src/
│   └── config.h           # 引脚和阈值配置
└── README.md
```

## 开发环境

- Arduino IDE 2.x
- ESP32-S3 开发板支持包 (esp32 by Espressif Systems)

## 需要安装的库

在 Arduino IDE 中：工具 → 管理库 → 搜索安装：

- **TFT_eSPI** — ILI9341 显示屏驱动

## 引脚接线

| 功能 | ESP32-S3 引脚 | 协议 |
|------|--------------|------|
| I2C SDA (SHT20 + BH1750) | GPIO1 | I2C |
| I2C SCL (SHT20 + BH1750) | GPIO2 | I2C |
| 土壤湿度传感器 | GPIO3 | ADC |
| ILI9341 CS | GPIO10 | SPI |
| ILI9341 DC | GPIO11 | SPI |
| ILI9341 RST | GPIO12 | SPI |
| ILI9341 MOSI | GPIO13 | SPI |
| ILI9341 SCLK | GPIO14 | SPI |

### I2C 设备地址

| 设备 | 地址 |
|------|------|
| SHT20 | 0x40 |
| BH1750 | 0x23 |

## 使用方法

1. 安装 Arduino IDE 2.x
2. 安装 ESP32-S3 开发板支持包
3. 连接传感器和水泵
4. 选择板子：ESP32S3 Dev Module
5. 上传代码
6. 打开串口监视器 (115200 baud) 查看数据

## 串口输出示例

```
ESP32-S3 Smart Flower Pot starting...
BH1750 initialized
Setup complete.
Sensors: SHT20 (temp/humidity), BH1750 (light), Soil Moisture
-------------------------------------------
Temp: 25.3°C  Hum: 62.1%  Light: 345 lux  Soil: 2100  [OK]
Temp: 25.3°C  Hum: 62.0%  Light: 342 lux  Soil: 2080  [OK]
```
