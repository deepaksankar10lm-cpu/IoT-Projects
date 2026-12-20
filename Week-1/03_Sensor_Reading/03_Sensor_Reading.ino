// Week 1 Assignment 7: Read Sensor Values using Arduino IDE
// LDR (light sensor) voltage divider:
//   5V -> LDR -> A0 -> 10k ohm resistor -> GND
// LED on Pin 13 turns ON automatically when it is dark.
const int LDR_PIN = A0;
const int LED_PIN = 13;
const int DARK_THRESHOLD = 400;  // adjust based on your Serial Monitor values
void setup() {
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(9600);
  Serial.println("LDR Sensor Reading started");
}
void loop() {
  int lightValue = analogRead(LDR_PIN);  // 0 to 1023
  Serial.print("Light value: ");
  Serial.println(lightValue);
  digitalWrite(LED_PIN, lightValue < DARK_THRESHOLD ? HIGH : LOW);
  delay(500);
}
