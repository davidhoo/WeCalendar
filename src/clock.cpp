#include "clock.h"
#include <WiFi.h>
#include <time.h>
#include <sys/time.h>

/**
 * @brief 初始化NTP时间同步服务
 * @details 配置NTP服务器并设置时区为UTC+8（中国标准时间）
 *          使用多个NTP服务器以提高可靠性
 */
void initNTP() {
  // 检查WiFi连接状态
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Error: WiFi not connected, cannot initialize NTP");
    return;
  }
  
  // 配置NTP服务器和时区 (UTC+8 for China)
  configTime(8 * 3600, 0, "ntp.aliyun.com", "ntp1.aliyun.com", "pool.ntp.org");
  Serial.println("NTP initialized with multiple servers");
}
/**
 * @brief 从NTP服务器同步时间
 * @return true 同步成功，false 同步失败
 * @details 实现重试机制，最多尝试3次，每次超时10秒
 *          在网络不稳定的情况下提高同步成功率
 */
bool setTimeFromNTP() {
  // 检查WiFi连接状态
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Error: WiFi not connected, cannot sync NTP time");
    return false;
  }
  
  Serial.println("Getting time from NTP...");
  
  // 重试机制：最多尝试3次
  const int maxRetries = 3;
  const unsigned long timeoutMs = 10000; // 10秒超时
  
  for (int retry = 0; retry < maxRetries; retry++) {
    if (retry > 0) {
      Serial.printf("NTP sync retry %d/%d\n", retry + 1, maxRetries);
      delay(2000); // 重试前等待2秒
    }
    
    // 等待时间同步
    unsigned long startWait = millis();
    while (millis() - startWait < timeoutMs) {
      time_t now = time(nullptr);
      if (now > 1000000000) {  // 检查时间是否已同步 (大于2001年)
        struct tm* timeinfo = localtime(&now);
        if (timeinfo != nullptr) {
          Serial.printf("NTP time synced: %04d-%02d-%02d %02d:%02d:%02d\n",
                       timeinfo->tm_year + 1900, timeinfo->tm_mon + 1, timeinfo->tm_mday,
                       timeinfo->tm_hour, timeinfo->tm_min, timeinfo->tm_sec);
          return true;
        }
      }
      delay(100);
    }
    
    Serial.printf("NTP sync attempt %d timeout\n", retry + 1);
  }
  
  Serial.println("Error: NTP time sync failed after all retries");
  return false;
}
/**
 * @brief 获取当前Unix时间戳
 * @return 当前时间的Unix时间戳，如果时间无效则返回0
 * @details 验证系统时间的有效性，防止返回错误的时间戳
 */
unsigned long getCurrentTime() {
  time_t now = time(nullptr);
  
  // 验证时间是否有效
  if (now < 1000000000) {  // 小于2001年认为是无效时间
    Serial.println("Warning: System time appears to be invalid");
    return 0;
  }
  
  return now;
}

/**
 * @brief 获取详细的日期时间信息
 * @param dateTime 输出参数，包含年月日时分秒等详细信息
 * @details 使用系统标准库函数进行时间转换，提高准确性和性能
 *          包含错误处理，在时间无效时提供默认值
 */
void getCurrentDateTime(DateTimeInfo& dateTime) {
  time_t now = time(nullptr);
  
  // 检查时间是否有效
  if (now < 1000000000) {
    Serial.println("Warning: Invalid time, using default values");
    // 设置默认值
    dateTime.year = 1970;
    dateTime.month = 1;
    dateTime.day = 1;
    dateTime.hours = 0;
    dateTime.minutes = 0;
    dateTime.seconds = 0;
    dateTime.days = 0;
    dateTime.weekday = 4; // 1970年1月1日是星期四
    return;
  }
  
  // 使用系统函数转换为本地时间结构
  struct tm* timeinfo = localtime(&now);
  
  if (timeinfo == nullptr) {
    Serial.println("Error: Failed to convert time");
    return;
  }
  
  // 填充时间信息结构体
  dateTime.year = timeinfo->tm_year + 1900;  // tm_year 是从1900年开始的年数
  dateTime.month = timeinfo->tm_mon + 1;     // tm_mon 是0-11，需要加1
  dateTime.day = timeinfo->tm_mday;
  dateTime.hours = timeinfo->tm_hour;
  dateTime.minutes = timeinfo->tm_min;
  dateTime.seconds = timeinfo->tm_sec;
  dateTime.weekday = timeinfo->tm_wday;      // 0=Sunday, 1=Monday, ..., 6=Saturday
  
  // 计算从1970年1月1日开始的天数
  dateTime.days = now / 86400;  // 86400 = 24 * 60 * 60 秒/天
}

/**
 * @brief 将星期数字转换为中文星期表示
 * @param weekday 星期数字 (0=周日, 1=周一, ..., 6=周六)
 * @return 中文星期字符串
 * @details 提供边界检查，防止数组越界访问
 */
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