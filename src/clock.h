#ifndef CLOCK_H
#define CLOCK_H

#include <Arduino.h>
#include <Wire.h>
#include <RTClib.h>

// 函数声明
void initRTC();
void setTimeFromNTP();
void syncTimeWithNTP();
void printTime();

// 获取RTC对象的引用
RTC_DS1307& getRTC();

#endif