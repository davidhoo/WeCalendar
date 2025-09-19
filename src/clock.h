#ifndef CLOCK_H
#define CLOCK_H

#include <Arduino.h>
#include <WiFi.h>

// 时间结构体
struct DateTimeInfo {
  int year;
  int month;
  int day;
  int hours;
  int minutes;
  int seconds;
  int days;   // 从1970年1月1日开始的天数
  int weekday; // 星期几 (0=Sunday, 1=Monday, ..., 6=Saturday)
};

// 函数声明
void initNTP();
void setTimeFromNTP();
unsigned long getCurrentTime();
void getCurrentDateTime(DateTimeInfo& dateTime);
String getChineseWeekday(int weekday);

#endif