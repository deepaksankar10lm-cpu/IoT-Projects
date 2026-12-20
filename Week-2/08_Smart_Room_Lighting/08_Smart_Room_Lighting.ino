// Week 2 Practice 2: Smart Room Lighting System (PIR + LDR)
// Light turns ON only when it is dark AND motion is detected.
// PIR OUT->Pin 2, LDR->A0, LED/Relay->Pin 13
const int PIR_PIN = 2, LDR_PIN = A0, LED_PIN = 13;
void setup() {
  pinMode(PIR_PIN, INPUT); pinMode(LED_PIN, OUTPUT); Serial.begin(9600); delay(5000);
}
void loop() {
  bool dark = analogRead(LDR_PIN) < 400;
  bool motion = digitalRead(PIR_PIN) == HIGH;
  digitalWrite(LED_PIN, (dark && motion) ? HIGH : LOW);
  Serial.print("Dark: "); Serial.print(dark);
  Serial.print("  Motion: "); Serial.println(motion);
  delay(500);
}
