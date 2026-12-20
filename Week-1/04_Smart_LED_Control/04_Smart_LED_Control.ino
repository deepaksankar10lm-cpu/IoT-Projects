/*
  IoT Week 1 (PDF) Mini Project: Smart LED Control System
  Board: Arduino Uno

  Wiring:
    LED anode (+) -> 220 ohm resistor -> Arduino Pin 13
    LED cathode (-) -> GND
    Push button one side -> Arduino Pin 2
    Push button other side -> GND
    (INPUT_PULLUP is used, so no external resistor is needed for the button.
     Button pressed = LOW)

  Behaviour:
    - Each button press toggles the LED ON/OFF.
    - Serial Monitor also accepts: 1 = LED ON, 0 = LED OFF, B = Blink
*/
const int LED_PIN = 13;
const int BUTTON_PIN = 2;

bool ledState = false;
int lastButtonState = HIGH;

void setLed(bool on) {
  ledState = on;
  digitalWrite(LED_PIN, ledState ? HIGH : LOW);
  Serial.println(ledState ? "LED ON" : "LED OFF");
}

void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  Serial.begin(9600);
  Serial.println("Smart LED Control ready. Press button or send 1 / 0 / B");
}

void loop() {
  int buttonState = digitalRead(BUTTON_PIN);
  if (lastButtonState == HIGH && buttonState == LOW) {  // button pressed
    delay(50);  // debounce
    setLed(!ledState);
  }
  lastButtonState = buttonState;

  if (Serial.available()) {
    char cmd = Serial.read();
    if (cmd == '1') setLed(true);
    else if (cmd == '0') setLed(false);
    else if (cmd == 'B' || cmd == 'b') {
      for (int i = 0; i < 5; i++) {
        digitalWrite(LED_PIN, HIGH); delay(300);
        digitalWrite(LED_PIN, LOW);  delay(300);
      }
      setLed(ledState);
    }
  }
}
