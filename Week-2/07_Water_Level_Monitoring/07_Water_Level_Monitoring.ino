// Week 2 Practice 1: Water Level Monitoring System
// Water level sensor: VCC->5V, GND->GND, Signal->A1
// LED (Pin 13) = full warning, Buzzer (Pin 8) = overflow alarm
const int LEVEL_PIN = A1, LED_PIN = 13, BUZZER_PIN = 8;
void setup() {
  pinMode(LED_PIN, OUTPUT); pinMode(BUZZER_PIN, OUTPUT); Serial.begin(9600);
}
void loop() {
  int level = analogRead(LEVEL_PIN);
  int percent = map(level, 0, 700, 0, 100);  // calibrate for your sensor
  percent = constrain(percent, 0, 100);
  Serial.print("Water level: "); Serial.print(percent); Serial.println(" %");
  if (percent >= 90) { digitalWrite(LED_PIN, HIGH); tone(BUZZER_PIN, 1200, 300); }
  else digitalWrite(LED_PIN, LOW);
  delay(1000);
}
