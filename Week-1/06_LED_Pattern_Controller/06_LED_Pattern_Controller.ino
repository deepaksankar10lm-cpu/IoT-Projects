// Week 1 Practice 2: LED Pattern Controller
// 4 LEDs on Pins 10, 11, 12, 13 (each through 220 ohm resistor to GND)
const int leds[] = {10, 11, 12, 13};
const int COUNT = 4;
void setup() { for (int i = 0; i < COUNT; i++) pinMode(leds[i], OUTPUT); }
void loop() {
  // Pattern 1: running light left to right
  for (int i = 0; i < COUNT; i++) {
    digitalWrite(leds[i], HIGH); delay(200); digitalWrite(leds[i], LOW);
  }
  // Pattern 2: running light right to left
  for (int i = COUNT - 1; i >= 0; i--) {
    digitalWrite(leds[i], HIGH); delay(200); digitalWrite(leds[i], LOW);
  }
  // Pattern 3: all blink together
  for (int n = 0; n < 3; n++) {
    for (int i = 0; i < COUNT; i++) digitalWrite(leds[i], HIGH);
    delay(300);
    for (int i = 0; i < COUNT; i++) digitalWrite(leds[i], LOW);
    delay(300);
  }
}
