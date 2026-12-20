// Week 2 Practice 4 & 5: Smart Parking / Object Detection (HC-SR04)
// Trig->Pin 9, Echo->Pin 10, Green LED->Pin 12, Red LED->Pin 13, Buzzer->Pin 8
const int TRIG_PIN = 9, ECHO_PIN = 10, GREEN = 12, RED = 13, BUZZER = 8;
void setup() {
  pinMode(TRIG_PIN, OUTPUT); pinMode(ECHO_PIN, INPUT);
  pinMode(GREEN, OUTPUT); pinMode(RED, OUTPUT); pinMode(BUZZER, OUTPUT);
  Serial.begin(9600);
}
void loop() {
  digitalWrite(TRIG_PIN, LOW); delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  float distance = pulseIn(ECHO_PIN, HIGH) * 0.034 / 2;
  Serial.print("Distance: "); Serial.print(distance); Serial.println(" cm");
  if (distance < 15) {           // vehicle/object too close - slot occupied
    digitalWrite(RED, HIGH); digitalWrite(GREEN, LOW); tone(BUZZER, 1500, 200);
  } else {                        // slot free
    digitalWrite(GREEN, HIGH); digitalWrite(RED, LOW);
  }
  delay(500);
}
