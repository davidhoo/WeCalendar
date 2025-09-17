#include "epd_driver.h"
#include "clock.h"
#include <Adafruit_GFX.h>
#include <Adafruit_EPD.h>
#include <RTClib.h>

// 创建SSD1619A驱动对象 (400x300)
Adafruit_SSD1619 epd(400, 300, EPD_DC, EPD_RST, EPD_CS, EPD_BUSY);

// 初始化墨水屏
void initEPD() {
  Serial.println("Initializing EPD...");
  
  // 初始化SPI
  SPI.begin(EPD_SCL, -1, EPD_SDI, EPD_CS);
  
  // 初始化EPD
  epd.begin();
  
  // 清屏
  epd.clearBuffer();
  epd.display();
  
  Serial.println("EPD initialized!");
}

// 显示日期和时间
void displayDateTime() {
  // 获取RTC对象
  RTC_DS1307& rtc = getRTC();
  DateTime now = rtc.now();
  
  // 清除缓冲区
  epd.clearBuffer();
  
  // 设置文本大小和颜色
  epd.setTextSize(2);
  epd.setTextColor(EPD_BLACK);
  
  // 格式化日期字符串 (yyyy.mm.dd)
  char dateStr[11];
  sprintf(dateStr, "%04d.%02d.%02d", now.year(), now.month(), now.day());
  
  // 显示日期 (左对齐)
  epd.setCursor(0, 0);
  epd.print(dateStr);
  
  // 格式化时间字符串 (hh:mm)
  char timeStr[6];
  sprintf(timeStr, "%02d:%02d", now.hour(), now.minute());
  
  // 计算时间字符串的宽度以实现右对齐
  int16_t x1, y1;
  uint16_t w, h;
  epd.getTextBounds(timeStr, 0, 0, &x1, &y1, &w, &h);
  
  // 显示时间 (右对齐)
  epd.setCursor(epd.width() - w, 0);
  epd.print(timeStr);
  
  // 在第二行画一条横线
  epd.drawLine(0, 30, epd.width(), 30, EPD_BLACK);
  
  // 显示到屏幕
  epd.display();
}