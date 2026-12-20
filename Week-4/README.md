# Week 4 — Smart Systems & Deployment (Major Project)

**Student:** Deepak
**Major Project:** AI-Powered Smart Home Automation & Monitoring System

Multiple sensors (temperature, motion, light, sound) connected to an
ESP32, AI occupancy prediction and energy optimization, real-time
dashboard, voice control, mobile notifications and encrypted
communication — documented end to end.

## Contents
| Folder | Work |
|---|---|
| `01_Smart_Home_ESP32_Firmware` | ESP32 firmware: sensors, relays, automation, MQTT |
| `02_AI_Occupancy_Energy_Optimization` | ML occupancy model + energy saving simulation |
| `03_Smart_Home_Dashboard` | Streamlit real-time dashboard |
| `04_Encrypted_Communication` | AES end-to-end encryption demo |
| `05_TFLite_Micro_ESP32` | TensorFlow Lite Micro deployment on ESP32 |
| `06_Voice_Control_Notifications` | Voice control + mobile notifications |

Full documentation with architecture, ML pipeline and results: `REPORT.md`.
Presentation: `PRESENTATION.md` (slides outline) + PPTX in the zip.
Architecture & flowchart diagrams: PNG files in this folder / zip.

## Deployment checklist
1. Wire sensors/relays as in the firmware header; fill Wi-Fi + MQTT values.
2. Upload firmware from Arduino IDE (ESP32 board).
3. Run `occupancy_model.py`, then `streamlit run dashboard.py`.
4. Add Telegram/webhook tokens for mobile notifications.
5. For encrypted MQTT, use a TLS broker (port 8883) and keep keys private.
