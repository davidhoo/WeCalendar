#include "epd_driver.h"
#include "clock.h"
#include "lunar.h"
#include "weather_handler.h"
#include "poem_handler.h"
#include <U8g2_for_Adafruit_GFX.h>

// 创建GxEPD2驱动对象 (400x300)
GxEPD2_3C<GxEPD2_420c_Z96, GxEPD2_420c_Z96::HEIGHT> epd(GxEPD2_420c_Z96(EPD_CS, EPD_DC, EPD_RST, EPD_BUSY));

// 创建U8G2字体对象
U8G2_FOR_ADAFRUIT_GFX u8g2Fonts;

// 全局EPD管理器实例
EPDManager epdManager;
// EPDManager类实现
EPDManager::EPDManager() : currentMode(DISPLAY_POEM), lastUpdateTime(0) {
  initDefaultData();
}

// WiFi状态管理
static bool wifiConnected = false;

void EPDManager::setWiFiConnected(bool connected) {
  wifiConnected = connected;
  if (connected) {
    Serial.println("EPDManager: WiFi connected");
  } else {
    Serial.println("EPDManager: WiFi disconnected");
  }
}

bool EPDManager::isWiFiRequired() const {
  return true; // EPD需要WiFi来获取数据
}

void EPDManager::initDefaultData() {
  // 默认天气信息
  currentWeather.weather = "未知";
  currentWeather.temperature = "--";
  currentWeather.winddirection = "未知";
  currentWeather.windpower = "--";
  currentWeather.humidity = "--";
  
  // 默认诗词信息
  currentPoem.content = "未能获取到诗词数据";
  currentPoem.origin = "未知";
  currentPoem.author = "未知";
  currentPoem.category = "未知";
  
  // 默认微博信息
  currentWeibo.content = "未能获取到微博热门内容";
  
  // 默认日期时间信息
  currentDateTime.year = 2024;
  currentDateTime.month = 1;
  currentDateTime.day = 1;
  currentDateTime.hours = 0;
  currentDateTime.minutes = 0;
  currentDateTime.seconds = 0;
  currentDateTime.days = 0;
  currentDateTime.weekday = 1;
  
  // 默认农历信息
  currentLunar.date.year = 2023;
  currentLunar.date.month = 12;
  currentLunar.date.day = 1;
  currentLunar.date.isLeap = false;
  currentLunar.lunarDateString = "农历腊月初一";
  currentLunar.ganzhiDateString = "癸卯年";
  currentLunar.weekdayString = "周一";
}

void EPDManager::logError(EPDError errorCode, const String& message) {
  lastError = EPDErrorInfo(errorCode, message);
  Serial.printf("[EPD ERROR] Code: %d, Message: %s, Time: %lu\n",
                (int)errorCode, message.c_str(), lastError.timestamp);
}

template<typename T>
bool EPDManager::fetchDataWithRetry(bool (*fetchFunc)(T&), T& data, const char* dataType) {
  for (int retry = 0; retry < MAX_RETRY_COUNT; retry++) {
    if (fetchFunc(data)) {
      Serial.printf("%s data fetched successfully\n", dataType);
      return true;
    }
    
    Serial.printf("Failed to fetch %s data, retry %d/%d\n", dataType, retry + 1, MAX_RETRY_COUNT);
    if (retry < MAX_RETRY_COUNT - 1) {
      delay(RETRY_DELAY);
    }
  }
  
  Serial.printf("Failed to fetch %s data after %d retries\n", dataType, MAX_RETRY_COUNT);
  return false;
}

bool EPDManager::updateWeatherData() {
  if (!wifiConnected) {
    logError(EPDError::WIFI_DISCONNECTED, "WiFi not connected, cannot update weather");
    return false;
  }
  
  // 创建临时变量存储新数据
  WeatherInfo newWeather;
  
  // 只有成功获取到数据才更新原有数据
  if (fetchDataWithRetry(fetchWeatherData, newWeather, "weather")) {
    currentWeather = newWeather;
    clearError();  // 清除之前的错误
    return true;
  }
  
  logError(EPDError::DATA_FETCH_FAILED, "Failed to fetch weather data after retries");
  return false;
}

