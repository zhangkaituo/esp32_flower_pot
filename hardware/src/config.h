#ifndef CONFIG_H
#define CONFIG_H

// ========== 板子信息 ==========
// ESP32-S3 N16R8

// ========== I2C 引脚 ==========
#define I2C_SDA_PIN          1
#define I2C_SCL_PIN          2

// ========== 传感器引脚 ==========
// 土壤湿度传感器 (ADC)
#define SOIL_MOISTURE_PIN    3

// ========== ILI9341 显示屏引脚 (SPI) ==========
#define TFT_CS_PIN           10
#define TFT_DC_PIN           11
#define TFT_RST_PIN          12
#define TFT_MOSI_PIN         13
#define TFT_SCLK_PIN         14

// ========== 传感器 I2C 地址 ==========
#define SHT20_I2C_ADDR       0x40
#define BH1750_I2C_ADDR      0x23

// ========== 阈值设置 ==========
// 土壤湿度阈值 (0-4095, 越低越干)
#define MOISTURE_THRESHOLD_LOW   1500  // 干燥
#define MOISTURE_THRESHOLD_HIGH  2800  // 湿润

#endif
