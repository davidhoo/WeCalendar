#include <Arduino.h>
#include "epd_driver.h"

void setup() {
  Serial.begin(115200);
  Serial.println("WeCalendar starting...");
  
  // 初始化EPD管理器（包含WiFi连接、NTP初始化、首次更新等）
  epdManager.initialize();
  
  Serial.println("WeCalendar initialization completed");
}

void loop() {
  // 检查是否需要定期更新
  if (epdManager.shouldUpdate()) {
    epdManager.forceUpdate();
  }
  
  // 检查WiFi连接状态（每30秒检查一次）
  static unsigned long lastWiFiCheck = 0;
  if (millis() - lastWiFiCheck >= 30000) {
    if (!isWiFiConnected()) {
      Serial.println("WiFi disconnected, attempting to reconnect...");
      scanAndConnectToWiFi();
    }
    lastWiFiCheck = millis();
  }
  
  delay(1000);
}
