# Smart Flower Pot 智能花盆

智能花盆项目，包含硬件固件、服务端、前端三部分。

## 项目结构

```
esp32_flower_pot/
├── hardware/           # 硬件固件 (ESP32-S3)
├── server/             # 服务端
├── frontend/           # 前端
└── CLAUDE.md
```

## 硬件: hardware/

- ESP32-S3 N16R8 + Arduino IDE 2.x
- 板子: ESP32S3 Dev Module, USB CDC On Boot → Enabled

### 传感器

| 功能 | ESP32-S3 引脚 | 说明 |
|------|--------------|------|
| I2C SDA | GPIO1 | SHT20 + BH1750 并联 |
| I2C SCL | GPIO2 | SHT20 + BH1750 并联 |
| 土壤湿度 | GPIO3 | ADC |

### 显示屏 (待接入)

| 功能 | ESP32-S3 引脚 |
|------|--------------|
| ILI9341 CS | GPIO10 |
| ILI9341 DC | GPIO11 |
| ILI9341 RST | GPIO12 |
| ILI9341 MOSI | GPIO13 |
| ILI9341 SCLK | GPIO14 |

### 语音模块 (待接入)

- INMP441 麦克风 (I2S)
- MAX98357 功放 + 喇叭 (I2S)
- 引脚待定

## 服务端: server/

- 语音识别服务
- 对话/问答接口
- 传感器数据存储

## 前端: frontend/

- 传感器数据展示
- 设备状态管理
