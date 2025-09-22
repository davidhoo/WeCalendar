#ifndef LUNAR_H
#define LUNAR_H

#include <Arduino.h>

// Years 2025..2100
static const uint8_t LUNAR_TABLE_BYTES[76][5] = {
    { 1, 29, 0xA5, 0x06, 6 }, // 2025
    { 2, 17, 0x4A, 0x06, 0 }, // 2026
    { 2, 6, 0x96, 0x0C, 0 }, // 2027
    { 1, 26, 0x97, 0x04, 5 }, // 2028
    { 2, 13, 0x56, 0x01, 0 }, // 2029
    { 2, 3, 0xB5, 0x0A, 0 }, // 2030
    { 1, 23, 0xD6, 0x02, 3 }, // 2031
    { 2, 11, 0xD2, 0x06, 0 }, // 2032
    { 1, 31, 0xA5, 0x0E, 12 }, // 2033
    { 2, 19, 0xA5, 0x06, 0 }, // 2034
    { 2, 8, 0x4B, 0x06, 0 }, // 2035
    { 1, 28, 0x4B, 0x02, 6 }, // 2036
    { 2, 15, 0x97, 0x04, 0 }, // 2037
    { 2, 4, 0x57, 0x09, 0 }, // 2038
    { 1, 24, 0x5B, 0x05, 5 }, // 2039
    { 2, 12, 0x5A, 0x03, 0 }, // 2040
    { 2, 1, 0xD4, 0x06, 0 }, // 2041
    { 1, 22, 0x52, 0x03, 2 }, // 2042
    { 2, 10, 0x25, 0x0B, 0 }, // 2043
    { 1, 30, 0x25, 0x05, 7 }, // 2044
    { 2, 17, 0x4B, 0x02, 0 }, // 2045
    { 2, 6, 0xAB, 0x04, 0 }, // 2046
    { 1, 26, 0xAD, 0x04, 5 }, // 2047
    { 2, 14, 0x6D, 0x01, 0 }, // 2048
    { 2, 2, 0x6A, 0x0B, 0 }, // 2049
    { 1, 23, 0xAA, 0x05, 3 }, // 2050
    { 2, 11, 0x92, 0x05, 0 }, // 2051
    { 2, 1, 0x25, 0x0D, 9 }, // 2052
    { 2, 19, 0x25, 0x05, 0 }, // 2053
    { 2, 8, 0x4D, 0x0A, 0 }, // 2054
    { 1, 28, 0x56, 0x02, 6 }, // 2055
    { 2, 15, 0xAE, 0x04, 0 }, // 2056
    { 2, 4, 0xAD, 0x0A, 0 }, // 2057
    { 1, 24, 0xD5, 0x06, 4 }, // 2058
    { 2, 12, 0xAA, 0x06, 0 }, // 2059
    { 2, 2, 0x92, 0x0E, 0 }, // 2060
    { 1, 21, 0x93, 0x06, 3 }, // 2061
    { 2, 9, 0x26, 0x0D, 0 }, // 2062
    { 1, 29, 0x2B, 0x05, 7 }, // 2063
    { 2, 17, 0x57, 0x02, 0 }, // 2064
    { 2, 5, 0xB6, 0x04, 0 }, // 2065
    { 1, 26, 0x5A, 0x05, 5 }, // 2066
    { 2, 14, 0xD5, 0x02, 0 }, // 2067
    { 2, 3, 0xCA, 0x06, 0 }, // 2068
    { 1, 23, 0x4A, 0x07, 4 }, // 2069
    { 2, 11, 0x95, 0x06, 0 }, // 2070
    { 1, 31, 0x2B, 0x05, 9 }, // 2071
    { 2, 19, 0x2B, 0x05, 0 }, // 2072
    { 2, 7, 0x5B, 0x0A, 0 }, // 2073
    { 1, 27, 0xAD, 0x02, 6 }, // 2074
    { 2, 15, 0x6A, 0x05, 0 }, // 2075
    { 2, 5, 0x55, 0x0B, 0 }, // 2076
    { 1, 24, 0xA5, 0x03, 4 }, // 2077
    { 2, 12, 0x4A, 0x03, 0 }, // 2078
    { 2, 2, 0x95, 0x0A, 0 }, // 2079
    { 1, 22, 0x95, 0x04, 3 }, // 2080
    { 2, 9, 0x2D, 0x09, 0 }, // 2081
    { 1, 29, 0x4E, 0x01, 7 }, // 2082
    { 2, 17, 0xAD, 0x02, 0 }, // 2083
    { 2, 6, 0x6A, 0x05, 0 }, // 2084
    { 1, 26, 0xB2, 0x05, 5 }, // 2085
    { 2, 14, 0xA5, 0x05, 0 }, // 2086
    { 2, 3, 0x4A, 0x0D, 0 }, // 2087
    { 1, 24, 0x4A, 0x06, 4 }, // 2088
    { 2, 10, 0x16, 0x0D, 0 }, // 2089
    { 1, 30, 0x2E, 0x09, 9 }, // 2090
    { 2, 18, 0x56, 0x01, 0 }, // 2091
    { 2, 7, 0xB6, 0x0A, 0 }, // 2092
    { 1, 27, 0xD6, 0x02, 6 }, // 2093
    { 2, 15, 0xD4, 0x06, 0 }, // 2094
    { 2, 5, 0xA5, 0x0E, 0 }, // 2095
    { 1, 25, 0x25, 0x07, 4 }, // 2096
    { 2, 12, 0x8B, 0x06, 0 }, // 2097
    { 2, 1, 0x17, 0x05, 0 }, // 2098
    { 1, 21, 0x9B, 0x04, 2 }, // 2099
    { 2, 9, 0x57, 0x09, 0 }, // 2100
};
static const int LUNAR_TABLE_START_YEAR = 2025;
static const int LUNAR_TABLE_END_YEAR = 2100;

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

// 节气文本数组
extern const char* JIEQI_TEXT[24];

// 天干文本数组
extern const char* TIANGAN_TEXT[10];

// 地支文本数组
extern const char* DIZHI_TEXT[12];

// 生肖文本数组
extern const char* SHENGXIAO_TEXT[12];

// 根据当前公历月份计算每日的农历
void getLunarMonthDays(int year, int month, int* result);

// 计算节气在本年的日期
void getJieQiDates(int year, int* jqList);

// 计算天干
int getTianGan(int year);

// 计算地支（与生肖同）
int getDiZhi(int year);

// 计算从1983年12月1日到指定日期的天数差
int daysSinceBaseDate(int year, int month, int day);

#endif