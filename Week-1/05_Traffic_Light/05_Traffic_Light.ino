// Week 1 Practice 1: Traffic Light System
// Red LED -> Pin 13, Yellow LED -> Pin 12, Green LED -> Pin 11
// Each LED through a 220 ohm resistor to GND
const int RED = 13, YELLOW = 12, GREEN = 11;
void setup() {
  pinMode(RED, OUTPUT); pinMode(YELLOW, OUTPUT); pinMode(GREEN, OUTPUT);
}
void loop() {
  digitalWrite(RED, HIGH);    delay(3000); digitalWrite(RED, LOW);
  digitalWrite(GREEN, HIGH);  delay(3000); digitalWrite(GREEN, LOW);
  digitalWrite(YELLOW, HIGH); delay(1000); digitalWrite(YELLOW, LOW);
}