bool EPDManager::updateContentData() {
  if (!wifiConnected) {
    logError(EPDError::WIFI_DISCONNECTED, "WiFi not connected, cannot update content");
    return false;
  }
  
  if (currentMode == DISPLAY_POEM) {
    // 创建临时变量存储新数据
    PoemInfo newPoem;
    
    // 只有成功获取到数据才更新原有数据
    if (fetchDataWithRetry(fetchPoemData, newPoem, "poem")) {
      currentPoem = newPoem;
      clearError();  // 清除之前的错误
      return true;
    }
    logError(EPDError::DATA_FETCH_FAILED, "Failed to fetch poem data after retries");
  } else {
    // 创建临时变量存储新数据
    WeiboInfo newWeibo;
    
    // 只有成功获取到数据才更新原有数据
    if (fetchDataWithRetry(fetchWeiboData, newWeibo, "weibo")) {
      currentWeibo = newWeibo;
      clearError();  // 清除之前的错误
      return true;
    }
    logError(EPDError::DATA_FETCH_FAILED, "Failed to fetch weibo data after retries");
  }
  
  return false;
}

bool EPDManager::updateDateTimeData() {
  // 日期时间数据不需要网络连接，直接从系统获取
  DateTimeInfo newDateTime;
  ::getCurrentDateTime(newDateTime);
  
  // 只有成功获取到有效数据才更新
  if (newDateTime.year > 2000) {  // 简单验证数据有效性
    currentDateTime = newDateTime;
    Serial.println("DateTime data updated successfully");
    return true;
  }
  
  Serial.println("Failed to get valid DateTime data");
  return false;
}

bool EPDManager::updateLunarData() {
  // 农历数据基于日期时间数据，不需要网络连接
  if (currentDateTime.year < 2000) {
    Serial.println("Cannot update lunar data: invalid DateTime data");
    return false;
  }
  
  LunarInfo newLunar;
  newLunar.date = solarToLunar(currentDateTime.year, currentDateTime.month, currentDateTime.day);
  newLunar.lunarDateString = getChineseWeekday(currentDateTime.weekday) + " 农历 " +
                             getLunarDateString(currentDateTime.year, currentDateTime.month, currentDateTime.day);
  newLunar.ganzhiDateString = getGanZhiDateString(currentDateTime.year, currentDateTime.month, currentDateTime.day);
  newLunar.weekdayString = getChineseWeekday(currentDateTime.weekday);
  
  // 更新农历数据
  currentLunar = newLunar;
  Serial.println("Lunar data updated successfully");
  return true;
}

void EPDManager::updateDisplayCache() {
  if (!displayCache.isValid) {
    displayCache.screenWidth = epd.width();
    displayCache.screenHeight = epd.height();
    
    // 计算主方框信息（只需计算一次）
    displayCache.mainBox.x = BOX_MARGIN;
    displayCache.mainBox.y = 90;  // 在天干地支信息下方留一些空间
    displayCache.mainBox.width = displayCache.screenWidth - 2 * BOX_MARGIN;
    displayCache.mainBox.height = displayCache.screenHeight - displayCache.mainBox.y - BOX_MARGIN;
    
    // 计算分隔线Y坐标
    displayCache.separatorLineY = displayCache.mainBox.y + 92 + 20 + 10;  // 字体高度 + 边距 + 线距
    
    displayCache.isValid = true;
    Serial.println("Display cache updated");
  }
}

void EPDManager::toggleDisplayMode() {
  currentMode = (currentMode == DISPLAY_POEM) ? DISPLAY_WEIBO : DISPLAY_POEM;
  Serial.printf("Display mode switched to: %s\n",
                currentMode == DISPLAY_POEM ? "poem" : "weibo");
}

