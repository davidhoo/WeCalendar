#ifndef EPD_DRIVER_H
#define EPD_DRIVER_H

#include <Arduino.h>
#include <GxEPD2_BW.h>
#include <GxEPD2_3C.h>
#include <U8g2_for_Adafruit_GFX.h>
#include "weather_handler.h"
#include "poem_handler.h"
#include "weibo_handler.h"

// 墨水屏引脚定义
#define EPD_CS     5
#define EPD_DC     16
#define EPD_RST    17
#define EPD_BUSY   4

// 创建GxEPD2驱动对象 (400x300)
extern GxEPD2_3C<GxEPD2_420c_Z96, GxEPD2_420c_Z96::HEIGHT> epd;

// U8G2字体对象
extern U8G2_FOR_ADAFRUIT_GFX u8g2Fonts;
// 函数声明
void initEPD();
void displayScreen(const WeatherInfo& weatherInfo, const PoemInfo& poemInfo);
void displayScreenWithWeibo(const WeatherInfo& weatherInfo, const WeiboInfo& weiboInfo);
void displayWeatherInfo(const WeatherInfo& weatherInfo);

// 统一的文本换行处理函数
String formatTextWithLineBreaks(const String& text, int maxCharsPerLine);

#endif