// Week 2 Assignment 4: Automatic Night Lamp using LDR
// Wiring: 5V->LDR->A0->10k ohm->GND ; LED->Pin 13 (220 ohm to GND)
const int LDR_PIN = A0, LED_PIN = 13;
const int DARK_THRESHOLD = 400;  // adjust from Serial Monitor values
void setup() { pinMode(LED_PIN, OUTPUT); Serial.begin(9600); }
void loop() {
  int light = analogRead(LDR_PIN);
  Serial.print("Light value: "); Serial.println(light);
  digitalWrite(LED_PIN, light < DARK_THRESHOLD ? HIGH : LOW);  // dark = lamp ON
  delay(500);
}
