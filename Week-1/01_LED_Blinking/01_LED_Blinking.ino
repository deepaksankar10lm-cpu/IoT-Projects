// Week 1 Assignment 5: LED Blinking Circuit using Arduino
// LED anode (+) -> 220 ohm resistor -> Pin 13 ; LED cathode (-) -> GND
const int LED_PIN = 13;
void setup() { pinMode(LED_PIN, OUTPUT); }
void loop() {
  digitalWrite(LED_PIN, HIGH); delay(1000);  // LED ON for 1 second
  digitalWrite(LED_PIN, LOW);  delay(1000);  // LED OFF for 1 second
}
