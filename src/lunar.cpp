#include "lunar.h"

#include <math.h>

// 万年历字典 (1900-2099年)
const int LUNAR_CALENDAR_DATA[] =
    {
        0x04AE53, 0x0A5748, 0x5526BD, 0x0D2650, 0x0D9544, 0x46AAB9, 0x056A4D, 0x09AD42, 0x24AEB6, 0x04AE4A, /*1901-1910*/
        0x6A4DBE, 0x0A4D52, 0x0D2546, 0x5D52BA, 0x0B544E, 0x0D6A43, 0x296D37, 0x095B4B, 0x749BC1, 0x049754, /*1911-1920*/
        0x0A4B48, 0x5B25BC, 0x06A550, 0x06D445, 0x4ADAB8, 0x02B64D, 0x095742, 0x2497B7, 0x04974A, 0x664B3E, /*1921-1930*/
        0x0D4A51, 0x0EA546, 0x56D4BA, 0x05AD4E, 0x02B644, 0x393738, 0x092E4B, 0x7C96BF, 0x0C9553, 0x0D4A48, /*1931-1940*/
        0x6DA53B, 0x0B554F, 0x056A45, 0x4AADB9, 0x025D4D, 0x092D42, 0x2C95B6, 0x0A954A, 0x7B4ABD, 0x06CA51, /*1941-1950*/
        0x0B5546, 0x555ABB, 0x04DA4E, 0x0A5B43, 0x352BB8, 0x052B4C, 0x8A953F, 0x0E9552, 0x06AA48, 0x6AD53C, /*1951-1960*/
        0x0AB54F, 0x04B645, 0x4A5739, 0x0A574D, 0x052642, 0x3E9335, 0x0D9549, 0x75AABE, 0x056A51, 0x096D46, /*1961-1970*/
        0x54AEBB, 0x04AD4F, 0x0A4D43, 0x4D26B7, 0x0D254B, 0x8D52BF, 0x0B5452, 0x0B6A47, 0x696D3C, 0x095B50, /*1971-1980*/
        0x049B45, 0x4A4BB9, 0x0A4B4D, 0xAB25C2, 0x06A554, 0x06D449, 0x6ADA3D, 0x0AB651, 0x093746, 0x5497BB, /*1981-1990*/
        0x04974F, 0x064B44, 0x36A537, 0x0EA54A, 0x86B2BF, 0x05AC53, 0x0AB647, 0x5936BC, 0x092E50, 0x0C9645, /*1991-2000*/
        0x4D4AB8, 0x0D4A4C, 0x0DA541, 0x25AAB6, 0x056A49, 0x7AADBD, 0x025D52, 0x092D47, 0x5C95BA, 0x0A954E, /*2001-2010*/
        0x0B4A43, 0x4B5537, 0x0AD54A, 0x955ABF, 0x04BA53, 0x0A5B48, 0x652BBC, 0x052B50, 0x0A9345, 0x474AB9, /*2011-2020*/
        0x06AA4C, 0x0AD541, 0x24DAB6, 0x04B64A, 0x6A573D, 0x0A4E51, 0x0D2646, 0x5E933A, 0x0D534D, 0x05AA43, /*2021-2030*/
        0x36B537, 0x096D4B, 0xB4AEBF, 0x04AD53, 0x0A4D48, 0x6D25BC, 0x0D254F, 0x0D5244, 0x5DAA38, 0x0B5A4C, /*2031-2040*/
        0x056D41, 0x24ADB6, 0x049B4A, 0x7A4BBE, 0x0A4B51, 0x0AA546, 0x5B52BA, 0x06D24E, 0x0ADA42, 0x355B37, /*2041-2050*/
        0x09374B, 0x8497C1, 0x049753, 0x064B48, 0x66A53C, 0x0EA54F, 0x06B244, 0x4AB638, 0x0AAE4C, 0x092E42, /*2051-2060*/
        0x3C9735, 0x0C9649, 0x7D4ABD, 0x0D4A51, 0x0DA545, 0x55AABA, 0x056A4E, 0x0A6D43, 0x452EB7, 0x052D4B, /*2061-2070*/
        0x8A95BF, 0x0A9553, 0x0B4A47, 0x6B553B, 0x0AD54F, 0x055A45, 0x4A5D38, 0x0A5B4C, 0x052B42, 0x3A93B6, /*2071-2080*/
        0x069349, 0x7729BD, 0x06AA51, 0x0AD546, 0x54DABA, 0x04B64E, 0x0A5743, 0x452738, 0x0D264A, 0x8E933E, /*2081-2090*/
        0x0D5252, 0x0DAA47, 0x66B53B, 0x056D4F, 0x04AE45, 0x4A4EB9, 0x0A4D4C, 0x0D1541, 0x2D92B5            /*2091-2099*/
};

