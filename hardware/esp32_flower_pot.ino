/*
 * ESP32-S3 Smart Flower Pot
 * 智能花盆 - 温湿度/光照/土壤监测
 */

#include "src/config.h"
#include <Wire.h>

// ========== SHT20 传感器 ==========
float temperature = 0.0;   // 温度 (°C)
float humidity = 0.0;      // 相对湿度 (%)

// ========== BH1750 光照传感器 ==========
float lightLevel = 0.0;    // 光照强度 (lux)

// ========== 土壤湿度传感器 ==========
int soilMoisture = 0;      // 土壤湿度 (0-4095)

// ========== 定时器 ==========
unsigned long lastSensorRead = 0;
unsigned long lastDisplayUpdate = 0;
const unsigned long SENSOR_INTERVAL = 2000;   // 2秒读一次传感器
const unsigned long DISPLAY_INTERVAL = 1000;  // 1秒刷新一次屏幕

// ========== 初始化 ==========
void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("=== Boot ===");
  Serial.flush();

  // 初始化 I2C
  Serial.println("Init I2C...");
  Serial.flush();
  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);

  // 初始化引脚
  pinMode(SOIL_MOISTURE_PIN, INPUT);

  // 初始化 BH1750
  Serial.println("Init BH1750...");
  Serial.flush();
  initBH1750();

  Serial.println("Setup complete.");
  Serial.flush();
}

// ========== 主循环 ==========
void loop() {
  unsigned long now = millis();

  // 定时读取传感器
  if (now - lastSensorRead >= SENSOR_INTERVAL) {
    lastSensorRead = now;
    readSensors();
    printSensorData();
  }

  // 定时刷新屏幕 (显示屏就绪后启用)
  // if (now - lastDisplayUpdate >= DISPLAY_INTERVAL) {
  //   lastDisplayUpdate = now;
  //   updateDisplay();
  // }
}

// ========== BH1750 初始化 ==========
void initBH1750() {
  Wire.beginTransmission(BH1750_I2C_ADDR);
  Wire.write(0x10);  // 连续高分辨率模式
  Wire.endTransmission();
  Serial.println("BH1750 initialized");
}

// ========== 传感器读取 ==========
void readSensors() {
  readSHT20();
  readBH1750();
  soilMoisture = analogRead(SOIL_MOISTURE_PIN);
}

// ========== SHT20 读取 ==========
void readSHT20() {
  // 温度测量 (0xF3, 无 hold master)
  Wire.beginTransmission(SHT20_I2C_ADDR);
  Wire.write(0xF3);
  Wire.endTransmission();
  delay(85);

  Wire.requestFrom(SHT20_I2C_ADDR, 2);
  if (Wire.available() == 2) {
    uint16_t rawTemp = (Wire.read() << 8) | Wire.read();
    rawTemp &= ~0x0003;
    temperature = -46.85 + 175.72 * (float)rawTemp / 65536.0;
  }

  // 湿度测量 (0xF5, 无 hold master)
  Wire.beginTransmission(SHT20_I2C_ADDR);
  Wire.write(0xF5);
  Wire.endTransmission();
  delay(85);

  Wire.requestFrom(SHT20_I2C_ADDR, 2);
  if (Wire.available() == 2) {
    uint16_t rawHum = (Wire.read() << 8) | Wire.read();
    rawHum &= ~0x0003;
    humidity = -6.0 + 125.0 * (float)rawHum / 65536.0;
    if (humidity > 100.0) humidity = 100.0;
    if (humidity < 0.0) humidity = 0.0;
  }
}

// ========== BH1750 读取 ==========
void readBH1750() {
  Wire.requestFrom(BH1750_I2C_ADDR, 2);
  if (Wire.available() == 2) {
    uint16_t rawLight = (Wire.read() << 8) | Wire.read();
    lightLevel = (float)rawLight / 1.2;
  }
}

// ========== 串口输出 ==========
void printSensorData() {
  Serial.printf("Temp: %.1f°C  Hum: %.1f%%  Light: %.0f lux  Soil: %d",
                temperature, humidity, lightLevel, soilMoisture);

  if (soilMoisture < MOISTURE_THRESHOLD_LOW) {
    Serial.print("  [DRY]");
  } else if (soilMoisture > MOISTURE_THRESHOLD_HIGH) {
    Serial.print("  [WET]");
  } else {
    Serial.print("  [OK]");
  }
  Serial.println();
}
