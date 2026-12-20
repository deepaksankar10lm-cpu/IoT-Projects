// Week 1 Practice 3: Smart Doorbell Concept
// Push button -> Pin 2 to GND (INPUT_PULLUP)
// Buzzer (+) -> Pin 8, Buzzer (-) -> GND
// LED -> Pin 13 through 220 ohm resistor to GND
const int BUTTON_PIN = 2, BUZZER_PIN = 8, LED_PIN = 13;
void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(9600);
}
void loop() {
  if (digitalRead(BUTTON_PIN) == LOW) {   // visitor pressed the bell
    Serial.println("Visitor at the door!");
    for (int i = 0; i < 2; i++) {         // ding-dong
      digitalWrite(LED_PIN, HIGH);
      tone(BUZZER_PIN, 880, 300); delay(350);
      tone(BUZZER_PIN, 659, 400); delay(450);
      digitalWrite(LED_PIN, LOW);
    }
    delay(1000);  // avoid repeated ringing
  }
}
