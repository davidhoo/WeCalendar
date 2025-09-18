#include "lunar.h"

// 简化的农历计算函数
LunarDate solarToLunar(int solarYear, int solarMonth, int solarDay) {
  LunarDate lunarDate;
  
  // 简化的实现，实际项目中需要更精确的算法
  // 这里只是示例，返回固定的农历日期
  lunarDate.year = solarYear;
  lunarDate.month = 7;  // 七月
  lunarDate.day = 27;   // 廿七
  lunarDate.isLeap = false;  // 非闰月
  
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
  
  // 简化实现，实际项目中需要更精确的算法
  if (lunar.month >= 1 && lunar.month <= 12 && lunar.day >= 1 && lunar.day <= 30) {
    return String(lunarMonths[lunar.month]) + String(lunarDays[lunar.day]);
  } else {
    return "未知";
  }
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