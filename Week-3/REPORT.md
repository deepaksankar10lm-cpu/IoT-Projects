# Week 3 — IoT Communication & Cloud Integration / Edge AI

**Student:** Deepak

## Part A: IoT Communication & Cloud Integration (PDF)
Topics: ESP8266/ESP32, Wi-Fi Communication, IoT Communication Protocols,
MQTT Basics, HTTP Requests, Cloud Platforms, Data Transmission to Cloud.

### Assignments
1. **Connect ESP32 to Wi-Fi** — `01_ESP32_WiFi_Connect` (prints IP + RSSI).
2. **Send sensor data to cloud** — HTTP GET to ThingSpeak (`02`).
3. **IoT dashboard account** — ThingSpeak channel with Field 1 =
   Temperature, Field 2 = Humidity, Field 3 = Alert.
4. **Monitor remotely** — ThingSpeak live graphs from any browser/phone.
5. **MQTT communication** — publish/subscribe via a broker
   (mqtt3.thingspeak.com:1883), topic `channels/<ID>/publish` (`03`).
   MQTT uses less bandwidth/power than HTTP, ideal for frequent small
   sensor messages.
6. **Configure cloud channels** — channel fields + MQTT device credentials
   (Devices → MQTT in ThingSpeak).
7. **Test data transfer** — Serial Monitor shows readings and publish
   status; dashboard updates every 20 seconds.
8. **Document the process** — this report + dashboard screenshots.

### Practice
Smart weather station (`04`), remote temperature monitoring (ThingSpeak
app), IoT data logger (`05`, CSV + cloud), smart home monitoring (same
pipeline with PIR/LDR fields), wireless sensor network (multiple ESP32
nodes publishing to one MQTT broker, each with its own topic).

### Mini Project: Cloud-Based Weather Monitoring System
Features: Wi-Fi Connectivity, Cloud Data Storage, Live Sensor
Monitoring, Dashboard Visualization.
ESP32 reads DHT11 (GPIO 4) every 20 seconds and publishes temperature,
humidity and an alert flag to ThingSpeak over MQTT. Extreme values
(temperature ≥ 35 °C, humidity ≥ 85%, etc.) set Field 3 = 1, which
triggers an email alert through ThingSpeak React. Code:
`04_Cloud_Weather_Monitoring_System/`.

## Part B: Edge AI & Computer Vision (Course Platform)
Topics: TinyML on microcontrollers, OpenCV + Raspberry Pi, voice
assistants & NLP, real-time MQTT dashboards.

### Tasks
- **TensorFlow Lite on Raspberry Pi** — `07_TFLite_Image_Classification`.
- **Face detection with OpenCV + Pi Camera** — Haar Cascade in
  `06_Smart_Doorbell_Edge_AI/smart_doorbell.py`.
- **Voice-controlled IoT device** — speech recognition → MQTT command
  (`08_Voice_Controlled_Device`).
- **Real-time MQTT pipeline with alerting** — subscriber logs readings
  to CSV and alerts on extremes (`09_MQTT_Data_Pipeline`).

### Mini Project: Smart Doorbell System
Raspberry Pi with camera detects faces (OpenCV), classifies known vs
unknown visitors with a trained edge model (LBPH; train with
`train_faces.py` using photos in `dataset/<Name>/`), saves a snapshot of
every visitor, sends a notification with the snapshot (Telegram/webhook),
and logs all events to `events.csv`, shown on a Streamlit dashboard
(`dashboard.py`) with total/known/unknown counts and the latest snapshot.

**Edge vs cloud:** face detection runs on the Pi itself (edge) for low
latency and privacy; only notifications and logs leave the device.

## Conclusion
Week 3 connects devices to the cloud (Wi-Fi, HTTP, MQTT, ThingSpeak
dashboard) and brings intelligence to the edge (OpenCV/TinyML face
recognition on Raspberry Pi) — the two halves of a complete IoT system.

## Viva Q&A
- **MQTT vs HTTP?** MQTT is publish/subscribe, lightweight, persistent
  connection; HTTP is request/response, heavier, stateless.
- **Why ESP32 over ESP8266?** Dual-core, more GPIO, Bluetooth + Wi-Fi.
- **What is TinyML?** Running small ML models on microcontrollers/edge
  devices with limited memory and power.
- **Known vs unknown classification?** The model is trained on known
  faces; low confidence/distance match = known, otherwise unknown.
