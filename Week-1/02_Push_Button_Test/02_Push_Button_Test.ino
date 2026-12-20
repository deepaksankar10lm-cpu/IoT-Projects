// Week 1 Assignment 6: Connect and Test a Push Button with Arduino
// Button: one side -> Pin 2, other side -> GND (INPUT_PULLUP, pressed = LOW)
// LED: Pin 13 through 220 ohm resistor to GND
const int BUTTON_PIN = 2;
const int LED_PIN = 13;
void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(9600);
  Serial.println("Push Button Test ready");
}
void loop() {
  int state = digitalRead(BUTTON_PIN);
  if (state == LOW) {
    digitalWrite(LED_PIN, HIGH);
    Serial.println("Button PRESSED - LED ON");
  } else {
    digitalWrite(LED_PIN, LOW);
    Serial.println("Button RELEASED - LED OFF");
  }
  delay(200);
}
