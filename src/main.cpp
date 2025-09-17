#include <Arduino.h>
#include <WiFi.h>
#include "clock.h"
#include "wifi_handler.h"

// 记录上次同步时间
unsigned long lastSyncTime = 0;
// 同步间隔（30分钟）
const unsigned long syncInterval = 30 * 60 * 1000;

void setup() {
  Serial.begin(115200);
  
  // 初始化RTC
  initRTC();
  
  // 扫描并连接WiFi
  if (scanAndConnectToWiFi()) {
    // 连接成功后同步时间
    setTimeFromNTP();
    lastSyncTime = millis();
  }
}
void loop() {
  // 每30分钟同步一次时间
  if (millis() - lastSyncTime >= syncInterval) {
    if (isWiFiConnected()) {
      syncTimeWithNTP();
      lastSyncTime = millis();
    }
  }
  
  // 可以在这里添加其他需要定期执行的代码
  delay(1000);
}