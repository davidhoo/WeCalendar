#ifndef LUNAR_H
#define LUNAR_H

#include <Arduino.h>
#include <RTClib.h>

// 农历信息结构体
struct LunarDate {
  int year;
  int month;
  int day;
  bool isLeap;  // 是否为闰月
};

// 函数声明
LunarDate solarToLunar(int solarYear, int solarMonth, int solarDay);
String getLunarDateString(int solarYear, int solarMonth, int solarDay);
String getChineseWeekday(int weekday);
String getGanZhiDateString(int solarYear, int solarMonth, int solarDay);

#endif