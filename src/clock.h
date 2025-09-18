#ifndef CLOCK_H
#define CLOCK_H

#include <Arduino.h>
#include <WiFi.h>
#include <NTPClient.h>

// 函数声明
void initNTP();
void setTimeFromNTP();
void syncTimeWithNTP();
unsigned long getCurrentTime();

#endif