bool EPDManager::initialize() {
  Serial.println("Initializing EPD Manager...");
  
  // 初始化墨水屏硬件
  initEPD();
  
  // 不再显示默认内容，等待数据准备完成后再显示
  // ::updateDisplay();
  // toggleDisplayMode();
  
  Serial.println("EPD Manager initialized");
  return true;
}
void EPDManager::performUpdate() {
  Serial.println("Starting EPD update...");
  
  // 检查WiFi连接
  if (!wifiConnected) {
    Serial.println("WiFi not connected, skipping data update");
    // 仍然更新显示（使用缓存数据）
    ::updateDisplay();
    toggleDisplayMode();
    return;
  }
  
  // 1. 更新时间
  setTimeFromNTP();
  
  // 2. 更新日期时间数据
  if (!updateDateTimeData()) {
    Serial.println("Using previous/default DateTime data");
  }
  
  // 3. 更新农历数据
  if (!updateLunarData()) {
    Serial.println("Using previous/default Lunar data");
  }
  
  // 4. 更新天气数据
  if (!updateWeatherData()) {
    Serial.println("Using previous/default weather data");
  }
  
  // 5. 更新内容数据
  if (!updateContentData()) {
    Serial.println("Using previous/default content data");
  }
  
  // 4. 更新显示
  ::updateDisplay();
  
  // 5. 切换显示模式
  toggleDisplayMode();
  
  Serial.println("EPD update completed");
}

bool EPDManager::shouldUpdate() {
  return (millis() - lastUpdateTime >= UPDATE_INTERVAL);
}

void EPDManager::forceUpdate() {
  performUpdate();
  lastUpdateTime = millis();
}

// 初始化墨水屏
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
  
  Serial.println("EPD initialized!");
}
// 显示天气信息
void displayWeatherInfo() {
  const WeatherInfo& weatherInfo = epdManager.getCurrentWeather();
  
  // 使用字体管理器优化字体切换
  epdManager.fontManager.setFont(u8g2_font_wqy12_t_gb2312);
  epdManager.fontManager.setColors(GxEPD_BLACK, GxEPD_WHITE);
  epdManager.fontManager.applyIfNeeded();
  
  // 使用字符数组避免String对象创建
  char line1[64];
  char line2[64];
  
  // 格式化第一行天气信息: 温度 湿度
  snprintf(line1, sizeof(line1), "温度%s℃ 湿度%s%%",
           weatherInfo.temperature.c_str(), weatherInfo.humidity.c_str());
  
  // 格式化第二行天气信息: 天气现象 风向 风力
  snprintf(line2, sizeof(line2), "%s %s风 %s级",
           weatherInfo.weather.c_str(), weatherInfo.winddirection.c_str(), weatherInfo.windpower.c_str());
  
  // 计算文本宽度以实现右对齐
  uint16_t line1Width = u8g2Fonts.getUTF8Width(line1);
  uint16_t line2Width = u8g2Fonts.getUTF8Width(line2);
  
  // 计算右对齐的X坐标
  uint16_t line1X = epd.width() - line1Width - MARGIN;
  uint16_t line2X = epd.width() - line2Width - MARGIN;
  
  // 在右上角显示天气信息
  u8g2Fonts.setCursor(line1X, 30);
  u8g2Fonts.print(line1);
  
  u8g2Fonts.setCursor(line2X, 55);
  u8g2Fonts.print(line2);
}

