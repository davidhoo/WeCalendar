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

// 获取当前时间（Unix时间戳）
unsigned long getCurrentTime() {
  return time(nullptr);
}

// 获取当前日期和时间信息
void getCurrentDateTime(DateTimeInfo& dateTime) {
  // 获取当前时间
  unsigned long currentTime = getCurrentTime();
  
  // 将Unix时间戳转换为日期和时间
  // 计算年、月、日、时、分、秒
  // Unix时间戳是从1970年1月1日00:00:00 UTC开始的秒数
  // 需要考虑时区偏移（UTC+8）
  unsigned long localTime = currentTime + 8*3600; // 加上8小时的时区偏移
  
  // 计算日期和时间
  dateTime.seconds = localTime % 60;
  localTime /= 60;
  dateTime.minutes = localTime % 60;
  localTime /= 60;
  dateTime.hours = localTime % 24;
  localTime /= 24;
  
  // 计算年、月、日
  // 简化算法，实际项目中需要更精确的计算
  dateTime.days = localTime; // 从1970年1月1日开始的天数
  dateTime.year = 1970;
  dateTime.month = 1;
  dateTime.day = 1;
  
  // 简化的日期计算（实际项目中需要更精确的算法）
  // 这里使用近似算法
  int days = dateTime.days;
  while (days > 365) {
    if ((dateTime.year % 4 == 0 && dateTime.year % 100 != 0) || (dateTime.year % 400 == 0)) { // 闰年
      if (days > 366) {
        days -= 366;
        dateTime.year++;
      } else {
        break;
      }
    } else {
      days -= 365;
      dateTime.year++;
    }
  }
  
  // 简化的月份计算
  int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  if ((dateTime.year % 4 == 0 && dateTime.year % 100 != 0) || (dateTime.year % 400 == 0)) { // 闰年
    daysInMonth[1] = 29;
  }
  
  while (days > 0 && dateTime.month <= 12) {
    if (days > daysInMonth[dateTime.month-1]) {
      days -= daysInMonth[dateTime.month-1];
      dateTime.month++;
    } else {
      dateTime.day = days + 1;
      days = 0;
    }
  }
  
  // 计算星期几 (0=Sunday, 1=Monday, ..., 6=Saturday)
  // 1970年1月1日是星期四，所以加4
  dateTime.weekday = (dateTime.days + 4) % 7;
}

// 获取中文星期几
String getChineseWeekday(int weekday) {
  const char* weekdays[] = {
    "周日", "周一", "周二", "周三", "周四", "周五", "周六"
  };
  
  if (weekday >= 0 && weekday <= 6) {
    return String(weekdays[weekday]);
  } else {
    return "未知";
  }
}