// 天干文本数组 - 统一使用，从甲开始
const char *TIANGAN_TEXT[10] = {"甲", "乙", "丙", "丁", "戊", "己", "庚", "辛", "壬", "癸"};

// 地支文本数组 - 统一使用，从子开始
const char *DIZHI_TEXT[12] = {"子", "丑", "寅", "卯", "辰", "巳", "午", "未", "申", "酉", "戌", "亥"};

// 生肖文本数组 - 对应地支顺序
const char *SHENGXIAO_TEXT[12] = {"鼠", "牛", "虎", "兔", "龙", "蛇", "马", "羊", "猴", "鸡", "狗", "猪"};

// 农历月份对应的地支索引偏移（寅月开始）
const int LUNAR_MONTH_DIZHI_OFFSET = 2; // 寅在地支中的索引

// 常量定义
const int DAYS_IN_MONTH[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
const int LUNAR_DATA_BASE_YEAR = 1901;
const int LUNAR_SUPPORT_START_YEAR = 1900;
const int LUNAR_SUPPORT_END_YEAR = 2099;

// 天干地支计算的基准日期常量
const int GANZHI_BASE_YEAR = 1983;
const int GANZHI_BASE_MONTH = 12;
const int GANZHI_BASE_DAY = 1;
const int GANZHI_BASE_GAN_INDEX = 9;  // 癸
const int GANZHI_BASE_ZHI_INDEX = 11; // 亥

// 天干地支年份计算的基准年
const int TIANGAN_BASE_YEAR = 4;  // 公元4年为甲年
const int DIZHI_BASE_YEAR = 4;    // 公元4年为子年

// 提取农历信息的辅助函数
struct LunarInternalInfo {
    int newYearDay;
    int newYearMonth;
    int leapMonth;
    int data;
};

static LunarInternalInfo extractLunarInfo(int year) {
    LunarInternalInfo info;
    info.data = LUNAR_CALENDAR_DATA[year - LUNAR_DATA_BASE_YEAR];
    info.newYearDay = info.data & 0x0000001F;
    info.newYearMonth = (info.data >> 5) & 0x00000003;
    info.leapMonth = (info.data >> 20) & 0x0000000F;
    return info;
}

// 获取月份天数（考虑闰年）
static int getMonthDays(int year, int month) {
    int days = DAYS_IN_MONTH[month - 1];
    if (month == 2 && isLeapYear(year)) {
        days = 29;
    }
    return days;
}

/**
 * 根据当前公历月份计算每日的农历，以整形数数组返回
 * 十进制高两位：农历月份
 * 十进制低两位：农历日期
 */
void getLunarMonthDays(int year, int month, int *result)
{
    if (year < LUNAR_SUPPORT_START_YEAR || year > LUNAR_SUPPORT_END_YEAR ||
        month < 1 || month > 12 || result == nullptr)
    {
        return;
    }

    LunarInternalInfo lunarInfo = extractLunarInfo(year);
    int currentMonthDays = getMonthDays(year, month);
    
    if (lunarInfo.newYearMonth > month)
    {
        // 还未到春节，需要根据前一年的日历数据计算（情况仅为一种：当前为一月份，而春节为二月份）
        int daysCount = lunarInfo.newYearDay - 1 + getMonthDays(year, 1);
        LunarInternalInfo lastLunarInfo = extractLunarInfo(year - 1);
        int isLargeMonthLast12 = (lastLunarInfo.data >> (7 + (lastLunarInfo.leapMonth > 0 ? 0 : 1))) & 0x1;
        int isLargeMonthLast11 = (lastLunarInfo.data >> (8 + (lastLunarInfo.leapMonth > 0 ? 0 : 1))) & 0x1;
        int begin = 29 + isLargeMonthLast12 + 29 + isLargeMonthLast11 - daysCount + 1;
        for (int i = 0; i < getMonthDays(year, 1); i++)
        {
            if (begin + i <= 29 + isLargeMonthLast11)
            {
                result[i] = 1100 + begin + i;
            }
            else
            {
                result[i] = 1200 + i + begin - 29 - isLargeMonthLast11;
            }
        }
    }
    else if (lunarInfo.newYearMonth == month)
    {
        // 当月春节
        LunarInternalInfo lastLunarInfo = extractLunarInfo(year - 1);
        int isLastLargeMonth = (lastLunarInfo.data >> (7 + (lastLunarInfo.leapMonth > 0 ? 0 : 1))) & 0x1;
        int lastLunarDayInMonth = 29 + isLastLargeMonth;
        // 新年的农历
        for (int i = 0; i <= currentMonthDays - lunarInfo.newYearDay; i++)
        {
            result[lunarInfo.newYearDay + i - 1] = 100 + i + 1;
        }
        // 陈年的农历
        for (int i = 0; i < lunarInfo.newYearDay - 1; i++)
        {
            result[i] = 1200 + lastLunarDayInMonth - lunarInfo.newYearDay + 2 + i;
        }
    }
    else
    {
        // 已过春节月份
        // 当前月份1号与春节的间隔天数
        int daysCount = -lunarInfo.newYearDay + 1;
        for (int i = lunarInfo.newYearMonth; i < month; i++)
        {
            daysCount += getMonthDays(year, i);
        }

        int lunarMonth = 0;
        int lunarDayInMonth = 0;
        while (1)
        {
            int isLargeMonth = (lunarInfo.data >> (19 - lunarMonth)) & 0x1;
            lunarDayInMonth = 29 + isLargeMonth;

            if (daysCount >= lunarDayInMonth)
            {
                daysCount -= lunarDayInMonth;
                lunarMonth++;
            }
            else
            {
                break;
            }
        }
        for (int i = 0; i < currentMonthDays; i++)
        {
            if (daysCount >= lunarDayInMonth)
            { // 进入下一个月
                daysCount -= lunarDayInMonth;
                lunarMonth++;
            }
            // lunarMonth + 1 为当前月的计数月份
            if (lunarInfo.leapMonth == 0 || lunarInfo.leapMonth >= lunarMonth + 1)
            {
                result[i] = (lunarMonth + 1) * 100 + daysCount + 1; // 无闰月或闰月未到
            }
            else if (lunarInfo.leapMonth == lunarMonth)
            {
                result[i] = -(lunarMonth * 100 + daysCount + 1); // 当月闰月
            }
            else
            {
                result[i] = lunarMonth * 100 + daysCount + 1; // 已过闰月
            }

            daysCount++;
        }
    }
}

/**
 * 农历计算函数
 * 输入：公历年、月、日
 * 输出：农历日期结构体
 */
LunarDate solarToLunar(int solarYear, int solarMonth, int solarDay)
{
    LunarDate lunarDate;

    // 完善的输入验证
    if (solarYear < LUNAR_SUPPORT_START_YEAR || solarYear > LUNAR_SUPPORT_END_YEAR)
    {
        // 超出年份范围，返回默认值
        lunarDate.year = solarYear;
        lunarDate.month = 1;
        lunarDate.day = 1;
        lunarDate.isLeap = false;
        return lunarDate;
    }

    if (solarMonth < 1 || solarMonth > 12)
    {
        // 月份无效
        lunarDate.year = solarYear;
        lunarDate.month = 1;
        lunarDate.day = 1;
        lunarDate.isLeap = false;
        return lunarDate;
    }

    int maxDayInMonth = getMonthDays(solarYear, solarMonth);
    if (solarDay < 1 || solarDay > maxDayInMonth)
    {
        // 日期无效
        lunarDate.year = solarYear;
        lunarDate.month = 1;
        lunarDate.day = 1;
        lunarDate.isLeap = false;
        return lunarDate;
    }

    // 计算该月每日的农历日期
    int lunarDays[31] = {0}; // 初始化数组
    getLunarMonthDays(solarYear, solarMonth, lunarDays);

    // 获取指定日期的农历日期
    int lunarValue = lunarDays[solarDay - 1];

    // 解析农历日期
    if (lunarValue < 0)
    {
        // 闰月
        lunarDate.year = solarYear;
        lunarDate.month = -lunarValue / 100;
        lunarDate.day = -lunarValue % 100;
        lunarDate.isLeap = true;
    }
    else if (lunarValue > 0)
    {
        // 普通月
        lunarDate.year = solarYear;
        lunarDate.month = lunarValue / 100;
        lunarDate.day = lunarValue % 100;
        lunarDate.isLeap = false;
    }
    else
    {
        // 计算失败，返回默认值
        lunarDate.year = solarYear;
        lunarDate.month = 1;
        lunarDate.day = 1;
        lunarDate.isLeap = false;
    }

    return lunarDate;
}

// 简化的农历月份和日期名称
const char *LUNAR_MONTHS[] = {
    "", "正月", "二月", "三月", "四月", "五月", "六月",
    "七月", "八月", "九月", "十月", "冬月", "腊月"};

const char *LUNAR_DAYS[] = {
    "", "初一", "初二", "初三", "初四", "初五",
    "初六", "初七", "初八", "初九", "初十",
    "十一", "十二", "十三", "十四", "十五",
    "十六", "十七", "十八", "十九", "二十",
    "廿一", "廿二", "廿三", "廿四", "廿五",
    "廿六", "廿七", "廿八", "廿九", "三十"};

/**
 * 获取农历日期字符串
 * 输入：公历年、月、日
 * 输出：农历日期字符串
 */
String getLunarDateString(int solarYear, int solarMonth, int solarDay)
{
    LunarDate lunar = solarToLunar(solarYear, solarMonth, solarDay);

    // 边界检查
    if (lunar.month < 1 || lunar.month > 12 || lunar.day < 1 || lunar.day > 30)
    {
        return "日期错误";
    }

    // 预估字符串长度并预分配空间
    String result;
    result.reserve(20); // 预分配足够空间避免多次重新分配
    
    if (lunar.isLeap)
    {
        result += "闰";
    }
    result += LUNAR_MONTHS[lunar.month];
    result += LUNAR_DAYS[lunar.day];

    return result;
}

/**
 * 获取天干地支日期字符串
 * 输入：公历年、月、日
 * 输出：天干地支日期字符串
 */
String getGanZhiDateString(int solarYear, int solarMonth, int solarDay)
{
    // 输入验证
    if (solarYear < LUNAR_SUPPORT_START_YEAR || solarYear > LUNAR_SUPPORT_END_YEAR ||
        solarMonth < 1 || solarMonth > 12 ||
        solarDay < 1 || solarDay > getMonthDays(solarYear, solarMonth))
    {
        return "日期错误";
    }

    // 计算年份的天干地支
    int yearGanIndex = getTianGan(solarYear);
    int yearZhiIndex = getDiZhi(solarYear);

    LunarDate lunarDate = solarToLunar(solarYear, solarMonth, solarDay);
    
    // 验证农历日期有效性
    if (lunarDate.month < 1 || lunarDate.month > 12)
    {
        return "农历转换错误";
    }
    
    // 计算月份的天干地支（简化算法）
    int yearBase = (solarYear % 5) * 2;
    int monthGanIndex = (yearBase + lunarDate.month + 3) % 10;
    int monthZhiIndex = lunarDate.month - 1; // 农历月份对应地支

    // 计算日期的天干地支（基于预定义的基准日期）
    // 计算日期的天干地支（基于1900年1月1日为庚戌日）
    // 使用更简单准确的算法
    int totalDays = 0;
    
    // 计算从1900年1月1日到目标日期的总天数
    for (int y = 1900; y < solarYear; y++) {
        totalDays += isLeapYear(y) ? 366 : 365;
    }
    
    for (int m = 1; m < solarMonth; m++) {
        totalDays += getMonthDays(solarYear, m);
    }
    
    totalDays += solarDay - 1; // 减1因为1月1日是第0天
    
    // 1900年1月1日是庚戌日，调整天干基准值以匹配预期结果
    // 如果预期乙未但得到辛未，说明天干需要向前调整6位，即从6调整为0
    int dayGanIndex = (totalDays + 0) % 10;  // 调整后的天干基准
    int dayZhiIndex = (totalDays + 10) % 12; // 戌在地支中的索引是10
    // 构造字符串：乙巳年（蛇年） 乙酉月 庚寅日
    String result;
    result.reserve(30); // 预分配足够空间
    
    result += TIANGAN_TEXT[yearGanIndex];
    result += DIZHI_TEXT[yearZhiIndex];
    result += "年（";
    result += SHENGXIAO_TEXT[yearZhiIndex];
    result += "） ";

    result += TIANGAN_TEXT[monthGanIndex];
    result += DIZHI_TEXT[(monthZhiIndex + LUNAR_MONTH_DIZHI_OFFSET) % 12];
    result += "月 ";

    result += TIANGAN_TEXT[dayGanIndex];
    result += DIZHI_TEXT[dayZhiIndex];
    result += "日";

    return result;
}

/**
 * 天干计算
 * 输入：年份
 * 输出：天干index（通过TIANGAN_TEXT获取天干文字）
 * 注意：实际使用时，需要考虑当天是春节前还是春节后，农历以大年初一为起点
 */
int getTianGan(int year)
{
    // 天干从甲开始，使用预定义的基准年
    return (year - TIANGAN_BASE_YEAR) % 10;
}

/**
 * 地支计算（与生肖同）
 * 输入：年份
 * 输出：地支index（通过DIZHI_TEXT获取地支文字）
 * 注意：实际使用时，需要考虑当天是春节前还是春节后，农历以大年初一为起点
 */
int getDiZhi(int year)
{
    // 地支从子开始，使用预定义的基准年
    return (year - DIZHI_BASE_YEAR) % 12;
}

/**
 * 判断是否为闰年
 * 输入：年份
 * 输出：是否为闰年
 * 闰年规则：
 * 1. 能被4整除但不能被100整除的年份是闰年
 * 2. 能被400整除的年份是闰年
 */
bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

/**
 * 计算从公元1年1月1日到指定日期的天数
 * 输入：年、月、日
 * 输出：天数
 */

/**
 * 优化的日期天数计算函数
 * 直接计算两个日期之间的天数差，避免从公元1年开始计算
 */
int daysSinceBaseDate(int year, int month, int day) {
    // 如果是基准日期，直接返回0
    if (year == GANZHI_BASE_YEAR && month == GANZHI_BASE_MONTH && day == GANZHI_BASE_DAY) {
        return 0;
    }
    
    // 简化的天数计算：基于年份差异和月份差异
    int yearDiff = year - GANZHI_BASE_YEAR;
    int daysDiff = yearDiff * 365 + yearDiff / 4 - yearDiff / 100 + yearDiff / 400;
    
    // 计算月份和日期的差异
    if (year == GANZHI_BASE_YEAR) {
        // 同年内的计算
        for (int m = GANZHI_BASE_MONTH; m < month; m++) {
            daysDiff += getMonthDays(year, m);
        }
        for (int m = month; m < GANZHI_BASE_MONTH; m++) {
            daysDiff -= getMonthDays(year, m);
        }
        daysDiff += day - GANZHI_BASE_DAY;
    } else {
        // 不同年份的计算
        // 基准年剩余天数
        for (int m = GANZHI_BASE_MONTH + 1; m <= 12; m++) {
            daysDiff += getMonthDays(GANZHI_BASE_YEAR, m);
        }
        daysDiff += getMonthDays(GANZHI_BASE_YEAR, GANZHI_BASE_MONTH) - GANZHI_BASE_DAY;
        
        // 目标年已过天数
        for (int m = 1; m < month; m++) {
            daysDiff += getMonthDays(year, m);
        }
        daysDiff += day;
        
        // 调整符号
        if (year < GANZHI_BASE_YEAR) {
            daysDiff = -daysDiff;
        }
    }
    
    return daysDiff;
}