// 显示日期信息区域（年月日、横线、农历、天干地支）
// 显示日期信息区域（年月日、横线、农历、天干地支）
void displayDateSection() {
  // 使用 EPDManager 中存储的日期时间信息
  const DateTimeInfo& dateTime = epdManager.getCurrentDateTime();
  const LunarInfo& lunarInfo = epdManager.getCurrentLunar();
  
  // 格式化日期字符串 (yyyy.mm.dd)
  char dateStr[11];
  sprintf(dateStr, "%04d.%02d.%02d", dateTime.year, dateTime.month, dateTime.day);
  
  
  // 使用字体管理器设置年月日的字体和颜色
  epdManager.fontManager.setFont(u8g2_font_lubB14_tn);
  epdManager.fontManager.setColors(GxEPD_BLACK, GxEPD_WHITE);
  epdManager.fontManager.applyIfNeeded();
  
  // 显示日期 (左对齐，带边距)
  u8g2Fonts.setCursor(MARGIN, 30);
  u8g2Fonts.print(dateStr);
  
  // 在第二行画一条横线 (带左右边距)
  epd.drawLine(MARGIN, 40, (epd.width() - MARGIN)/2, 40, GxEPD_BLACK);
  
  // 切换到中文字体显示农历和天干地支信息
  epdManager.fontManager.setFont(u8g2_font_wqy12_t_gb2312);
  epdManager.fontManager.setColors(GxEPD_BLACK, GxEPD_WHITE);
  epdManager.fontManager.applyIfNeeded();
  
  // 使用 EPDManager 中存储的农历信息
  u8g2Fonts.setCursor(MARGIN, 60);
  u8g2Fonts.print(lunarInfo.lunarDateString);
  
  // 使用 EPDManager 中存储的天干地支信息
  u8g2Fonts.setCursor(MARGIN, 80);
  u8g2Fonts.print(lunarInfo.ganzhiDateString);
}
// 在天干地支下方绘制最大方框
BoxInfo drawMaxBoxBelowGanZhi() {
  // 确保显示缓存已更新
  epdManager.updateDisplayCache();
  
  const BoxInfo& boxInfo = epdManager.displayCache.mainBox;
  
  // 绘制方框（使用4条线组成矩形框）
  epd.drawLine(boxInfo.x, boxInfo.y, boxInfo.x + boxInfo.width, boxInfo.y, GxEPD_BLACK);  // 顶部线
  epd.drawLine(boxInfo.x, boxInfo.y, boxInfo.x, boxInfo.y + boxInfo.height, GxEPD_BLACK);  // 左侧线
  epd.drawLine(boxInfo.x + boxInfo.width, boxInfo.y, boxInfo.x + boxInfo.width, boxInfo.y + boxInfo.height, GxEPD_BLACK);  // 右侧线
  epd.drawLine(boxInfo.x, boxInfo.y + boxInfo.height, boxInfo.x + boxInfo.width, boxInfo.y + boxInfo.height, GxEPD_BLACK);  // 底部线
  
  return boxInfo;
}
// 更新显示内容，根据currentMode决定显示诗词还是微博
void updateDisplay() {
  // 确保显示缓存已更新
  epdManager.updateDisplayCache();
  
  const DateTimeInfo& dateTime = epdManager.getCurrentDateTime();
  
  // 显示到屏幕
  epd.setFullWindow();
  epd.firstPage();
  do
  {
    epd.fillScreen(GxEPD_WHITE);
    
    // 设置默认字体颜色（减少重复设置）
    u8g2Fonts.setForegroundColor(GxEPD_BLACK);
    u8g2Fonts.setBackgroundColor(GxEPD_WHITE);
    
    // 显示日期信息区域（使用独立方法）
    displayDateSection();
    
    // 显示天气信息 (右对齐)
    displayWeatherInfo();
    
    // 在天干地支下方绘制一个最大的方框并获取方框信息
    BoxInfo boxInfo = drawMaxBoxBelowGanZhi();
    
    // 在方框内显示农历日期（只显示日）
    char dayStr[3];
    sprintf(dayStr, "%d", dateTime.day);
    
    // 使用字体管理器设置大号日期字体
    epdManager.fontManager.setFont(u8g2_font_logisoso92_tn);
    epdManager.fontManager.setColors(GxEPD_RED, GxEPD_WHITE);
    epdManager.fontManager.applyIfNeeded();
    
    // 使用缓存的计算结果
    uint16_t textWidth = u8g2Fonts.getUTF8Width(dayStr);
    uint16_t textX = boxInfo.x + (boxInfo.width - textWidth) / 2;
    uint16_t textY = boxInfo.y + 92 + 20;  // 字体高度 + 边距
    
    // 设置光标位置并显示日期
    u8g2Fonts.setCursor(textX, textY);
    u8g2Fonts.print(dayStr);
    
    // 使用缓存的分隔线Y坐标
    uint16_t lineY = epdManager.displayCache.separatorLineY;
    uint16_t lineStartX = boxInfo.x + 10;  // 方框内左侧留10像素边距
    uint16_t lineEndX = boxInfo.x + boxInfo.width - 10;  // 方框内右侧留10像素边距
    
    // 绘制横线
    epd.drawLine(lineStartX, lineY, lineEndX, lineY, GxEPD_BLACK);
    
    // 根据currentMode显示诗词或微博信息
    if (epdManager.getCurrentMode() == DISPLAY_POEM) {
      displayPoemInfo(boxInfo, lineY);
    } else {
      displayWeiboInfo(boxInfo, lineY);
    }
  }
  while (epd.nextPage());
}

