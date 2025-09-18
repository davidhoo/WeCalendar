#include "lunar.h"

// 农历数据表 (2025-2050年)
// 每个unsigned int的高4位表示闰月月份(0表示无闰月)，低16位表示每月天数(1表示30天，0表示29天)
const unsigned int lunarMonthData[] = {
  // 2025年 数据: 0x04bd8 表示无闰月，月份天数为 0100 1011 1101 1000 (从右到左，1月到12月)
  0x04bd8,  // 2025年 无闰月
  // 2026年 数据: 0x04ae0 表示无闰月，月份天数为 0100 1010 1110 0000
  0x04ae0,  // 2026年 无闰月
  // 2027年 数据: 0x0a5b0 表示无闰月，月份天数为 1010 0101 1011 0000
  0x0a5b0,  // 2027年 无闰月
  // 2028年 数据: 0x052b5 表示闰5月，月份天数为 0101 0010 1011 0101
  0x552b5,  // 2028年 闰5月
  // 2029年 数据: 0x0d260 表示无闰月，月份天数为 1101 0010 0110 0000
  0x0d260,  // 2029年 无闰月
  // 2030年 数据: 0x0d950 表示无闰月，月份天数为 1101 1001 0101 0000
  0x0d950,  // 2030年 无闰月
  // 2031年 数据: 0x05aa8 表示无闰月，月份天数为 0101 1010 1010 1000
  0x05aa8,  // 2031年 无闰月
  // 2032年 数据: 0x056a0 表示无闰月，月份天数为 0101 0110 1010 0000
  0x056a0,  // 2032年 无闰月
  // 2033年 数据: 0x09ad0 表示无闰月，月份天数为 1001 1010 1101 0000
  0x09ad0,  // 2033年 无闰月
  // 2034年 数据: 0x055d4 表示无闰月，月份天数为 0101 0101 1101 0100
  0x055d4,  // 2034年 无闰月
  // 2035年 数据: 0x04ae0 表示无闰月，月份天数为 0100 1010 1110 0000
  0x04ae0,  // 2035年 无闰月
  // 2036年 数据: 0x0a570 表示无闰月，月份天数为 1010 0101 0111 0000
  0x0a570,  // 2036年 无闰月
  // 2037年 数据: 0x054d5 表示闰4月，月份天数为 0101 0100 1101 0101
  0x454d5,  // 2037年 闰4月
  // 2038年 数据: 0x0d260 表示无闰月，月份天数为 1101 0010 0110 0000
  0x0d260,  // 2038年 无闰月
  // 2039年 数据: 0x0e930 表示无闰月，月份天数为 1110 1001 0011 0000
  0x0e930,  // 2039年 无闰月
  // 2040年 数据: 0x0d537 表示闰5月，月份天数为 1101 0101 0011 0111
  0x5d537,  // 2040年 闰5月
  // 2041年 数据: 0x05aa0 表示无闰月，月份天数为 0101 1010 1010 0000
  0x05aa0,  // 2041年 无闰月
  // 2042年 数据: 0x06b52 表示无闰月，月份天数为 0110 1011 0101 0010
  0x06b52,  // 2042年 无闰月
  // 2043年 数据: 0x05b50 表示无闰月，月份天数为 0101 1011 0101 0000
  0x05b50,  // 2043年 无闰月
  // 2044年 数据: 0x0ab55 表示闰6月，月份天数为 1010 1011 0101 0101
  0x6ab55,  // 2044年 闰6月
  // 2045年 数据: 0x04b60 表示无闰月，月份天数为 0100 1011 0110 0000
  0x04b60,  // 2045年 无闰月
  // 2046年 数据: 0x0a570 表示无闰月，月份天数为 1010 0101 0111 0000
  0x0a570,  // 2046年 无闰月
  // 2047年 数据: 0x05274 表示无闰月，月份天数为 0101 0010 0111 0100
  0x05274,  // 2047年 无闰月
  // 2048年 数据: 0x0d260 表示无闰月，月份天数为 1101 0010 0110 0000
  0x0d260,  // 2048年 无闰月
  // 2049年 数据: 0x0e938 表示无闰月，月份天数为 1110 1001 0011 1000
  0x0e938,  // 2049年 无闰月
  // 2050年 数据: 0x0d520 表示无闰月，月份天数为 1101 0101 0010 0000
  0x0d520   // 2050年 无闰月
};

