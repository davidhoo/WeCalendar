#include "weather_handler.h"
#include "wifi_handler.h"
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <WiFi.h>

// 高德地图API配置
const char* weatherHost = "restapi.amap.com";
const char* weatherKey = "b4bed4011e9375d01423a45fba58e836";
const char* weatherCity = "110108"; // 北京市海淀区

// 获取天气数据
bool fetchWeatherData(WeatherInfo& weatherInfo) {
  // 检查WiFi连接状态
  if (!isWiFiConnected()) {
    Serial.println("WiFi not connected, cannot fetch weather data");
    return false;
  }

  // 构建API请求URL
  String url = "http://" + String(weatherHost) + "/v3/weather/weatherInfo?key=" + 
               String(weatherKey) + "&city=" + String(weatherCity) + "&extensions=base&output=JSON";
  
  Serial.println("Fetching weather data from: " + url);
  
  // 创建HTTP客户端
  HTTPClient http;
  http.begin(url);
  http.setTimeout(5000); // 5秒超时
  
  // 发送HTTP GET请求
  int httpResponseCode = http.GET();
  
  if (httpResponseCode == 200) {
    // 获取响应内容
    String payload = http.getString();
    Serial.println("Weather data received: " + payload);
    
    // 解析JSON数据
    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, payload);
    
    if (error) {
      Serial.print("JSON parsing failed: ");
      Serial.println(error.c_str());
      http.end();
      return false;
    }
    
    // 检查API响应状态
    int status = doc["status"];
    if (status != 1) {
      Serial.println("API response status error");
      http.end();
      return false;
    }
    
    // 提取天气信息
    JsonObject liveWeather = doc["lives"][0];
    weatherInfo.weather = liveWeather["weather"].as<String>();
    weatherInfo.temperature = liveWeather["temperature"].as<String>();
    weatherInfo.winddirection = liveWeather["winddirection"].as<String>();
    weatherInfo.windpower = liveWeather["windpower"].as<String>();
    weatherInfo.humidity = liveWeather["humidity"].as<String>();
    
    http.end();
    return true;
  } else {
    Serial.print("HTTP request failed, error code: ");
    Serial.println(httpResponseCode);
    http.end();
    return false;
  }
}