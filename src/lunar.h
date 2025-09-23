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

// 函数声明
LunarDate solarToLunar(int solarYear, int solarMonth, int solarDay);
String getLunarDateString(int solarYear, int solarMonth, int solarDay);
String getGanZhiDateString(int solarYear, int solarMonth, int solarDay);

// 天干文本数组
extern const char* TIANGAN_TEXT[10];

// 地支文本数组
extern const char* DIZHI_TEXT[12];

// 生肖文本数组
extern const char* SHENGXIAO_TEXT[12];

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