// Week 3 Practice: IoT Data Logger (ESP32 + DHT11)
// Logs timestamped CSV readings on Serial Monitor and uploads to ThingSpeak.
// DHT11 DATA -> GPIO 4. Fill Wi-Fi and ThingSpeak Write API Key below.
#include <WiFi.h>
#include <HTTPClient.h>
#include <DHT.h>
const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const char* WRITE_API_KEY = "YOUR_THINGSPEAK_WRITE_API_KEY";
#define DHTPIN 4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);
unsigned long readingNo = 0;
void setup() {
  Serial.begin(115200); dht.begin();
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.println("\nReading,Time(ms),Temperature(C),Humidity(%)");
}
void loop() {
  float t = dht.readTemperature(), h = dht.readHumidity();
  if (!isnan(t) && !isnan(h)) {
    readingNo++;
    Serial.printf("%lu,%lu,%.1f,%.1f\n", readingNo, millis(), t, h);
    if (WiFi.status() == WL_CONNECTED) {
      HTTPClient http;
      String url = "https://api.thingspeak.com/update?api_key=" + String(WRITE_API_KEY)
                 + "&field1=" + String(t,1) + "&field2=" + String(h,1);
      http.begin(url); http.GET(); http.end();
    }
  }
  delay(20000);
}
