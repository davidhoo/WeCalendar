#ifndef CLOCK_H
#define CLOCK_H

#include <Arduino.h>
#include <WiFi.h>

// 函数声明
void initNTP();
void setTimeFromNTP();
unsigned long getCurrentTime();

#endif