#include "wifi_handler.h"
#include <WiFi.h>

// WiFi配置
const char* targetSSID = "Sina Plaza Office";
const char* password = "urtheone";

// 连接WiFi
bool connectToWiFi() {
  Serial.println("Connecting to WiFi...");
  WiFi.begin(targetSSID, password);
  
  unsigned long startAttemptTime = millis();
  
  // 连接最多等待10秒
  while (WiFi.status() != WL_CONNECTED && millis() - startAttemptTime < 10000) {
    delay(1000);
    Serial.print(".");
  }
  
  Serial.println();
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("WiFi connected!");
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
    return true;
  } else {
    Serial.println("Failed to connect to WiFi");
    return false;
  }
}

// 扫描WiFi并连接到目标网络
bool scanAndConnectToWiFi() {
  Serial.println("Scanning WiFi networks...");
  
  int n = WiFi.scanNetworks();
  Serial.println("Scan done");
  
  if (n == 0) {
    Serial.println("No WiFi networks found");
    return false;
  } else {
    Serial.print(n);
    Serial.println(" networks found");
    
    for (int i = 0; i < n; ++i) {
      // 打印找到的网络信息
      Serial.print(i + 1);
      Serial.print(": ");
      Serial.print(WiFi.SSID(i));
      Serial.print(" (");
      Serial.print(WiFi.RSSI(i));
      Serial.print(")");
      Serial.println((WiFi.encryptionType(i) == WIFI_AUTH_OPEN) ? " " : "*");
      delay(10);
      
      // 检查是否找到目标网络
      if (WiFi.SSID(i) == targetSSID) {
        Serial.print("Found target network: ");
        Serial.println(targetSSID);
        return connectToWiFi();
      }
    }
  }
  
  Serial.print("Target network ");
  Serial.print(targetSSID);
  Serial.println(" not found");
  return false;
}

// 检查WiFi连接状态
bool isWiFiConnected() {
  return WiFi.status() == WL_CONNECTED;
}