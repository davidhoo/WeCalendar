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
    
    // 显示诗词内容
    const char* content = poemInfo.content.c_str();
    // 计算文字显示区域
    uint16_t textAreaX = boxX + 20;  // 左边距20像素
    uint16_t textAreaWidth = boxWidth - 40;  // 总宽度减去左右边距各20像素
    uint16_t textAreaY = lineY + 20;  // 在横线下方5像素处开始显示
    // 使用U8G2的文本换行功能来显示多行文本
    uint16_t currentY = textAreaY;
    uint16_t lineHeight = 12;  // 对于u8g2_font_wqy12_t_gb2312字体，行高约为12像素
    const char* textPtr = content;
    
    // 逐行显示文本，直到所有文本都显示完毕或超出方框范围
    while (strlen(textPtr) > 0 && currentY < boxY + boxHeight - 5) {  // 确保不超出方框底部
        // 计算当前行能显示的字符数
        uint16_t charsToShow = 0;
        uint16_t strWidth = 0;
        
        // 逐字符计算，直到达到行宽限制
        const char* tempPtr = textPtr;
        while (*tempPtr != '\0') {
            // 计算加上当前字符后的字符串宽度
            uint16_t tempLen = tempPtr - textPtr + 1;
            char tempStr[200];
            strncpy(tempStr, textPtr, tempLen);
            tempStr[tempLen] = '\0';
            
            // 计算当前字符串的宽度
            strWidth = u8g2Fonts.getUTF8Width(tempStr);
            
            // 如果加上这个字符会超出宽度限制，则停止
            if (strWidth > textAreaWidth) {
                break;
            }
            
            // 更新字符数和指针
            charsToShow = tempLen;
            tempPtr++;
            
            // 处理UTF-8多字节字符
            // 检查是否是多字节字符的开始
            if ((*tempPtr & 0x80) != 0 && (*tempPtr & 0x40) == 0) {
                // 这是一个多字节字符的延续字节，继续移动指针
                while ((*tempPtr & 0x80) != 0 && (*tempPtr & 0x40) == 0 && *tempPtr != '\0') {
                    tempPtr++;
                }
            }
        }
        
        // 如果没有字符可以显示，则退出循环
        if (charsToShow == 0) {
            // 至少显示一个字符，即使它超出了宽度限制
            if (*textPtr != '\0') {
                charsToShow = 1;
                // 处理UTF-8多字节字符
                const char* tempPtr = textPtr;
                tempPtr++;
                if ((*tempPtr & 0x80) != 0 && (*tempPtr & 0x40) == 0) {
                    // 这是一个多字节字符的延续字节，继续移动指针
                    while ((*tempPtr & 0x80) != 0 && (*tempPtr & 0x40) == 0 && *tempPtr != '\0') {
                        tempPtr++;
                    }
                    charsToShow = tempPtr - textPtr;
                }
            } else {
                break;
            }
        }
        
        // 创建当前行的文本缓冲区，确保不会溢出
        char lineBuffer[200];  // 足够大的缓冲区
        if (charsToShow >= sizeof(lineBuffer)) {
            charsToShow = sizeof(lineBuffer) - 1;  // 为null终止符留出空间
        }
        strncpy(lineBuffer, textPtr, charsToShow);
        lineBuffer[charsToShow] = '\0';
        
        // 显示当前行文本
        u8g2Fonts.setCursor(textAreaX, currentY);
        u8g2Fonts.print(lineBuffer);
        
        // 更新指针和Y位置
        // 移动textPtr到下一行的开始位置
        // 确保正确处理UTF-8字符
        const char* nextPtr = textPtr;
        for (uint16_t i = 0; i < charsToShow && *nextPtr != '\0'; i++) {
            nextPtr++;
            // 处理UTF-8多字节字符
            if ((*(nextPtr - 1) & 0x80) != 0) {
                if ((*(nextPtr - 1) & 0x40) != 0) {
                    // 这是一个多字节字符的开始
                    // 跳过后续的延续字节
                    while ((*nextPtr & 0x80) != 0 && (*nextPtr & 0x40) == 0 && *nextPtr != '\0') {
                        nextPtr++;
                    }
                }
            }
        }
        textPtr = nextPtr;
        currentY += lineHeight + 5;  // 增加5像素行距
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
    
    // 显示微博内容
    const char* content = weiboInfo.content.c_str();
    // 计算文字显示区域
    uint16_t textAreaX = boxX + 20;  // 左边距20像素
    uint16_t textAreaWidth = boxWidth - 40;  // 总宽度减去左右边距各20像素
    uint16_t textAreaY = lineY + 20;  // 在横线下方20像素处开始显示
    
    // 使用U8G2的文本换行功能来显示多行文本
    uint16_t currentY = textAreaY;
    uint16_t lineHeight = 12;  // 对于u8g2_font_wqy12_t_gb2312字体，行高约为12像素
    const char* textPtr = content;
    
    // 逐行显示文本，直到所有文本都显示完毕或超出方框范围
    while (strlen(textPtr) > 0 && currentY < boxY + boxHeight - 5) {  // 确保不超出方框底部
        // 计算当前行能显示的字符数
        uint16_t charsToShow = 0;
        uint16_t strWidth = 0;
        
        // 逐字符计算，直到达到行宽限制
        const char* tempPtr = textPtr;
        while (*tempPtr != '\0') {
            // 计算加上当前字符后的字符串宽度
            uint16_t tempLen = tempPtr - textPtr + 1;
            char tempStr[200];
            strncpy(tempStr, textPtr, tempLen);
            tempStr[tempLen] = '\0';
            
            // 计算当前字符串的宽度
            strWidth = u8g2Fonts.getUTF8Width(tempStr);
            
            // 如果加上这个字符会超出宽度限制，则停止
            if (strWidth > textAreaWidth) {
                break;
            }
            
            // 更新字符数和指针
            charsToShow = tempLen;
            tempPtr++;
            
            // 处理UTF-8多字节字符
            // 检查是否是多字节字符的开始
            if ((*tempPtr & 0x80) != 0 && (*tempPtr & 0x40) == 0) {
                // 这是一个多字节字符的延续字节，继续移动指针
                while ((*tempPtr & 0x80) != 0 && (*tempPtr & 0x40) == 0 && *tempPtr != '\0') {
                    tempPtr++;
                }
            }
        }
        
        // 如果没有字符可以显示，则退出循环
        if (charsToShow == 0) {
            // 至少显示一个字符，即使它超出了宽度限制
            if (*textPtr != '\0') {
                charsToShow = 1;
                // 处理UTF-8多字节字符
                const char* tempPtr = textPtr;
                tempPtr++;
                if ((*tempPtr & 0x80) != 0 && (*tempPtr & 0x40) == 0) {
                    // 这是一个多字节字符的延续字节，继续移动指针
                    while ((*tempPtr & 0x80) != 0 && (*tempPtr & 0x40) == 0 && *tempPtr != '\0') {
                        tempPtr++;
                    }
                    charsToShow = tempPtr - textPtr;
                }
            } else {
                break;
            }
        }
        
        // 创建当前行的文本缓冲区，确保不会溢出
        char lineBuffer[200];  // 足够大的缓冲区
        if (charsToShow >= sizeof(lineBuffer)) {
            charsToShow = sizeof(lineBuffer) - 1;  // 为null终止符留出空间
        }
        strncpy(lineBuffer, textPtr, charsToShow);
        lineBuffer[charsToShow] = '\0';
        
        // 显示当前行文本
        u8g2Fonts.setCursor(textAreaX, currentY);
        u8g2Fonts.print(lineBuffer);
        
        // 更新指针和Y位置
        // 移动textPtr到下一行的开始位置
        // 确保正确处理UTF-8字符
        const char* nextPtr = textPtr;
        for (uint16_t i = 0; i < charsToShow && *nextPtr != '\0'; i++) {
            nextPtr++;
            // 处理UTF-8多字节字符
            if ((*(nextPtr - 1) & 0x80) != 0) {
                if ((*(nextPtr - 1) & 0x40) != 0) {
                    // 这是一个多字节字符的开始
                    // 跳过后续的延续字节
                    while ((*nextPtr & 0x80) != 0 && (*nextPtr & 0x40) == 0 && *nextPtr != '\0') {
                        nextPtr++;
                    }
                }
            }
        }
        textPtr = nextPtr;
        currentY += lineHeight + 5;  // 增加5像素行距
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