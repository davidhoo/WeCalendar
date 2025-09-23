#include <Arduino.h>
#include "epd_driver.h"
#include "wifi_handler.h"
#include "clock.h"

void setup() {
  Serial.begin(115200);
  Serial.println("WeCalendar starting...");
  
  // 1. 首先初始化WiFi连接
  Serial.println("Initializing WiFi...");
  bool wifiSuccess = scanAndConnectToWiFi();
  
  if (wifiSuccess) {
    Serial.println("WiFi connected successfully");
    // 初始化NTP时间同步
    initNTP();
    // 通知EPD管理器WiFi已连接
    epdManager.setWiFiConnected(true);
  } else {
    Serial.println("WiFi connection failed");
    // 通知EPD管理器WiFi未连接
    epdManager.setWiFiConnected(false);
  }
  // 2. 初始化EPD管理器（不依赖WiFi，但不显示内容）
  epdManager.initialize();
  
  // 3. 如果WiFi连接成功，执行首次数据更新并显示
  if (wifiSuccess) {
    epdManager.forceUpdate();
  } else {
    // 如果WiFi连接失败，仍然显示默认数据
    Serial.println("WiFi connection failed, displaying default data");
    epdManager.forceUpdate();
  }
  
  Serial.println("WeCalendar initialization completed");
}

void loop() {
  // 检查WiFi连接状态（每30秒检查一次）
  static unsigned long lastWiFiCheck = 0;
  if (millis() - lastWiFiCheck >= 30000) {
    bool currentWiFiStatus = isWiFiConnected();
    
    if (!currentWiFiStatus) {
      Serial.println("WiFi disconnected, attempting to reconnect...");
      bool reconnected = scanAndConnectToWiFi();
      
      if (reconnected) {
        Serial.println("WiFi reconnected successfully");
        epdManager.setWiFiConnected(true);
        // 重新初始化NTP
        initNTP();
      } else {
        Serial.println("WiFi reconnection failed");
        epdManager.setWiFiConnected(false);
      }
    }
    
    lastWiFiCheck = millis();
  }
  
  // 检查是否需要定期更新EPD内容
  if (epdManager.shouldUpdate()) {
    epdManager.forceUpdate();
  }
  
  delay(1000);
}
