// Week 2 Assignment 3 & 7: Detect Motion using PIR Sensor, Trigger LED
// Wiring: PIR VCC->5V, GND->GND, OUT->Pin 2 ; LED->Pin 13 (220 ohm to GND)
const int PIR_PIN = 2, LED_PIN = 13;
void setup() {
  pinMode(PIR_PIN, INPUT); pinMode(LED_PIN, OUTPUT);
  Serial.begin(9600); Serial.println("PIR Motion Detection - warming up...");
  delay(5000);
}
void loop() {
  if (digitalRead(PIR_PIN) == HIGH) {
    digitalWrite(LED_PIN, HIGH); Serial.println("Motion Detected!");
  } else {
    digitalWrite(LED_PIN, LOW); Serial.println("No Motion");
  }
  delay(500);
}
