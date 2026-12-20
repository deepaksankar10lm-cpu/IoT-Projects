/*
  Backup version (HTTP) - use this only if MQTT credentials are not working.
  ESP32 + DHT11 -> ThingSpeak using the channel Write API Key.
  Wiring: DHT11 VCC->3V3, GND->GND, DATA->GPIO 4
  Library: DHT sensor library by Adafruit (+ Adafruit Unified Sensor)
*/
#include <WiFi.h>
#include <HTTPClient.h>
#include <DHT.h>

const char* WIFI_SSID     = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const char* WRITE_API_KEY = "YOUR_THINGSPEAK_WRITE_API_KEY";

#define DHTPIN 4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);
  dht.begin();
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.println("\nWiFi connected");
}

void loop() {
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();
  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("Failed to read from DHT11 sensor!");
    delay(2000);
    return;
  }
  int alert = (temperature >= 35.0 || temperature <= 15.0 ||
               humidity >= 85.0 || humidity <= 30.0) ? 1 : 0;

  Serial.printf("Temperature: %.1f C  Humidity: %.1f %%  Alert: %d\n",
                temperature, humidity, alert);

  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    String url = "https://api.thingspeak.com/update?api_key=" + String(WRITE_API_KEY) +
                 "&field1=" + String(temperature, 1) +
                 "&field2=" + String(humidity, 1) +
                 "&field3=" + String(alert);
    http.begin(url);
    int code = http.GET();
    Serial.print("ThingSpeak response code: ");
    Serial.println(code);  // 200 = success
    http.end();
  }
  delay(20000);
}
