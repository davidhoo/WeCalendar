#include "clock.h"
#include <WiFi.h>
#include <NTPClient.h>
#include <WiFiUdp.h>

// NTP客户端配置
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "pool.ntp.org", 8*3600, 30*60*1000); // UTC+8时区，每30分钟更新一次

// RTC对象
RTC_DS1307 rtc;

// 初始化RTC
void initRTC() {
  Wire.begin();
  
  if (!rtc.begin()) {
    Serial.println("Couldn't find RTC");
    while (1);
  }
  
  // 检查RTC是否运行
  if (!rtc.isrunning()) {
    Serial.println("RTC is NOT running!");
  }
}

// 从NTP获取时间并设置RTC
void setTimeFromNTP() {
  Serial.println("Getting time from NTP...");
  
  timeClient.begin();
  timeClient.update();
  
  unsigned long epochTime = timeClient.getEpochTime();
  Serial.print("NTP time: ");
  Serial.println(epochTime);
  
  // 将时间设置到RTC
  rtc.adjust(DateTime(epochTime));
  Serial.println("RTC time updated!");
}

// 同步时间与NTP（用于定期同步）
void syncTimeWithNTP() {
  timeClient.update();
  
  unsigned long epochTime = timeClient.getEpochTime();
  Serial.print("NTP time: ");
  Serial.println(epochTime);
  
  // 将时间设置到RTC
  rtc.adjust(DateTime(epochTime));
  Serial.println("RTC time updated!");
}

// 打印时间
void printTime() {
  DateTime now = rtc.now();
  
  Serial.print("RTC Time: ");
  Serial.print(now.year(), DEC);
  Serial.print('/');
  Serial.print(now.month(), DEC);
  Serial.print('/');
  Serial.print(now.day(), DEC);
  Serial.print(" ");
  Serial.print(now.hour(), DEC);
  Serial.print(':');
  Serial.print(now.minute(), DEC);
  Serial.print(':');
  Serial.print(now.second(), DEC);
  Serial.println();
}

// 获取RTC对象的引用
RTC_DS1307& getRTC() {
  return rtc;
}