#ifndef LUNAR_H
#define LUNAR_H

#include <Arduino.h>


// 农历信息结构体
struct LunarDate {
  int year;
  int month;
  int day;
  bool isLeap;  // 是否为闰月
};

// 农历信息结构体（包含更多详细信息）
struct LunarInfo {
  LunarDate date;           // 农历日期
  String lunarDateString;   // 农历日期字符串
  String ganzhiDateString;  // 天干地支日期字符串
  String weekdayString;     // 星期字符串
};

// 函数声明
LunarDate solarToLunar(int solarYear, int solarMonth, int solarDay);
String getLunarDateString(int solarYear, int solarMonth, int solarDay);
String getGanZhiDateString(int solarYear, int solarMonth, int solarDay);

// 天干文本数组 - 统一使用，从甲开始
extern const char* TIANGAN_TEXT[10];

// 地支文本数组 - 统一使用，从子开始
extern const char* DIZHI_TEXT[12];

// 生肖文本数组 - 对应地支顺序
extern const char* SHENGXIAO_TEXT[12];

// 农历月份对应的地支索引偏移
extern const int LUNAR_MONTH_DIZHI_OFFSET;

// 根据当前公历月份计算每日的农历
void getLunarMonthDays(int year, int month, int* result);

// 计算天干
int getTianGan(int year);

// 计算地支（与生肖同）
int getDiZhi(int year);

// 计算从1983年12月1日到指定日期的天数差
int daysSinceBaseDate(int year, int month, int day);

// 判断是否为闰年
bool isLeapYear(int year);

#endif