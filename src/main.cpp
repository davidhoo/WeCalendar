#include <Arduino.h>
#include <WiFi.h>
#include "clock.h"
#include "wifi_handler.h"
#include "epd_driver.h"
#include "weather_handler.h"

// 记录上次更新时间
unsigned long lastUpdateTime = 0;
// 更新间隔（10分钟）
const unsigned long updateInterval = 10 * 60 * 1000;

void setup() {
  Serial.begin(115200);
  
  
  // 扫描并连接WiFi
  if (scanAndConnectToWiFi()) {
    // 初始化NTP
    initNTP();
    // 连接成功后同步时间
    setTimeFromNTP();
    lastUpdateTime = millis();
  }
  
  // 初始化墨水屏
  initEPD();
  
  // 显示日期和时间
  displayDateTime();
}
void loop() {
  // 每10分钟更新一次：时间、天气，然后刷新屏幕
  if (millis() - lastUpdateTime >= updateInterval) {
    if (isWiFiConnected()) {
      // 同步时间
      syncTimeWithNTP();
    }
    // 更新屏幕显示（包含天气信息）
    displayDateTime();
    lastUpdateTime = millis();
  }
  
  delay(1000);
}
