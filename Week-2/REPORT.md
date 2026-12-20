# Week 2 — Sensors & Microcontrollers

**Student:** Deepak
**Mini Project:** Smart Environment Monitoring System

## Topics Covered
Arduino Programming Fundamentals, Temperature Sensor (DHT11/DHT22),
Ultrasonic Sensor, PIR Motion Sensor, Light Dependent Resistor (LDR),
Buzzer and Relay Modules, Serial Monitor Communication.

## Sensors Used This Week
| Sensor | Type | Measures | Arduino Pin |
|---|---|---|---|
| DHT11 | Digital | Temperature & humidity | Pin 4 |
| HC-SR04 Ultrasonic | Digital | Distance (2–400 cm) | Trig 9, Echo 10 |
| PIR | Digital | Motion (infrared) | Pin 2 |
| LDR | Analog | Light intensity | A0 |
| Water level sensor | Analog | Water level | A1 |

Actuators: LED (Pin 13), buzzer (Pin 8), relay module (for switching
fans/lights from a small Arduino signal).

## Assignments
1. **Temperature & humidity:** DHT11 readings printed every 2 seconds
   (`01_DHT11_Temperature_Humidity`).
2. **Distance measurement:** HC-SR04 sends an ultrasonic pulse; distance =
   pulse time × 0.034 / 2 cm (`02_Ultrasonic_Distance`).
3. **Motion detection:** PIR output goes HIGH when infrared motion is
   detected (`03_PIR_Motion_Detection`).
4. **Automatic night lamp:** LDR value below threshold (dark) turns the
   LED ON (`04_LDR_Automatic_Night_Lamp`).
5. **Buzzer alarm:** PIR motion triggers buzzer beeps + LED
   (`05_Buzzer_Alarm_System`).
6. **Serial Monitor data:** CSV format `Time,Temperature,Humidity,Light`
   for easy logging in Excel (`06_Sensor_Data_Serial_Monitor`).
7. **LED triggered by sensor input:** PIR motion / darkness switches the
   LED (`03`, `04`, `08`).
8. **Document sensor readings:** sample format below — replace with your
   own readings and screenshots.

| Time | Temperature (°C) | Humidity (%) | Light | Status |
|---|---|---|---|---|
| 5000 ms | 31.2 | 64 | 520 | NORMAL |
| 10000 ms | 31.4 | 63 | 515 | NORMAL |
| 15000 ms | 36.0 | 58 | 600 | ALERT |

*Sample format only.*

## Practice
- **Water level monitoring** (`07`): analog level sensor, LED + buzzer at 90%.
- **Smart room lighting** (`08`): light ON only when dark AND motion detected.
- **Motion detection alarm** (`05`): PIR + buzzer + LED.
- **Smart parking sensor** (`09`): green LED = slot free, red LED + buzzer =
  vehicle close.
- **Object detection** (`09`): ultrasonic distance below threshold detects
  an object.

## Mini Project: Smart Environment Monitoring System
**Aim:** Monitor temperature, humidity and light continuously, log the
sensor data, and give alert notifications when values cross safe limits.

**Features:** Temperature Monitoring, Humidity Monitoring, Sensor Data
Logging, Alert Notifications.

**Components:** Arduino Uno, DHT11, LDR, 10k ohm resistor, LED, 220 ohm
resistor, buzzer, breadboard, jumper wires.

**Circuit:**
- DHT11: VCC→5V, GND→GND, DATA→Pin 4
- LDR: 5V→LDR→A0→10k ohm→GND
- LED: Pin 13 through 220 ohm to GND
- Buzzer: (+)→Pin 8, (−)→GND

**Working:** Every 5 seconds the Arduino reads temperature, humidity and
light, prints a CSV log line on the Serial Monitor, and checks the alert
limits (temperature ≥ 35 °C or ≤ 15 °C; humidity ≥ 85% or ≤ 30%). On an
alert, the LED lights and the buzzer beeps twice, and the log status
changes to ALERT.

**Cloud version:** `11_ESP32_ThingSpeak_Cloud_Version` does the same job
on an ESP32, sending data to a ThingSpeak dashboard over MQTT with email
alerts for extreme values.

**Conclusion:** The Smart Environment Monitoring System demonstrates
complete sensor interfacing: reading digital and analog sensors, logging
data through the Serial Monitor, and generating alerts with actuators —
the core building blocks of real IoT monitoring systems.

## Viva Questions & Answers
- **DHT11 vs DHT22?** DHT22 is more accurate and has a wider range;
  DHT11 is cheaper and enough for basic projects.
- **How does HC-SR04 measure distance?** It sends an ultrasonic pulse and
  measures the echo return time; distance = time × speed of sound / 2.
- **What does a PIR sensor detect?** Changes in infrared radiation from
  moving warm bodies, e.g. people.
- **Why use a relay module?** To switch high-power loads (fan, bulb) using
  a small Arduino signal, with electrical isolation.
- **What is data logging?** Recording sensor values over time, here as CSV
  through the Serial Monitor, for later analysis and graphs.

## Platform Mini Project: Predictive Maintenance (AI & ML for IoT Data)
Create a predictive maintenance system: collect vibration/temperature
data from sensors, train an ML model to detect anomalies, and build a
Python dashboard that alerts when equipment might fail.
Code: `12_Predictive_Maintenance_AI_ML/`

- 1 week of hourly sensor data (168 readings) cleaned/preprocessed with
  Pandas (missing values interpolated, duplicates removed).
- Anomaly detection: Isolation Forest (scikit-learn) — 9 anomalies found
  in the demonstration dataset.
- Linear regression (time trend + daily cycle) predicts the next
  24 hours of temperature.
- Matplotlib chart: predictions vs actual readings with anomalies marked
  (`predictions_vs_actual.png`).
- Streamlit Python dashboard (`dashboard.py`) shows live metrics,
  charts, anomalous readings and failure alerts.
- Data note: demonstration data is simulated; replace `sensor_data.csv`
  with real ESP32/Arduino readings to use live sensor data.
