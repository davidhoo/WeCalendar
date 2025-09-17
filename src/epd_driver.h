#ifndef EPD_DRIVER_H
#define EPD_DRIVER_H

#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_EPD.h>

// 墨水屏引脚定义
#define EPD_CS     5
#define EPD_DC     16
#define EPD_RST    17
#define EPD_BUSY   4
#define EPD_SDI    23
#define EPD_SCL    18

// 创建SSD1619A驱动对象
extern Adafruit_SSD1619 epd;

// 函数声明
void initEPD();
void displayDateTime();

#endif