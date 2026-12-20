// Week 2 Assignment 6: Display Sensor Data on Serial Monitor
// DHT11 DATA->Pin 4, LDR->A0. Output is CSV format for data logging:
// Time(ms),Temperature(C),Humidity(%),Light
#include <DHT.h>
#define DHTPIN 4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);
void setup() {
  Serial.begin(9600); dht.begin();
  Serial.println("Time(ms),Temperature(C),Humidity(%),Light");
}
void loop() {
  float t = dht.readTemperature(), h = dht.readHumidity();
  int light = analogRead(A0);
  if (!isnan(t) && !isnan(h)) {
    Serial.print(millis()); Serial.print(",");
    Serial.print(t); Serial.print(",");
    Serial.print(h); Serial.print(",");
    Serial.println(light);
  }
  delay(2000);
}
