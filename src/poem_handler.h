#ifndef POEM_HANDLER_H
#define POEM_HANDLER_H

#include <Arduino.h>

// 诗词信息结构体
struct PoemInfo {
  String content;
  String origin;
  String author;
  String category;
};

// 函数声明
bool fetchPoemData(PoemInfo& poemInfo);

#endif