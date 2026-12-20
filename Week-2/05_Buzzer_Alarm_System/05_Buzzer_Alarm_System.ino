// Week 2 Assignment 5: Buzzer Alarm System (PIR + Buzzer + LED)
// Wiring: PIR OUT->Pin 2, Buzzer (+)->Pin 8, LED->Pin 13
const int PIR_PIN = 2, BUZZER_PIN = 8, LED_PIN = 13;
void setup() {
  pinMode(PIR_PIN, INPUT); pinMode(BUZZER_PIN, OUTPUT); pinMode(LED_PIN, OUTPUT);
  Serial.begin(9600); Serial.println("Buzzer Alarm System Ready"); delay(5000);
}
void loop() {
  if (digitalRead(PIR_PIN) == HIGH) {
    Serial.println("ALERT: Motion detected - alarm ON");
    digitalWrite(LED_PIN, HIGH);
    tone(BUZZER_PIN, 1000, 500); delay(600);
    tone(BUZZER_PIN, 1000, 500); delay(600);
    digitalWrite(LED_PIN, LOW);
  }
}
