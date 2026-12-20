// Week 2 Assignment 2: Measure Distance using Ultrasonic Sensor (HC-SR04)
// Wiring: VCC->5V, GND->GND, Trig->Pin 9, Echo->Pin 10
const int TRIG_PIN = 9, ECHO_PIN = 10;
void setup() {
  pinMode(TRIG_PIN, OUTPUT); pinMode(ECHO_PIN, INPUT);
  Serial.begin(9600); Serial.println("Ultrasonic Distance Measurement");
}
void loop() {
  digitalWrite(TRIG_PIN, LOW); delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH);
  float distance = duration * 0.034 / 2;  // cm
  Serial.print("Distance: "); Serial.print(distance); Serial.println(" cm");
  delay(500);
}
