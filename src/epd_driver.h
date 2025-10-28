#ifndef EPD_DRIVER_H
#define EPD_DRIVER_H

#include <Arduino.h>
#include <GxEPD2_BW.h>
#include <GxEPD2_3C.h>
#include <U8g2_for_Adafruit_GFX.h>
#include "weather_handler.h"
#include "poem_handler.h"
#include "weibo_handler.h"
#include "clock.h"
#include "lunar.h"

// 墨水屏引脚定义
#define EPD_CS     5
#define EPD_DC     16
#define EPD_RST    17
#define EPD_BUSY   4
// int SCK_Pin = 18; 
// int SDI_Pin = 23; 

// 配置常量
#define UPDATE_INTERVAL (30 * 60 * 1000)  // 30分钟更新间隔
#define RETRY_DELAY 5000                   // 重试延迟5秒
#define MAX_RETRY_COUNT 3                  // 最大重试次数

// 显示常量
#define MARGIN 10
#define BOX_MARGIN 5
#define TEXT_AREA_MARGIN 20
#define LINE_HEIGHT 12
#define LINE_SPACING 5
#define MAX_CHARS_PER_LINE 80
// 显示模式枚举
enum DisplayMode {
  DISPLAY_POEM = 0,
  DISPLAY_WEIBO = 1
};

// 错误类型枚举
enum class EPDError {
  NONE = 0,
  WIFI_DISCONNECTED,
  DATA_FETCH_FAILED,
  DISPLAY_UPDATE_FAILED,
  CACHE_INVALID
};

// 错误信息结构
struct EPDErrorInfo {
  EPDError errorCode;
  String errorMessage;
  unsigned long timestamp;
  
  EPDErrorInfo() : errorCode(EPDError::NONE), errorMessage(""), timestamp(0) {}
  EPDErrorInfo(EPDError code, const String& msg) : errorCode(code), errorMessage(msg), timestamp(millis()) {}
};

// 方框尺寸和位置结构体
struct BoxInfo {
  uint16_t x;
  uint16_t y;
  uint16_t width;
  uint16_t height;
};

// 显示缓存结构体，用于减少重复计算
struct DisplayCache {
  uint16_t screenWidth;
  uint16_t screenHeight;
  BoxInfo mainBox;
  uint16_t separatorLineY;
  bool isValid;
  
  DisplayCache() : isValid(false) {}
};

// 前向声明
extern U8G2_FOR_ADAFRUIT_GFX u8g2Fonts;

// 字体管理结构体
struct FontManager {
  const uint8_t* currentFont;
  uint16_t currentForegroundColor;
  uint16_t currentBackgroundColor;
  bool needsUpdate;
  
  FontManager() : currentFont(nullptr), currentForegroundColor(GxEPD_BLACK),
                  currentBackgroundColor(GxEPD_WHITE), needsUpdate(true) {}
  
  void setFont(const uint8_t* font) {
    if (currentFont != font) {
      currentFont = font;
      needsUpdate = true;
    }
  }
  
  void setColors(uint16_t fg, uint16_t bg) {
    if (currentForegroundColor != fg || currentBackgroundColor != bg) {
      currentForegroundColor = fg;
      currentBackgroundColor = bg;
      needsUpdate = true;
    }
  }
  
  void applyIfNeeded() {
    if (needsUpdate && currentFont != nullptr) {
      u8g2Fonts.setFont(currentFont);
      u8g2Fonts.setForegroundColor(currentForegroundColor);
      u8g2Fonts.setBackgroundColor(currentBackgroundColor);
      needsUpdate = false;
    }
  }
};

// EPD管理器类
class EPDManager {
private:
  DisplayMode currentMode;
  unsigned long lastUpdateTime;
  WeatherInfo currentWeather;
  PoemInfo currentPoem;
  WeiboInfo currentWeibo;
  DateTimeInfo currentDateTime;
  LunarInfo currentLunar;
  EPDErrorInfo lastError;  // 最后一个错误信息
  
  // 私有方法
  void initDefaultData();
  bool updateWeatherData();
  bool updateContentData();
  bool updateDateTimeData();
  bool updateLunarData();
  void toggleDisplayMode();
  void logError(EPDError errorCode, const String& message);  // 错误日志记录
  template<typename T>
  bool fetchDataWithRetry(bool (*fetchFunc)(T&), T& data, const char* dataType);

public:
  // 公共缓存访问方法
  void updateDisplayCache();  // 更新显示缓存
  DisplayCache displayCache;  // 显示缓存
  FontManager fontManager;    // 字体管理器
  
  EPDManager();
  
  // 公共接口
  bool initialize();
  void performUpdate();
  bool shouldUpdate();
  void forceUpdate();
  DisplayMode getCurrentMode() const { return currentMode; }
  
  // 数据访问方法
  const WeatherInfo& getCurrentWeather() const { return currentWeather; }
  const PoemInfo& getCurrentPoem() const { return currentPoem; }
  const WeiboInfo& getCurrentWeibo() const { return currentWeibo; }
  const DateTimeInfo& getCurrentDateTime() const { return currentDateTime; }
  const LunarInfo& getCurrentLunar() const { return currentLunar; }
  
  // 错误处理相关
  const EPDErrorInfo& getLastError() const { return lastError; }
  bool hasError() const { return lastError.errorCode != EPDError::NONE; }
  void clearError() { lastError = EPDErrorInfo(); }
  
  // WiFi状态相关
  void setWiFiConnected(bool connected);
  bool isWiFiRequired() const;
};

// 全局EPD管理器实例
extern EPDManager epdManager;

// 创建GxEPD2驱动对象 (400x300)
extern GxEPD2_3C<GxEPD2_420c_Z96, GxEPD2_420c_Z96::HEIGHT> epd;

// U8G2字体对象
extern U8G2_FOR_ADAFRUIT_GFX u8g2Fonts;


// 低级函数声明（保持向后兼容）
// 低级函数声明（保持向后兼容）
void initEPD();
void updateDisplay(); // 统一的显示函数，根据currentMode决定显示诗词还是微博
void displayWeatherInfo();
void displayDateSection();
void displayPoemInfo(const BoxInfo& boxInfo, uint16_t lineY);
void displayWeiboInfo(const BoxInfo& boxInfo, uint16_t lineY);
// 在天干地支下方绘制最大方框
BoxInfo drawMaxBoxBelowGanZhi();

// 统一的文本换行处理函数
String formatTextWithLineBreaks(const String& text, int maxCharsPerLine);

// 通用文本显示函数
void displayTextContent(const String& content, const BoxInfo& boxInfo, uint16_t startY, const String& footer = "");

#endif