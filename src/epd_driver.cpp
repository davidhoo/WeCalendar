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
  
  return fetchDataWithRetry(fetchWeatherData, currentWeather, "weather");
}

bool EPDManager::updateContentData() {
  if (!wifiConnected) {
    Serial.println("WiFi not connected, cannot update content");
    return false;
  }
  
  if (currentMode == DISPLAY_POEM) {
    return fetchDataWithRetry(fetchPoemData, currentPoem, "poem");
  } else {
    return fetchDataWithRetry(fetchWeiboData, currentWeibo, "weibo");
  }
}

void EPDManager::updateDisplay() {
  if (currentMode == DISPLAY_POEM) {
    displayScreen(currentWeather, currentPoem);
  } else {
    displayScreenWithWeibo(currentWeather, currentWeibo);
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
  
  // 显示默认内容（不依赖WiFi）
  updateDisplay();
  toggleDisplayMode();
  
  Serial.println("EPD Manager initialized");
  return true;
}
void EPDManager::performUpdate() {
  Serial.println("Starting EPD update...");
  
  // 检查WiFi连接
  if (!wifiConnected) {
    Serial.println("WiFi not connected, skipping data update");
    // 仍然更新显示（使用缓存数据）
    updateDisplay();
    toggleDisplayMode();
    return;
  }
  
  // 1. 更新时间
  setTimeFromNTP();
  
  // 2. 更新天气数据
  if (!updateWeatherData()) {
    Serial.println("Using previous/default weather data");
  }
  
  // 3. 更新内容数据
  if (!updateContentData()) {
    Serial.println("Using previous/default content data");
  }
  
  // 4. 更新显示
  updateDisplay();
  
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
void displayWeatherInfo(const WeatherInfo& weatherInfo) {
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

// 显示整个屏幕内容
void displayScreen(const WeatherInfo& weatherInfo, const PoemInfo& poemInfo) {
  // 获取当前日期和时间信息
  DateTimeInfo dateTime;
  getCurrentDateTime(dateTime);
  
  // 格式化日期字符串 (yyyy.mm.dd)
  char dateStr[11];
  sprintf(dateStr, "%04d.%02d.%02d", dateTime.year, dateTime.month, dateTime.day);
  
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
    
    // 显示天气信息 (右对齐)
    displayWeatherInfo(weatherInfo);
    
    // 在第二行画一条横线 (带左右边距)
    epd.drawLine(MARGIN, 40, (epd.width() - MARGIN)/2, 40, GxEPD_BLACK);
    
    // 在横线下方显示农历信息
    // 使用u8g2内置的中文字体
    u8g2Fonts.setFont(u8g2_font_wqy12_t_gb2312);
    u8g2Fonts.setForegroundColor(GxEPD_BLACK);
    u8g2Fonts.setBackgroundColor(GxEPD_WHITE);
    
    // 获取农历日期字符串
    String lunarDateString = getChineseWeekday(dateTime.weekday) + " 农历 " + getLunarDateString(dateTime.year, dateTime.month, dateTime.day);
    
    // 左对齐显示农历信息
    uint16_t lunarWidth = u8g2Fonts.getUTF8Width(lunarDateString.c_str());
    uint16_t lunarX = MARGIN;  // 使用与日期相同的左边距
    
    // 设置光标位置并显示农历信息
    u8g2Fonts.setCursor(lunarX, 60);
    u8g2Fonts.print(lunarDateString);
    
    // 获取天干地支日期字符串
    String ganzhiDate = getGanZhiDateString(dateTime.year, dateTime.month, dateTime.day);
    
    // 在农历信息下方显示天干地支信息
    u8g2Fonts.setCursor(lunarX, 80);
    u8g2Fonts.print(ganzhiDate);
    
    // 在天干地支下方绘制一个最大的方框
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
    // 在方框内显示农历日期（只显示日）
    // 获取农历日期

    // 格式化日期字符串（只显示日，不带前导零）
    char dayStr[3];
    sprintf(dayStr, "%d", dateTime.day);
    
    // 使用指定的字体
    u8g2Fonts.setFont(u8g2_font_logisoso92_tn);
    u8g2Fonts.setForegroundColor(GxEPD_RED);
    u8g2Fonts.setBackgroundColor(GxEPD_WHITE);
    
    // 计算文本宽度以实现左右居中对齐
    uint16_t textWidth = u8g2Fonts.getUTF8Width(dayStr);
    uint16_t textX = boxX + (boxWidth - textWidth) / 2;
    
    // 垂直顶对齐
    // 对于u8g2_font_logisoso92_tn字体，估计高度为92像素
    uint16_t textHeight = 92;
    uint16_t textY = boxY + textHeight + 20;  // 顶部对齐
    
    // 设置光标位置并显示日期
    u8g2Fonts.setCursor(textX, textY);
    u8g2Fonts.print(dayStr);
    // 在日期下方绘制一条横线，左右两侧距离外面方框10像素
    // 计算横线的位置
    uint16_t lineY = textY + 10;  // 在日期下方10像素处
    uint16_t lineStartX = boxX + 10;  // 方框内左侧留10像素边距
    uint16_t lineEndX = boxX + boxWidth - 10;  // 方框内右侧留10像素边距
    
    // 绘制横线
    // 绘制横线
    epd.drawLine(lineStartX, lineY, lineEndX, lineY, GxEPD_BLACK);
    // 在横线下方显示诗词信息
    // 使用指定的字体
    u8g2Fonts.setFont(u8g2_font_wqy12_t_gb2312);
    u8g2Fonts.setForegroundColor(GxEPD_BLACK);
    u8g2Fonts.setBackgroundColor(GxEPD_WHITE);
    
    // 使用统一的文本换行处理函数，默认每行33个字符
    String formattedContent = formatTextWithLineBreaks(poemInfo.content, 80);
    
    // 计算文字显示区域
    uint16_t textAreaX = boxX + 20;  // 左边距20像素
    uint16_t textAreaY = lineY + 20;  // 在横线下方20像素处开始显示
    uint16_t lineHeight = 12;  // 对于u8g2_font_wqy12_t_gb2312字体，行高约为12像素
    uint16_t currentY = textAreaY;
    
    // 按行显示格式化后的文本
    int lineStart = 0;
    int lineEnd;
    while ((lineEnd = formattedContent.indexOf('\n', lineStart)) != -1 && currentY < boxY + boxHeight - 5) {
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
    if (lineStart < formattedContent.length() && currentY < boxY + boxHeight - 5) {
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
  while (epd.nextPage());
}
// 显示整个屏幕内容（微博版本）
void displayScreenWithWeibo(const WeatherInfo& weatherInfo, const WeiboInfo& weiboInfo) {
  // 获取当前日期和时间信息
  DateTimeInfo dateTime;
  getCurrentDateTime(dateTime);
  
  // 格式化日期字符串 (yyyy.mm.dd)
  char dateStr[11];
  sprintf(dateStr, "%04d.%02d.%02d", dateTime.year, dateTime.month, dateTime.day);
  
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
    
    // 显示天气信息 (右对齐)
    displayWeatherInfo(weatherInfo);
    
    // 在第二行画一条横线 (带左右边距)
    epd.drawLine(MARGIN, 40, (epd.width() - MARGIN)/2, 40, GxEPD_BLACK);
    
    // 在横线下方显示农历信息
    // 使用u8g2内置的中文字体
    u8g2Fonts.setFont(u8g2_font_wqy12_t_gb2312);
    u8g2Fonts.setForegroundColor(GxEPD_BLACK);
    u8g2Fonts.setBackgroundColor(GxEPD_WHITE);
    
    // 获取农历日期字符串
    String lunarDateString = getChineseWeekday(dateTime.weekday) + " 农历 " + getLunarDateString(dateTime.year, dateTime.month, dateTime.day);
    
    // 左对齐显示农历信息
    uint16_t lunarWidth = u8g2Fonts.getUTF8Width(lunarDateString.c_str());
    uint16_t lunarX = MARGIN;  // 使用与日期相同的左边距
    
    // 设置光标位置并显示农历信息
    u8g2Fonts.setCursor(lunarX, 60);
    u8g2Fonts.print(lunarDateString);
    
    // 获取天干地支日期字符串
    String ganzhiDate = getGanZhiDateString(dateTime.year, dateTime.month, dateTime.day);
    
    // 在农历信息下方显示天干地支信息
    u8g2Fonts.setCursor(lunarX, 80);
    u8g2Fonts.print(ganzhiDate);
    
    // 在天干地支下方绘制一个最大的方框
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
    
    // 在方框内显示农历日期（只显示日）
    // 获取农历日期
    // 格式化日期字符串（只显示日，不带前导零）
    char dayStr[3];
    sprintf(dayStr, "%d", dateTime.day);
    
    // 使用指定的字体
    u8g2Fonts.setFont(u8g2_font_logisoso92_tn);
    u8g2Fonts.setForegroundColor(GxEPD_RED);
    u8g2Fonts.setBackgroundColor(GxEPD_WHITE);
    
    // 计算文本宽度以实现左右居中对齐
    uint16_t textWidth = u8g2Fonts.getUTF8Width(dayStr);
    uint16_t textX = boxX + (boxWidth - textWidth) / 2;
    
    // 垂直顶对齐
    // 对于u8g2_font_logisoso92_tn字体，估计高度为92像素
    uint16_t textHeight = 92;
    uint16_t textY = boxY + textHeight + 20;  // 顶部对齐
    
    // 设置光标位置并显示日期
    u8g2Fonts.setCursor(textX, textY);
    u8g2Fonts.print(dayStr);
    
    // 在日期下方绘制一条横线，左右两侧距离外面方框10像素
    // 计算横线的位置
    uint16_t lineY = textY + 10;  // 在日期下方10像素处
    uint16_t lineStartX = boxX + 10;  // 方框内左侧留10像素边距
    uint16_t lineEndX = boxX + boxWidth - 10;  // 方框内右侧留10像素边距
    
    // 绘制横线
    epd.drawLine(lineStartX, lineY, lineEndX, lineY, GxEPD_BLACK);
    
    // 在横线下方显示微博热门内容
    // 使用指定的字体
    u8g2Fonts.setFont(u8g2_font_wqy12_t_gb2312);
    u8g2Fonts.setForegroundColor(GxEPD_BLACK);
    u8g2Fonts.setBackgroundColor(GxEPD_WHITE);
    
    // 使用统一的文本换行处理函数，默认每行33个字符
    String formattedContent = formatTextWithLineBreaks(weiboInfo.content, 80);
    
    // 计算文字显示区域
    uint16_t textAreaX = boxX + 20;  // 左边距20像素
    uint16_t textAreaY = lineY + 20;  // 在横线下方20像素处开始显示
    uint16_t lineHeight = 12;  // 对于u8g2_font_wqy12_t_gb2312字体，行高约为12像素
    uint16_t currentY = textAreaY;
    
    // 按行显示格式化后的文本
    int lineStart = 0;
    int lineEnd;
    while ((lineEnd = formattedContent.indexOf('\n', lineStart)) != -1 && currentY < boxY + boxHeight - 5) {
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
    if (lineStart < formattedContent.length() && currentY < boxY + boxHeight - 5) {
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
  while (epd.nextPage());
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