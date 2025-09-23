#ifndef CLOCK_H
#define CLOCK_H

#include <Arduino.h>
#include <WiFi.h>

/**
 * @file clock.h
 * @brief 时钟模块头文件
 * @details 提供NTP时间同步、时间获取和格式化功能
 * @author WeCalendar Project
 * @version 2.0
 */

/**
 * @struct DateTimeInfo
 * @brief 日期时间信息结构体
 * @details 包含完整的日期时间信息，用于统一的时间数据传递
 */
struct DateTimeInfo {
  int year;      ///< 年份 (如: 2024)
  int month;     ///< 月份 (1-12)
  int day;       ///< 日期 (1-31)
  int hours;     ///< 小时 (0-23)
  int minutes;   ///< 分钟 (0-59)
  int seconds;   ///< 秒数 (0-59)
  int days;      ///< 从1970年1月1日开始的天数
  int weekday;   ///< 星期几 (0=周日, 1=周一, ..., 6=周六)
};

// ==================== 函数声明 ====================

/**
 * @brief 初始化NTP时间同步服务
 * @details 配置NTP服务器和时区，需要WiFi连接
 */
void initNTP();

/**
 * @brief 从NTP服务器同步时间
 * @return true 同步成功，false 同步失败
 * @details 带重试机制的时间同步函数
 */
bool setTimeFromNTP();

/**
 * @brief 获取当前Unix时间戳
 * @return Unix时间戳，失败时返回0
 */
unsigned long getCurrentTime();

/**
 * @brief 获取详细的日期时间信息
 * @param dateTime 输出的日期时间结构体
 */
void getCurrentDateTime(DateTimeInfo& dateTime);

/**
 * @brief 获取中文星期表示
 * @param weekday 星期数字 (0-6)
 * @return 中文星期字符串
 */
String getChineseWeekday(int weekday);

#endif