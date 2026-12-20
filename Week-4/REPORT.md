# Week 4 — Smart Systems & IoT Applications / Deployment

**Student:** Deepak
**Major Project:** AI-Powered Smart Home Automation & Monitoring System

## Assignment 1: Smart Home Architecture
```
[Temp/Humidity] [Motion PIR] [Light LDR] [Sound]
        \           |           |          /
         -------- ESP32 (edge automation) --------
                        |  MQTT (TLS encrypted)
                 Cloud Broker / ThingSpeak
                        |
        Dashboard (Streamlit)   Mobile notifications   Voice control
                        |
                 Relays: Light, Fan
```
Layers: perception (sensors), edge processing (ESP32 automation +
TinyML), network (Wi-Fi/MQTT), cloud (storage/dashboard), application
(mobile alerts, voice).

## Assignment 2: Smart Irrigation Concept
Soil-moisture + temperature sensors on ESP32; pump relay turns ON when
moisture is below threshold and no rain is detected; data logged to
ThingSpeak; farmer gets mobile alerts. Saves water vs fixed schedules.

## Assignment 3: IoT Security Risks & Best Practices
| Risk | Protection |
|---|---|
| Unencrypted data sniffing | TLS MQTT (8883), AES payload encryption |
| Default/weak passwords | Strong unique credentials, device authentication |
| Unauthorized device access | Access control, private keys, network segmentation |
| Firmware vulnerabilities | Regular OTA updates, signed firmware |
| Physical tampering | Secure enclosure, disable unused ports |

Implemented here: AES encryption demo (`04_Encrypted_Communication`),
TLS-ready firmware, keys kept out of source code.

## Assignment 4: Healthcare Monitoring System Design
Wearable ESP32 with pulse (MAX30102), temperature and fall detection
(accelerometer); data to cloud dashboard; threshold alerts to family/
doctor via mobile notification; encrypted transmission for privacy.

## Assignment 5: Smart Energy Management Model
Measure/estimate load power (light 9 W, fan 55 W), predict occupancy
with ML, switch devices only when needed, log energy (Wh) and show
savings on the dashboard. Simulation in
`02_AI_Occupancy_Energy_Optimization` compares smart vs always-on energy.

## Assignment 6: Project Flowchart
Start -> Read sensors -> Predict occupancy -> Occupied?
Yes -> Dark? Light ON; Hot? Fan ON. No -> Devices OFF (energy saving)
-> Publish encrypted data to cloud -> Dashboard/alerts -> Repeat.
(Diagram: `flowchart.png`.)

## Assignment 7: System Requirements
Hardware: ESP32, DHT11, PIR, LDR, sound sensor, relay module, LEDs/fan,
breadboard, power supply. Software: Arduino IDE, Python, Pandas,
scikit-learn, Streamlit, MQTT broker, ThingSpeak/Telegram (optional).
Functional: sensing, automation, remote/voice control, dashboard,
notifications, encryption. Non-functional: low latency, energy saving,
security, reliability.

## Assignment 8: Project Presentation
See `PRESENTATION.md` and the PPTX in the project zip.

## Practice Concepts
- **Smart greenhouse:** temperature/humidity/soil sensors, fan + pump
  automation, cloud dashboard.
- **Smart attendance:** RFID/face recognition at entry, cloud log,
  automatic report.
- **Home automation dashboard:** this project's Streamlit dashboard.
- **Vehicle tracking:** GPS + GSM/ESP32, live map, geofence alerts.
- **Smart waste management:** ultrasonic fill-level sensors in bins,
  route optimization alerts when bins are full.

## Major Project: AI-Powered Smart Home System
**Description:** Automate and monitor household devices using sensors,
microcontrollers and cloud connectivity, with AI decision making.
**Objectives:** IoT architecture, sensor integration, wireless
communication, cloud visualization, practical automation.
**Workflow:** identify devices -> connect sensors -> program ESP32 ->
Wi-Fi -> send data to cloud -> visualize dashboard -> test automation
-> document and submit.
**Features implemented:** device monitoring, remote + voice control,
automation logic, dashboard interface, occupancy prediction, energy
optimization, mobile notifications, encrypted communication,
TensorFlow Lite Micro edge deployment sketch.
**Bonus covered:** voice assistant control, real-time notifications,
energy consumption monitoring, multiple device automation, AI logic.
**Submission checklist:** source code (this repo), circuit/architecture
diagram (`architecture_diagram.png`), project report (this file + PDF),
output screenshots and hardware photos (add yours), demonstration
video link (add yours).
**Results:** occupancy model accuracy and energy saved are printed by
`occupancy_model.py`; demonstration data is simulated and can be
replaced with logged ESP32 readings without code changes.
**Conclusion:** A complete end-to-end AI-powered IoT system combining
Weeks 1–3: electronics, sensors, cloud communication and edge AI,
deployed as a smart home prototype.