// 显示诗词信息
void displayPoemInfo(const BoxInfo& boxInfo, uint16_t lineY) {
  const PoemInfo& poemInfo = epdManager.getCurrentPoem();
  
  // 创建页脚信息
  char footer[128];
  snprintf(footer, sizeof(footer), "%s - %s",
           poemInfo.origin.c_str(), poemInfo.author.c_str());
  
  // 使用通用文本显示函数
  displayTextContent(poemInfo.content, boxInfo, lineY, String(footer));
}

// 显示微博热门内容
void displayWeiboInfo(const BoxInfo& boxInfo, uint16_t lineY) {
  const WeiboInfo& weiboInfo = epdManager.getCurrentWeibo();
  
  // 使用通用文本显示函数
  displayTextContent(weiboInfo.content, boxInfo, lineY, "微博热门");
}


// 统一的文本换行处理函数
// 计算字符宽度：数字和英文占半个位置，其他占一个位置
String formatTextWithLineBreaks(const String& text, int maxCharsPerLine) {
  String result;
  result.reserve(text.length() + text.length() / maxCharsPerLine); // 预分配内存
  
  float currentLineLength = 0.0;
  int lineStart = 0;
  
  for (int i = 0; i < text.length(); i++) {
    char c = text.charAt(i);
    
    // 处理换行符
    if (c == '\n') {
      result += text.substring(lineStart, i);
      result += '\n';
      lineStart = i + 1;
      currentLineLength = 0.0;
      continue;
    }
    
    // 计算字符宽度
    float charWidth = 1.0; // 默认中文字符占一个位置
    if ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) {
      charWidth = 0.5; // 数字和英文占半个位置
    }
    
    // 检查是否需要换行
    if (currentLineLength + charWidth > maxCharsPerLine) {
      // 如果当前行不为空，先换行
      if (lineStart < i) {
        result += text.substring(lineStart, i);
        result += '\n';
        lineStart = i;
        currentLineLength = 0.0;
      }
    }
    
    currentLineLength += charWidth;
  }
  
  // 添加最后一行
  if (lineStart < text.length()) {
    result += text.substring(lineStart);
  }
  
  return result;
}

// 通用文本显示函数
void displayTextContent(const String& content, const BoxInfo& boxInfo, uint16_t startY, const String& footer) {
  // 使用字体管理器设置字体
  epdManager.fontManager.setFont(u8g2_font_wqy12_t_gb2312);
  epdManager.fontManager.setColors(GxEPD_BLACK, GxEPD_WHITE);
  epdManager.fontManager.applyIfNeeded();
  
  // 使用统一的文本换行处理函数
  String formattedContent = formatTextWithLineBreaks(content, MAX_CHARS_PER_LINE);
  
  // 计算文字显示区域
  uint16_t textAreaX = boxInfo.x + TEXT_AREA_MARGIN;
  uint16_t textAreaY = startY + TEXT_AREA_MARGIN;
  uint16_t currentY = textAreaY;
  
  // 按行显示格式化后的文本
  int lineStart = 0;
  int lineEnd;
  while ((lineEnd = formattedContent.indexOf('\n', lineStart)) != -1 &&
         currentY < boxInfo.y + boxInfo.height - 5) {
    // 提取当前行
    String line = formattedContent.substring(lineStart, lineEnd);
    
    // 显示当前行文本
    u8g2Fonts.setCursor(textAreaX, currentY);
    u8g2Fonts.print(line);
    
    // 更新位置
    lineStart = lineEnd + 1;
    currentY += LINE_HEIGHT + LINE_SPACING;
  }
  
  // 显示最后一行（如果没有换行符）
  if (lineStart < formattedContent.length() && currentY < boxInfo.y + boxInfo.height - 5) {
    String lastLine = formattedContent.substring(lineStart);
    u8g2Fonts.setCursor(textAreaX, currentY);
    u8g2Fonts.print(lastLine);
    currentY += LINE_HEIGHT + LINE_SPACING;
  }
  
  // 显示页脚（右对齐）
  if (footer.length() > 0) {
    uint16_t footerWidth = u8g2Fonts.getUTF8Width(footer.c_str());
    uint16_t footerX = epd.width() - footerWidth - MARGIN;
    
    u8g2Fonts.setCursor(footerX, currentY + 5);
    u8g2Fonts.print(footer);
  }
  
  // 恢复默认字体
  epdManager.fontManager.setFont(u8g2_font_lubB14_tn);
  epdManager.fontManager.applyIfNeeded();
}