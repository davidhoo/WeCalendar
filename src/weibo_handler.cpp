#include "weibo_handler.h"
#include "wifi_handler.h"
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <WiFi.h>

// 获取微博热门数据
bool fetchWeiboData(WeiboInfo& weiboInfo) {
  // 检查WiFi连接状态
  if (!isWiFiConnected()) {
    Serial.println("WiFi not connected, cannot fetch weibo data");
    return false;
  }

  // 微博热门API URL
  const char* weiboUrl = "https://ai.intra.weibo.com/api/v1/dify/v1/workflows/run";
  
  Serial.println("Fetching weibo data from: " + String(weiboUrl));
  
  // 创建HTTP客户端
  HTTPClient http;
  http.begin(weiboUrl);
  http.setTimeout(10000); // 10秒超时
  
  // 设置请求头
  http.addHeader("Authorization", "Bearer app-7mMmweTH9rHxHSY0ZIlYs0hq");
  http.addHeader("Content-Type", "application/json");
  
  // 请求体数据
  String requestBody = "{\"inputs\": {}, \"response_mode\": \"blocking\", \"user\": \"abc-123\"}";
  
  // 发送HTTP POST请求
  int httpResponseCode = http.POST(requestBody);
  
  if (httpResponseCode == 200) {
    // 获取响应内容
    String payload = http.getString();
    Serial.println("Weibo data received: " + payload);
    
    // 解析JSON数据
    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, payload);
    
    if (error) {
      Serial.print("JSON parsing failed: ");
      Serial.println(error.c_str());
      http.end();
      return false;
    }
    
    // 提取微博热门内容
    weiboInfo.content = doc["data"]["outputs"]["text"].as<String>();
    
    http.end();
    return true;
  } else {
    Serial.print("HTTP request failed, error code: ");
    Serial.println(httpResponseCode);
    http.end();
    return false;
  }
}