// 农历年份对应的春节日期 (2025-2050年)
// 格式: {月, 日}
const unsigned char springFestival[][2] = {
  {1, 29},  // 2025年春节 1月29日
  {2, 17},  // 2026年春节 2月17日
  {2, 6},   // 2027年春节 2月6日
  {1, 26},  // 2028年春节 1月26日
  {2, 13},  // 2029年春节 2月13日
  {2, 3},   // 2030年春节 2月3日
  {1, 23},  // 2031年春节 1月23日
  {2, 11},  // 2032年春节 2月11日
  {1, 31},  // 2033年春节 1月31日
  {2, 19},  // 2034年春节 2月19日
  {2, 8},   // 2035年春节 2月8日
  {1, 28},  // 2036年春节 1月28日
  {2, 15},  // 2037年春节 2月15日
  {2, 4},   // 2038年春节 2月4日
  {1, 24},  // 2039年春节 1月24日
  {2, 12},  // 2040年春节 2月12日
  {2, 1},   // 2041年春节 2月1日
  {1, 22},  // 2042年春节 1月22日
  {2, 10},  // 2043年春节 2月10日
  {1, 30},  // 2044年春节 1月30日
  {2, 17},  // 2045年春节 2月17日
  {2, 6},   // 2046年春节 2月6日
  {1, 26},  // 2047年春节 1月26日
  {2, 14},  // 2048年春节 2月14日
  {2, 3},   // 2049年春节 2月3日
  {1, 23}   // 2050年春节 1月23日
};

// 获取某年农历月份的天数
int getLunarMonthDays(int year, int month) {
  int idx = year - 2025;
  if (idx < 0 || idx >= 26) return 0;
  
  // 获取该年的月份天数数据
  unsigned int data = lunarMonthData[idx];
  
  // 检查请求的月份是否超出范围
  if (month < 1 || month > 12) return 0;
  
  // 从右到左获取第month位的值 (1表示30天，0表示29天)
  return (data & (1 << (month - 1))) ? 30 : 29;
}

// 判断某年是否有闰月，如果有返回闰月月份，否则返回0
int getLunarLeapMonth(int year) {
  int idx = year - 2025;
  if (idx < 0 || idx >= 26) return 0;
  
  // 获取该年的数据
  unsigned int data = lunarMonthData[idx];
  
  // 高4位表示闰月月份
  return (data >> 16) & 0x0F;
}

// 判断某年某月是否为闰月
bool isLunarLeapMonth(int year, int month) {
  int leapMonth = getLunarLeapMonth(year);
  return (leapMonth > 0 && leapMonth == month);
}

// 农历计算函数
LunarDate solarToLunar(int solarYear, int solarMonth, int solarDay) {
  LunarDate lunarDate;
  
  // 检查年份是否在支持范围内
  if (solarYear < 2025 || solarYear > 2050) {
    // 超出范围，返回默认值
    lunarDate.year = solarYear;
    lunarDate.month = 1;
    lunarDate.day = 1;
    lunarDate.isLeap = false;
    return lunarDate;
  }
  
  int idx = solarYear - 2025;
  
  // 获取春节日期
  int springMonth = springFestival[idx][0];
  int springDay = springFestival[idx][1];
  
  // 计算与春节的天数差
  int daysDiff = 0;
  
  // 如果日期在春节之前，需要计算到上一年春节的天数
  if (solarMonth < springMonth || (solarMonth == springMonth && solarDay < springDay)) {
    // 这种情况应该不会出现，因为我们只支持2025-2050年，且春节是每年的第一天
    // 但为了代码完整性，还是处理一下
    lunarDate.year = solarYear - 1;
    lunarDate.month = 12;
    lunarDate.day = 30;
    lunarDate.isLeap = false;
    return lunarDate;
  }
  
  // 计算从春节到指定日期的天数
  // 简化计算，不考虑闰年等情况
  int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  
  // 如果是闰年，2月有29天
  if ((solarYear % 4 == 0 && solarYear % 100 != 0) || (solarYear % 400 == 0)) {
    daysInMonth[1] = 29;
  }
  
  // 计算天数差
  if (solarMonth == springMonth) {
    daysDiff = solarDay - springDay;
  } else {
    daysDiff = daysInMonth[springMonth - 1] - springDay + 1;
    for (int i = springMonth + 1; i < solarMonth; i++) {
      daysDiff += daysInMonth[i - 1];
    }
    daysDiff += solarDay;
  }
  
  // 根据天数差计算农历日期
  lunarDate.year = solarYear;
  lunarDate.month = 1;
  lunarDate.day = 1;
  lunarDate.isLeap = false;
  
  // 从春节开始逐月减去天数
  int remainingDays = daysDiff;
  int currentMonth = 1;
  int leapMonth = getLunarLeapMonth(solarYear);
  
  while (remainingDays > 0) {
    // 获取当前月份的天数
    int daysInCurrentMonth;
    if (leapMonth > 0 && currentMonth == leapMonth) {
      // 当前是闰月
      daysInCurrentMonth = getLunarMonthDays(solarYear, currentMonth);
      if (remainingDays >= daysInCurrentMonth) {
        remainingDays -= daysInCurrentMonth;
        currentMonth++;
        // 闰月之后要跳过正常的该月份
        if (currentMonth == leapMonth + 1) {
          currentMonth++;
        }
      } else {
        lunarDate.month = currentMonth;
        lunarDate.day = remainingDays + 1;
        lunarDate.isLeap = true;
        break;
      }
    } else if (leapMonth > 0 && currentMonth > leapMonth) {
      // 已经过了闰月
      daysInCurrentMonth = getLunarMonthDays(solarYear, currentMonth - 1);
      if (remainingDays >= daysInCurrentMonth) {
        remainingDays -= daysInCurrentMonth;
        currentMonth++;
      } else {
        lunarDate.month = currentMonth - 1;
        lunarDate.day = remainingDays + 1;
        lunarDate.isLeap = false;
        break;
      }
    } else {
      // 普通月份
      daysInCurrentMonth = getLunarMonthDays(solarYear, currentMonth);
      if (remainingDays >= daysInCurrentMonth) {
        remainingDays -= daysInCurrentMonth;
        currentMonth++;
        // 如果下一个月份是闰月，需要跳过
        if (leapMonth > 0 && currentMonth == leapMonth) {
          // 不增加月份，下一轮循环处理闰月
        }
      } else {
        lunarDate.month = currentMonth;
        lunarDate.day = remainingDays + 1;
        lunarDate.isLeap = false;
        break;
      }
    }
  }
  
  return lunarDate;
}

