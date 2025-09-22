#include <Arduino.h>
#include <WiFi.h>
#include "clock.h"
#include "wifi_handler.h"
#include "epd_driver.h"
#include "weather_handler.h"
#include "poem_handler.h"
#include "weibo_handler.h"

// 记录上次更新时间
unsigned long lastUpdateTime = 0;
// 更新间隔（10分钟）
const unsigned long updateInterval = 10 * 60 * 1000;
// 显示模式标志（true显示诗文，false显示微博）
bool displayMode = false;
// 更新时间和天气信息的函数
void updateDateTimeAndWeather() {
  // 检查WiFi连接状态
  if (isWiFiConnected()) {
    // 1. 通过NTP获取时间
    setTimeFromNTP();
    
    // 2. 获取天气信息
    WeatherInfo weatherInfo;
    bool weatherSuccess = fetchWeatherData(weatherInfo);
    
    // 如果获取天气数据失败，使用默认值
    if (!weatherSuccess) {
      Serial.println("Failed to fetch weather data, using default values");
      weatherInfo.weather = "未知";
      weatherInfo.temperature = "--";
      weatherInfo.winddirection = "未知";
      weatherInfo.windpower = "--";
      weatherInfo.humidity = "--";
    }
    
    // 3. 根据显示模式获取诗词或微博信息
    PoemInfo poemInfo;
    WeiboInfo weiboInfo;
    bool contentSuccess = false;
    
    if (displayMode) {
      // 获取诗词信息
      contentSuccess = fetchPoemData(poemInfo);
      
      // 如果获取诗词数据失败，使用默认值
      if (!contentSuccess) {
        Serial.println("Failed to fetch poem data, using default values");
        poemInfo.content = "未能获取到诗词数据";
        poemInfo.origin = "未知";
        poemInfo.author = "未知";
        poemInfo.category = "未知";
      }
    } else {
      // 获取微博信息
      contentSuccess = fetchWeiboData(weiboInfo);
      
      // 如果获取微博数据失败，使用默认值
      if (!contentSuccess) {
        Serial.println("Failed to fetch weibo data, using default values");
        weiboInfo.content = "未能获取到微博热门内容";
      }
    }
    
    // 4. 更新在屏幕上
    if (displayMode) {
      displayScreen(weatherInfo, poemInfo);
    } else {
      displayScreenWithWeibo(weatherInfo, weiboInfo);
    }
    
    // 5. 切换显示模式
    displayMode = !displayMode;
  } else {
    Serial.println("WiFi not connected, skipping update");
  }
}

void setup() {
  Serial.begin(115200);
  
  // 初始化墨水屏
  initEPD();
  
  // 扫描并连接WiFi
  if (scanAndConnectToWiFi()) {
    // 初始化NTP
    initNTP();
    
    // WiFi连接成功后执行完整更新流程：
    // 1. 通过NTP获取时间
    // 2. 获取天气信息
    // 3. 更新在屏幕上
    updateDateTimeAndWeather();
    
    lastUpdateTime = millis();
  } else {
    Serial.println("Failed to connect to WiFi");
    // 即使WiFi连接失败，也显示初始屏幕内容
    // 使用默认天气信息
    WeatherInfo defaultWeather;
    defaultWeather.weather = "未知";
    defaultWeather.temperature = "--";
    defaultWeather.winddirection = "未知";
    defaultWeather.windpower = "--";
    defaultWeather.humidity = "--";
    
    // 根据显示模式使用默认诗词或微博信息
    if (displayMode) {
      // 使用默认诗词信息
      PoemInfo defaultPoem;
      defaultPoem.content = "未能获取到诗词数据";
      defaultPoem.origin = "未知";
      defaultPoem.author = "未知";
      defaultPoem.category = "未知";
      displayScreen(defaultWeather, defaultPoem);
    } else {
      // 使用默认微博信息
      WeiboInfo defaultWeibo;
      defaultWeibo.content = "未能获取到微博热门内容";
      displayScreenWithWeibo(defaultWeather, defaultWeibo);
    }
    
    // 切换显示模式
    displayMode = !displayMode;
  }
}

void loop() {
  // 确保wifi正常的情况下，每10分钟重复执行更新流程
  if (millis() - lastUpdateTime >= updateInterval) {
    updateDateTimeAndWeather();
    lastUpdateTime = millis();
  }
  
  delay(1000);
}
