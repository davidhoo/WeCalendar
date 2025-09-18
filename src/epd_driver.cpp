#include "epd_driver.h"
#include "clock.h"
#include "lunar.h"
#include <RTClib.h>
#include <U8g2_for_Adafruit_GFX.h>

// 创建GxEPD2驱动对象 (400x300)
GxEPD2_3C<GxEPD2_420c_Z96, GxEPD2_420c_Z96::HEIGHT> epd(GxEPD2_420c_Z96(EPD_CS, EPD_DC, EPD_RST, EPD_BUSY));

// 创建U8G2字体对象
U8G2_FOR_ADAFRUIT_GFX u8g2Fonts;

// 初始化墨水屏
void initEPD() {
  Serial.println("Initializing EPD...");
  
  // 初始化EPD
  epd.init(115200, true, 2, false); // USE THIS for Waveshare boards with "clever" reset circuit, 2ms reset pulse
  
  // 设置旋转和镜像
  // epd.setRotation(2); // 旋转180度
  epd.mirror(true); // 使用镜像
  
  // 初始化并设置U8G2字体
  u8g2Fonts.begin(epd);
  u8g2Fonts.setFont(u8g2_font_lubB14_tn);
  
  // 清屏
  epd.setFullWindow();
  epd.firstPage();
  do
  {
    epd.fillScreen(GxEPD_WHITE);
  }
  while (epd.nextPage());
  
  Serial.println("EPD initialized!");
}

// 显示日期和时间
void displayDateTime() {
  // 获取RTC对象
  RTC_DS1307& rtc = getRTC();
  DateTime now = rtc.now();
  
  // 格式化日期字符串 (yyyy.mm.dd)
  char dateStr[11];
  sprintf(dateStr, "%04d.%02d.%02d", now.year(), now.month(), now.day());
  
  // 格式化时间字符串 (hh:mm)
  char timeStr[6];
  sprintf(timeStr, "%02d:%02d", now.hour(), now.minute());
  
  // 定义边距
  const uint16_t MARGIN = 10;
  
  // 显示到屏幕
  epd.setFullWindow();
  epd.firstPage();
  do
  {
    epd.fillScreen(GxEPD_WHITE);
    u8g2Fonts.setForegroundColor(GxEPD_BLACK);
    u8g2Fonts.setBackgroundColor(GxEPD_WHITE);
    
    // 显示日期 (左对齐，带边距)
    u8g2Fonts.setCursor(MARGIN, 30);
    u8g2Fonts.print(dateStr);
    
    // 显示时间 (右对齐，带边距)
    int16_t x1, y1;
    uint16_t w, h;
    w = u8g2Fonts.getUTF8Width(timeStr);
    u8g2Fonts.setCursor(epd.width() - w - MARGIN, 30);
    u8g2Fonts.print(timeStr);
    
    // 在第二行画一条横线 (带左右边距)
    epd.drawLine(MARGIN, 40, epd.width() - MARGIN, 40, GxEPD_BLACK);
    
    // 在横线下方显示农历信息
    // 使用u8g2内置的中文字体
    u8g2Fonts.setFont(u8g2_font_wqy12_t_gb2312);
    u8g2Fonts.setForegroundColor(GxEPD_BLACK);
    u8g2Fonts.setBackgroundColor(GxEPD_WHITE);
    
    // 获取农历日期字符串
    String lunarDate = getChineseWeekday(now.dayOfTheWeek()) + " 农历 " + getLunarDateString(now.year(), now.month(), now.day());
    
    // 左对齐显示农历信息
    uint16_t lunarWidth = u8g2Fonts.getUTF8Width(lunarDate.c_str());
    uint16_t lunarX = MARGIN;  // 使用与日期相同的左边距
    
    // 设置光标位置并显示农历信息
    u8g2Fonts.setCursor(lunarX, 60);
    u8g2Fonts.print(lunarDate);
    
    // 获取天干地支日期字符串
    String ganzhiDate = getGanZhiDateString(now.year(), now.month(), now.day());
    
    // 在农历信息下方显示天干地支信息
    u8g2Fonts.setCursor(lunarX, 80);
    u8g2Fonts.print(ganzhiDate);
    
    // 恢复默认字体
    u8g2Fonts.setFont(u8g2_font_lubB14_tn);
  }
  while (epd.nextPage());
  
  // 进入休眠模式以节省电量
  epd.hibernate();
}