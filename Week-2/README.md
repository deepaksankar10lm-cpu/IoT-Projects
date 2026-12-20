# Week 2 — Sensors & Microcontrollers

**Student:** Deepak

## Mini Project: Smart Environment Monitoring System
Temperature & humidity monitoring with sensor data logging and alert
notifications (LED + buzzer + Serial Monitor).
Main code: `10_Smart_Environment_Monitoring/`
- DHT11 DATA -> Pin 4, LDR -> A0, LED -> Pin 13, Buzzer -> Pin 8
- Alert limits: Temperature >= 35 °C or <= 15 °C, Humidity >= 85% or <= 30%
- CSV logging every 5 seconds — copy Serial Monitor output into Excel to graph it
- `11_ESP32_ThingSpeak_Cloud_Version/` — advanced version: ESP32 sends the
  same data to a ThingSpeak cloud dashboard with email alerts (MQTT)

## Contents
| Folder | Work |
|---|---|
| `01_DHT11_Temperature_Humidity` | Assignment 1 — temperature & humidity |
| `02_Ultrasonic_Distance` | Assignment 2 — distance measurement |
| `03_PIR_Motion_Detection` | Assignment 3 & 7 — motion detection, LED trigger |
| `04_LDR_Automatic_Night_Lamp` | Assignment 4 — automatic night lamp |
| `05_Buzzer_Alarm_System` | Assignment 5 — buzzer alarm |
| `06_Sensor_Data_Serial_Monitor` | Assignment 6 — CSV sensor data logging |
| `07_Water_Level_Monitoring` | Practice — water level system |
| `08_Smart_Room_Lighting` | Practice — PIR + LDR smart lighting |
| `09_Smart_Parking_Sensor` | Practice — smart parking / object detection |
| `10_Smart_Environment_Monitoring` | **Week 2 Mini Project** |
| `11_ESP32_ThingSpeak_Cloud_Version` | Advanced cloud dashboard version |

Full report: `REPORT.md` (PDF version in the project zip).
Assignment 8: add your sensor reading screenshots/photos to the report.
| `12_Predictive_Maintenance_AI_ML` | **Platform Mini Project** — AI & ML predictive maintenance |
