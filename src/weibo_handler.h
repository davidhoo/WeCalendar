#ifndef WEIBO_HANDLER_H
#define WEIBO_HANDLER_H

#include <Arduino.h>

// 微博热门内容结构体
struct WeiboInfo {
  String content;  // 微博热门内容
};

// 函数声明
bool fetchWeiboData(WeiboInfo& weiboInfo);

#endif