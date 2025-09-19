#include "poem_handler.h"
#include "wifi_handler.h"
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <WiFi.h>

// 获取诗词数据
bool fetchPoemData(PoemInfo& poemInfo) {
  // 检查WiFi连接状态
  if (!isWiFiConnected()) {
    Serial.println("WiFi not connected, cannot fetch poem data");
    return false;
  }

  // 诗词API URL
  const char* poemUrl = "https://v1.jinrishici.com/all.json";
  
  Serial.println("Fetching poem data from: " + String(poemUrl));
  
  // 创建HTTP客户端
  HTTPClient http;
  http.begin(poemUrl);
  http.setTimeout(5000); // 5秒超时
  
  // 发送HTTP GET请求
  int httpResponseCode = http.GET();
  
  if (httpResponseCode == 200) {
    // 获取响应内容
    String payload = http.getString();
    Serial.println("Poem data received: " + payload);
    
    // 解析JSON数据
    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, payload);
    
    if (error) {
      Serial.print("JSON parsing failed: ");
      Serial.println(error.c_str());
      http.end();
      return false;
    }
    
    // 提取诗词信息
    poemInfo.content = doc["content"].as<String>();
    poemInfo.origin = doc["origin"].as<String>();
    poemInfo.author = doc["author"].as<String>();
    poemInfo.category = doc["category"].as<String>();
    
    http.end();
    return true;
  } else {
    Serial.print("HTTP request failed, error code: ");
    Serial.println(httpResponseCode);
    http.end();
    return false;
  }
}