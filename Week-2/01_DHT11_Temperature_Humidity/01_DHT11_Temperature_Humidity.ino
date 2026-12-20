// Week 2 Assignment 1 & 6: Read Temperature and Humidity (DHT11)
// Wiring: DHT11 VCC->5V, GND->GND, DATA->Pin 4
// Library: DHT sensor library by Adafruit (+ Adafruit Unified Sensor)
#include <DHT.h>
#define DHTPIN 4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);
void setup() { Serial.begin(9600); dht.begin(); Serial.println("DHT11 Sensor Started"); }
void loop() {
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();
  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("Failed to read from DHT11 sensor!");
  } else {
    Serial.print("Temperature: "); Serial.print(temperature); Serial.print(" C   ");
    Serial.print("Humidity: "); Serial.print(humidity); Serial.println(" %");
  }
  delay(2000);
}
