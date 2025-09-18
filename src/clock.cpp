#include "clock.h"
#include <WiFi.h>
#include <NTPClient.h>
#include <WiFiUdp.h>

// NTP客户端配置
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "pool.ntp.org", 8*3600, 30*60*1000); // UTC+8时区，每30分钟更新一次

// 初始化NTP
void initNTP() {
  timeClient.begin();
}

// 从NTP获取时间
void setTimeFromNTP() {
  Serial.println("Getting time from NTP...");
  
  timeClient.update();
  
  unsigned long epochTime = timeClient.getEpochTime();
  Serial.print("NTP time: ");
  Serial.println(epochTime);
  Serial.println("NTP time updated!");
}

// 同步时间与NTP（用于定期同步）
void syncTimeWithNTP() {
  timeClient.update();
  
  unsigned long epochTime = timeClient.getEpochTime();
  Serial.print("NTP time: ");
  Serial.println(epochTime);
  Serial.println("NTP time updated!");
}

// 获取当前时间（Unix时间戳）
unsigned long getCurrentTime() {
  return timeClient.getEpochTime();
}