// Week 3 Assignment 1: Connect ESP32 to Wi-Fi
#include <WiFi.h>
const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
void setup() {
  Serial.begin(115200);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.println("\nWi-Fi connected!");
  Serial.print("IP address: "); Serial.println(WiFi.localIP());
  Serial.print("Signal strength (RSSI): "); Serial.print(WiFi.RSSI()); Serial.println(" dBm");
}
void loop() {
  if (WiFi.status() != WL_CONNECTED) { Serial.println("Wi-Fi lost, reconnecting..."); WiFi.reconnect(); delay(5000); }
  delay(10000);
}
