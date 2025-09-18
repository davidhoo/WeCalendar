#include "clock.h"
#include <WiFi.h>

// 初始化NTP
void initNTP() {
  // 配置NTP服务器和时区
  configTime(8 * 3600, 0, "ntp.aliyun.com", "ntp1.aliyun.com", "ntp2.aliyun.com");
  Serial.println("NTP initialized with Aliyun servers");
}

// 从NTP获取时间
void setTimeFromNTP() {
  Serial.println("Getting time from NTP...");
  
  // 等待时间同步
  unsigned long startWait = millis();
  while (millis() - startWait < 5000) {  // 等待最多5秒
    time_t now = time(nullptr);
    if (now > 1000000000) {  // 检查时间是否已同步
      Serial.print("NTP time: ");
      Serial.println(now);
      Serial.println("NTP time updated!");
      return;
    }
    delay(100);
  }
  
  Serial.println("NTP time update timeout");
}

// 同步时间与NTP（用于定期同步）
void syncTimeWithNTP() {
  setTimeFromNTP();
}

// 获取当前时间（Unix时间戳）
unsigned long getCurrentTime() {
  return time(nullptr);
}