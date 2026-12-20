# Week 1 — Introduction to IoT & Electronics Basics

**Student:** Deepak
**Mini Project:** Smart LED Control System

## Topics Covered
Introduction to IoT, Applications of IoT, IoT Architecture, Sensors and
Actuators, Arduino Basics, Digital and Analog Signals, Breadboards and
Circuit Design.

## Assignment 1: 10 Real-World IoT Applications
1. Smart Home — lights/fans controlled by app or voice
2. Smart Agriculture — soil-moisture based automatic irrigation
3. Healthcare — remote patient health monitoring
4. Smart City — smart traffic and street lighting
5. Industrial IoT — machine monitoring and predictive maintenance
6. Smart Vehicles — GPS tracking and vehicle diagnostics
7. Weather Monitoring — temperature/humidity stations
8. Smart Energy — smart meters and energy saving
9. Asset Tracking — tracking goods and vehicles
10. Smart Parking — finding free parking slots

## Assignment 2: Common Sensors Used in IoT
| Sensor | Measures / Use |
|---|---|
| DHT11 / DHT22 | Temperature and humidity |
| LDR | Light intensity |
| PIR | Motion detection |
| HC-SR04 Ultrasonic | Distance |
| MQ-2 | Gas and smoke |
| Soil Moisture | Soil water level |
| BMP280 | Air pressure |
| IR Sensor | Object / obstacle detection |

Actuators include LEDs, buzzers, relays, servo motors and DC motors.

## Assignment 3: Architecture of an IoT System
```
Perception Layer  ->  Network Layer  ->  Processing Layer  ->  Application Layer
(Sensors &            (Wi-Fi / MQTT /     (Cloud / Server)      (Dashboard /
 Actuators)            HTTP)                                     Mobile App)
```
- **Perception layer:** sensors collect data, actuators perform actions.
- **Network layer:** Wi-Fi, Bluetooth, MQTT or HTTP transfers the data.
- **Processing layer:** cloud/server stores and analyzes data.
- **Application layer:** dashboard or mobile app shows results to the user.

## Assignment 4: Analog vs Digital Signals
| Analog Signal | Digital Signal |
|---|---|
| Continuous values | Discrete values (0 or 1) |
| Example: LDR, potentiometer | Example: push button |
| `analogRead()` — 0 to 1023 on Arduino Uno | `digitalRead()` — HIGH or LOW |
| Voltage varies smoothly, e.g. 0–5 V | Only two states: ON/OFF |

## Assignments 5–7: Arduino Practicals
- **Assignment 5 — LED Blinking:** LED through 220 ohm resistor to Pin 13,
  ON/OFF every 1 second. Code: `01_LED_Blinking/`
- **Assignment 6 — Push Button Test:** button between Pin 2 and GND using
  `INPUT_PULLUP` (pressed = LOW). Code: `02_Push_Button_Test/`
- **Assignment 7 — Sensor Reading:** LDR voltage divider on A0, values
  printed on Serial Monitor, LED turns ON in darkness.
  Code: `03_Sensor_Reading/`
- **Assignment 8 — Documentation:** hardware photos and Arduino IDE /
  Serial Monitor screenshots to be added.

## Practice
- Traffic light system — `05_Traffic_Light/`
- LED pattern controller — `06_LED_Pattern_Controller/`
- Smart doorbell concept — `07_Smart_Doorbell/`
- Arduino boards: Uno (beginner), Nano (compact), Mega (more pins),
  ESP32 (built-in Wi-Fi).
- Smart-home sensors: PIR (security), DHT (climate), LDR (lighting),
  MQ-2 (gas safety).

## Mini Project: Smart LED Control System
**Aim:** Control an LED ON/OFF using a push button input and Arduino
programming, demonstrating circuit design and digital input/output.

**Features:** LED ON/OFF control, push button input, breadboard circuit
design, Arduino programming, plus Serial Monitor control
(`1` = ON, `0` = OFF, `B` = Blink).

**Components:** Arduino Uno, LED, 220 ohm resistor, push button,
breadboard, jumper wires, USB cable.

**Circuit:**
- LED anode → 220 ohm resistor → Pin 13; LED cathode → GND
- Push button: one side → Pin 2, other side → GND (`INPUT_PULLUP`)

**Working:** The Arduino checks the push button continuously. Each press
(pin goes LOW) toggles the LED state, with a 50 ms debounce delay.

**Expected output:** press once → LED ON; press again → LED OFF.

**Conclusion:** The Smart LED Control System covers the Week 1 basics —
digital input, digital output, breadboard circuit design and Arduino
programming — the foundation for later IoT projects where the same LED
can be controlled through Wi-Fi and cloud dashboards.

Code: `04_Smart_LED_Control/04_Smart_LED_Control.ino`
