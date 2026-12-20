# Smart Home Automation & Monitoring System
## Week 4 Major Project — Deepak

---
## Problem
Homes waste energy: lights and fans run in empty rooms, and users cannot
monitor or control devices remotely.

---
## Solution
An AI-powered smart home: ESP32 + temperature, motion, light and sound
sensors, ML occupancy prediction, automatic light/fan control,
real-time dashboard, voice control, mobile notifications and encrypted
communication.

---
## Architecture
Sensors -> ESP32 (edge automation) -> MQTT (encrypted) ->
Cloud/Dashboard -> Mobile notifications. ML model predicts occupancy
and optimizes energy.

---
## ML Pipeline
Sensor data logging -> Pandas cleaning -> Random Forest occupancy model
-> automation decisions -> energy estimation -> dashboard.

---
## Results
Occupancy prediction accuracy and energy saved vs always-on are printed
by `occupancy_model.py` and shown on the dashboard. (Demonstration data
is simulated; the same pipeline runs on logged ESP32 data.)

---
## Security
TLS MQTT, AES-encrypted payloads, device authentication, private keys,
no default passwords, regular firmware updates.

---
## Future Work
Mobile app, multiple rooms, solar/energy monitoring, TinyML occupancy
model fully on-device, integration with voice assistants.

---
## Thank You
Questions?
