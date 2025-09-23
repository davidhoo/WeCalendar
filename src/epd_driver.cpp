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
    Serial.println("WiFi not connected, cannot update weather");
    return false;
  }
  
  // 创建临时变量存储新数据
  WeatherInfo newWeather;
  
  // 只有成功获取到数据才更新原有数据
  if (fetchDataWithRetry(fetchWeatherData, newWeather, "weather")) {
    currentWeather = newWeather;
    return true;
  }
  
  return false;
}

bool EPDManager::updateContentData() {
  if (!wifiConnected) {
    Serial.println("WiFi not connected, cannot update content");
    return false;
  }
  
  if (currentMode == DISPLAY_POEM) {
    // 创建临时变量存储新数据
    PoemInfo newPoem;
    
    // 只有成功获取到数据才更新原有数据
    if (fetchDataWithRetry(fetchPoemData, newPoem, "poem")) {
      currentPoem = newPoem;
      return true;
    }
  } else {
    // 创建临时变量存储新数据
    WeiboInfo newWeibo;
    
    // 只有成功获取到数据才更新原有数据
    if (fetchDataWithRetry(fetchWeiboData, newWeibo, "weibo")) {
      currentWeibo = newWeibo;
      return true;
    }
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
  {
    epd.fillScreen(GxEPD_WHITE);
  }
  while (epd.nextPage());
  
  Serial.println("EPD initialized!");
}

// 显示天气信息
void displayWeatherInfo() {
  const WeatherInfo& weatherInfo = epdManager.getCurrentWeather();
  // 定义边距
  const uint16_t MARGIN = 10;
  
  // 准备第一行天气信息: 温度 湿度
  String line1 = "温度" + weatherInfo.temperature + "℃ 湿度" + weatherInfo.humidity + "%";
  
  // 准备第二行天气信息: 天气现象 风向 风力
  String line2 = weatherInfo.weather + " " + weatherInfo.winddirection + "风 " + weatherInfo.windpower + "级";
  
  // 设置字体和颜色
  u8g2Fonts.setFont(u8g2_font_wqy12_t_gb2312);
  u8g2Fonts.setForegroundColor(GxEPD_BLACK);
  u8g2Fonts.setBackgroundColor(GxEPD_WHITE);
  
  // 计算文本宽度以实现右对齐
  uint16_t line1Width = u8g2Fonts.getUTF8Width(line1.c_str());
  uint16_t line2Width = u8g2Fonts.getUTF8Width(line2.c_str());
  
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
  
  // 定义边距
  const uint16_t MARGIN = 10;
  
  // 设置年月日的字体和颜色
  u8g2Fonts.setFont(u8g2_font_lubB14_tn);
  u8g2Fonts.setForegroundColor(GxEPD_BLACK);
  u8g2Fonts.setBackgroundColor(GxEPD_WHITE);
  
  // 显示日期 (左对齐，带边距)
  u8g2Fonts.setCursor(MARGIN, 30);
  u8g2Fonts.print(dateStr);
  
  // 在第二行画一条横线 (带左右边距)
  epd.drawLine(MARGIN, 40, (epd.width() - MARGIN)/2, 40, GxEPD_BLACK);
  
  // 切换到中文字体显示农历和天干地支信息
  u8g2Fonts.setFont(u8g2_font_wqy12_t_gb2312);
  u8g2Fonts.setForegroundColor(GxEPD_BLACK);
  u8g2Fonts.setBackgroundColor(GxEPD_WHITE);
  
  // 使用 EPDManager 中存储的农历信息
  u8g2Fonts.setCursor(MARGIN, 60);
  u8g2Fonts.print(lunarInfo.lunarDateString);
  
  // 使用 EPDManager 中存储的天干地支信息
  u8g2Fonts.setCursor(MARGIN, 80);
  u8g2Fonts.print(lunarInfo.ganzhiDateString);
}
// 在天干地支下方绘制最大方框
BoxInfo drawMaxBoxBelowGanZhi() {
  // 定义方框的边距
  const uint16_t BOX_MARGIN = 5;
  // 计算方框的位置和尺寸
  uint16_t boxX = BOX_MARGIN;
  uint16_t boxY = 90;  // 在天干地支信息下方留一些空间
  uint16_t boxWidth = epd.width() - 2 * BOX_MARGIN;
  uint16_t boxHeight = epd.height() - boxY - BOX_MARGIN;
  
  // 绘制方框（使用4条线组成矩形框）
  epd.drawLine(boxX, boxY, boxX + boxWidth, boxY, GxEPD_BLACK);  // 顶部线
  epd.drawLine(boxX, boxY, boxX, boxY + boxHeight, GxEPD_BLACK);  // 左侧线
  epd.drawLine(boxX + boxWidth, boxY, boxX + boxWidth, boxY + boxHeight, GxEPD_BLACK);  // 右侧线
  epd.drawLine(boxX, boxY + boxHeight, boxX + boxWidth, boxY + boxHeight, GxEPD_BLACK);  // 底部线
  
  // 返回方框信息
  BoxInfo boxInfo;
  boxInfo.x = boxX;
  boxInfo.y = boxY;
  boxInfo.width = boxWidth;
  boxInfo.height = boxHeight;
  return boxInfo;
}

// 更新显示内容，根据currentMode决定显示诗词还是微博
void updateDisplay() {
  const WeatherInfo& weatherInfo = epdManager.getCurrentWeather();
  // 使用 EPDManager 中存储的日期时间信息
  const DateTimeInfo& dateTime = epdManager.getCurrentDateTime();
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
    
    // 显示日期信息区域（使用独立方法）
    displayDateSection();
    
    // 显示天气信息 (右对齐)
    displayWeatherInfo();
    
    // 在天干地支下方绘制一个最大的方框并获取方框信息
    BoxInfo boxInfo = drawMaxBoxBelowGanZhi();
    
    // 在方框内显示农历日期（只显示日）
    // 格式化日期字符串（只显示日，不带前导零）
    char dayStr[3];
    sprintf(dayStr, "%d", dateTime.day);
    
    // 使用指定的字体
    u8g2Fonts.setFont(u8g2_font_logisoso92_tn);
    u8g2Fonts.setForegroundColor(GxEPD_RED);
    u8g2Fonts.setBackgroundColor(GxEPD_WHITE);
    
    // 计算文本宽度以实现左右居中对齐
    uint16_t textWidth = u8g2Fonts.getUTF8Width(dayStr);
    uint16_t textX = boxInfo.x + (boxInfo.width - textWidth) / 2;
    
    // 垂直顶对齐
    // 对于u8g2_font_logisoso92_tn字体，估计高度为92像素
    uint16_t textHeight = 92;
    uint16_t textY = boxInfo.y + textHeight + 20;  // 顶部对齐
    
    // 设置光标位置并显示日期
    u8g2Fonts.setCursor(textX, textY);
    u8g2Fonts.print(dayStr);
    // 在日期下方绘制一条横线，左右两侧距离外面方框10像素
    // 计算横线的位置
    uint16_t lineY = textY + 10;  // 在日期下方10像素处
    uint16_t lineStartX = boxInfo.x + 10;  // 方框内左侧留10像素边距
    uint16_t lineEndX = boxInfo.x + boxInfo.width - 10;  // 方框内右侧留10像素边距
    
    // 绘制横线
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
  
  // 使用指定的字体
  u8g2Fonts.setFont(u8g2_font_wqy12_t_gb2312);
  u8g2Fonts.setForegroundColor(GxEPD_BLACK);
  u8g2Fonts.setBackgroundColor(GxEPD_WHITE);
  
  // 使用统一的文本换行处理函数，默认每行80个字符
  String formattedContent = formatTextWithLineBreaks(poemInfo.content, 80);
  
  // 计算文字显示区域
  uint16_t textAreaX = boxInfo.x + 20;  // 左边距20像素
  uint16_t textAreaY = lineY + 20;  // 在横线下方20像素处开始显示
  uint16_t lineHeight = 12;  // 对于u8g2_font_wqy12_t_gb2312字体，行高约为12像素
  uint16_t currentY = textAreaY;
  
  // 按行显示格式化后的文本
  int lineStart = 0;
  int lineEnd;
  while ((lineEnd = formattedContent.indexOf('\n', lineStart)) != -1 && currentY < boxInfo.y + boxInfo.height - 5) {
      // 提取当前行
      String line = formattedContent.substring(lineStart, lineEnd);
      
      // 显示当前行文本
      u8g2Fonts.setCursor(textAreaX, currentY);
      u8g2Fonts.print(line);
      
      // 更新位置
      lineStart = lineEnd + 1;
      currentY += lineHeight + 5;  // 增加5像素行距
  }
  
  // 显示最后一行（如果没有换行符）
  if (lineStart < formattedContent.length() && currentY < boxInfo.y + boxInfo.height - 5) {
      String lastLine = formattedContent.substring(lineStart);
      u8g2Fonts.setCursor(textAreaX, currentY);
      u8g2Fonts.print(lastLine);
      currentY += lineHeight + 5;
  }
  
  // 显示诗词出处和作者（右对齐）
  String originAuthor = poemInfo.origin + " - " + poemInfo.author;
  uint16_t originAuthorWidth = u8g2Fonts.getUTF8Width(originAuthor.c_str());
  uint16_t originAuthorX = epd.width() - originAuthorWidth - 10;  // 右边距10像素
  
  // 在内容下方显示出处和作者
  u8g2Fonts.setCursor(originAuthorX, currentY + 5);
  u8g2Fonts.print(originAuthor);
  
  // 恢复默认字体
  u8g2Fonts.setFont(u8g2_font_lubB14_tn);
}

// 显示微博热门内容
void displayWeiboInfo(const BoxInfo& boxInfo, uint16_t lineY) {
  const WeiboInfo& weiboInfo = epdManager.getCurrentWeibo();
  
  // 使用指定的字体
  u8g2Fonts.setFont(u8g2_font_wqy12_t_gb2312);
  u8g2Fonts.setForegroundColor(GxEPD_BLACK);
  u8g2Fonts.setBackgroundColor(GxEPD_WHITE);
  
  // 使用统一的文本换行处理函数，默认每行80个字符
  String formattedContent = formatTextWithLineBreaks(weiboInfo.content, 80);
  
  // 计算文字显示区域
  uint16_t textAreaX = boxInfo.x + 20;  // 左边距20像素
  uint16_t textAreaY = lineY + 20;  // 在横线下方20像素处开始显示
  uint16_t lineHeight = 12;  // 对于u8g2_font_wqy12_t_gb2312字体，行高约为12像素
  uint16_t currentY = textAreaY;
  
  // 按行显示格式化后的文本
  int lineStart = 0;
  int lineEnd;
  while ((lineEnd = formattedContent.indexOf('\n', lineStart)) != -1 && currentY < boxInfo.y + boxInfo.height - 5) {
      // 提取当前行
      String line = formattedContent.substring(lineStart, lineEnd);
      
      // 显示当前行文本
      u8g2Fonts.setCursor(textAreaX, currentY);
      u8g2Fonts.print(line);
      
      // 更新位置
      lineStart = lineEnd + 1;
      currentY += lineHeight + 5;  // 增加5像素行距
  }
  
  // 显示最后一行（如果没有换行符）
  if (lineStart < formattedContent.length() && currentY < boxInfo.y + boxInfo.height - 5) {
      String lastLine = formattedContent.substring(lineStart);
      u8g2Fonts.setCursor(textAreaX, currentY);
      u8g2Fonts.print(lastLine);
      currentY += lineHeight + 5;
  }
  
  // 显示微博标识（右对齐）
  String weiboLabel = "微博热门";
  uint16_t weiboLabelWidth = u8g2Fonts.getUTF8Width(weiboLabel.c_str());
  uint16_t weiboLabelX = epd.width() - weiboLabelWidth - 10;  // 右边距10像素
  
  // 在内容下方显示微博标识
  u8g2Fonts.setCursor(weiboLabelX, currentY + 5);
  u8g2Fonts.print(weiboLabel);
  
  // 恢复默认字体
  u8g2Fonts.setFont(u8g2_font_lubB14_tn);
}


// 统一的文本换行处理函数
// 计算字符宽度：数字和英文占半个位置，其他占一个位置
String formatTextWithLineBreaks(const String& text, int maxCharsPerLine) {
  String result = "";
  float currentLineLength = 0.0;
  int lineStart = 0;
  
  for (int i = 0; i < text.length(); i++) {
    char c = text.charAt(i);
    
    // 处理换行符
    if (c == '\n') {
      result += text.substring(lineStart, i) + "\n";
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
        result += text.substring(lineStart, i) + "\n";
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