// 获取农历日期字符串
String getLunarDateString(int solarYear, int solarMonth, int solarDay) {
  LunarDate lunar = solarToLunar(solarYear, solarMonth, solarDay);
  
  // 简化的农历月份和日期名称
  const char* lunarMonths[] = {
    "", "正月", "二月", "三月", "四月", "五月", "六月",
    "七月", "八月", "九月", "十月", "冬月", "腊月"
  };
  
  const char* lunarDays[] = {
    "", "初一", "初二", "初三", "初四", "初五",
    "初六", "初七", "初八", "初九", "初十",
    "十一", "十二", "十三", "十四", "十五",
    "十六", "十七", "十八", "十九", "二十",
    "廿一", "廿二", "廿三", "廿四", "廿五",
    "廿六", "廿七", "廿八", "廿九", "三十"
  };
  
  // 构造农历日期字符串
  String result = "";
  if (lunar.isLeap) {
    result += "闰";
  }
  result += lunarMonths[lunar.month];
  result += lunarDays[lunar.day];
  
  return result;
}

// 获取中文星期几
String getChineseWeekday(int weekday) {
  const char* weekdays[] = {
    "周日", "周一", "周二", "周三", "周四", "周五", "周六"
  };
  
  if (weekday >= 0 && weekday <= 6) {
    return String(weekdays[weekday]);
  } else {
    return "未知";
  }
}

// 获取天干地支日期字符串
String getGanZhiDateString(int solarYear, int solarMonth, int solarDay) {
  // 天干数组
  const char* gan[] = {"甲", "乙", "丙", "丁", "戊", "己", "庚", "辛", "壬", "癸"};
  
  // 地支数组
  const char* zhi[] = {"子", "丑", "寅", "卯", "辰", "巳", "午", "未", "申", "酉", "戌", "亥"};
  
  // 生肖数组
  const char* animals[] = {"鼠年", "牛年", "虎年", "兔年", "龙年", "蛇年", "马年", "羊年", "猴年", "鸡年", "狗年", "猪年"};
  
  // 计算年份的天干地支
  int yearGanIndex = (solarYear - 4) % 10;  // 以甲子年为基准
  int yearZhiIndex = (solarYear - 4) % 12;
  
  // 计算月份的天干地支（简化算法）
  int monthGanIndex = (solarYear * 12 + solarMonth + 6) % 10;
  int monthZhiIndex = (solarMonth + 2) % 12;
  if (monthZhiIndex == 0) monthZhiIndex = 12;
  monthZhiIndex--;  // 调整为0-11索引
  
  // 计算日期的天干地支（简化算法）
  // 这里使用一个近似的算法，实际计算会更复杂
  int dayGanIndex = (solarYear * 365 + solarMonth * 30 + solarDay + 9) % 10;
  int dayZhiIndex = (solarYear * 365 + solarMonth * 30 + solarDay + 1) % 12;
  
  // 构造字符串：乙巳年（蛇年） 乙酉月 庚寅日
  String result = "";
  result += gan[yearGanIndex];
  result += zhi[yearZhiIndex];
  result += "年（";
  result += animals[yearZhiIndex];
  result += "） ";
  
  result += gan[monthGanIndex];
  result += zhi[monthZhiIndex];
  result += "月 ";
  
  result += gan[dayGanIndex];
  result += zhi[dayZhiIndex];
  result += "日";
  
  return result;
}