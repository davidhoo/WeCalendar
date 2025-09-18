#ifndef WEATHER_HANDLER_H
#define WEATHER_HANDLER_H

#include <Arduino.h>
#include <ArduinoJson.h>

// 天气信息结构体
struct WeatherInfo {
  String weather;        // 天气现象
  String temperature;    // 实时气温
  String winddirection;  // 风向
  String windpower;      // 风力级别
  String humidity;       // 空气湿度
};

// 函数声明
bool fetchWeatherData(WeatherInfo& weatherInfo);

#endif