#include <Arduino.h>
#include <WiFi.h>
#include "clock.h"
#include "wifi_handler.h"
#include "epd_driver.h"
#include "weather_handler.h"

// 记录上次同步时间
unsigned long lastSyncTime = 0;
// 同步间隔（30分钟）
const unsigned long syncInterval = 30 * 60 * 1000;

void setup() {
  Serial.begin(115200);
  
  // 初始化NTP
  initNTP();
  
  // 扫描并连接WiFi
  if (scanAndConnectToWiFi()) {
    // 连接成功后同步时间
    setTimeFromNTP();
    lastSyncTime = millis();
  }
  
  // 初始化墨水屏
  initEPD();
  
  // 显示日期和时间
  displayDateTime();
}
void loop() {
  // 每30分钟同步一次时间
  if (millis() - lastSyncTime >= syncInterval) {
    if (isWiFiConnected()) {
      syncTimeWithNTP();
      lastSyncTime = millis();
    }
  }
  
  // 每10分钟更新一次屏幕显示
  static unsigned long lastDisplayTime = 0;
  if (millis() - lastDisplayTime >= 600000) {
    displayDateTime();
    lastDisplayTime = millis();
  }
  
  delay(1000);
}
