/*
  Week 2 Mini Project: Smart Environment Monitoring System
  Board: Arduino Uno
  Features: Temperature Monitoring, Humidity Monitoring,
            Sensor Data Logging, Alert Notifications

  Wiring:
    DHT11: VCC->5V, GND->GND, DATA->Pin 4
    LDR:   5V->LDR->A0->10k ohm->GND
    LED:   Pin 13 through 220 ohm resistor to GND (alert indicator)
    Buzzer: (+) -> Pin 8, (-) -> GND (alert sound)

  Data logging: Serial Monitor prints CSV lines every 5 seconds.
  Copy them into Excel / Google Sheets to log and graph the data.
  Library: DHT sensor library by Adafruit (+ Adafruit Unified Sensor)
*/
#include <DHT.h>
#define DHTPIN 4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

const int LDR_PIN = A0, LED_PIN = 13, BUZZER_PIN = 8;

// Alert limits - change if needed
const float TEMP_HIGH = 35.0, TEMP_LOW = 15.0;
const float HUM_HIGH = 85.0, HUM_LOW = 30.0;

void setup() {
  pinMode(LED_PIN, OUTPUT); pinMode(BUZZER_PIN, OUTPUT);
  Serial.begin(9600); dht.begin();
  Serial.println("Smart Environment Monitoring System");
  Serial.println("Time(ms),Temperature(C),Humidity(%),Light,Status");
}

void loop() {
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();
  int light = analogRead(LDR_PIN);

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("ERROR: Failed to read from DHT11 sensor!");
    delay(2000); return;
  }

  bool alert = (temperature >= TEMP_HIGH || temperature <= TEMP_LOW ||
                humidity >= HUM_HIGH || humidity <= HUM_LOW);

  // Sensor data logging (CSV format)
  Serial.print(millis()); Serial.print(",");
  Serial.print(temperature, 1); Serial.print(",");
  Serial.print(humidity, 1); Serial.print(",");
  Serial.print(light); Serial.print(",");
  Serial.println(alert ? "ALERT" : "NORMAL");

  // Alert notification
  if (alert) {
    digitalWrite(LED_PIN, HIGH);
    tone(BUZZER_PIN, 1200, 400); delay(500);
    tone(BUZZER_PIN, 1200, 400); delay(500);
    digitalWrite(LED_PIN, LOW);
  }
  delay(5000);  // log every 5 seconds
}
