# Predictive Maintenance System (AI & ML for IoT Data)

Week 2 Mini Project: collect vibration/temperature data from sensors,
train an ML model to detect anomalies, and build a Python dashboard
that alerts when equipment might fail.

## Tasks completed
- [x] Collect 1 week of sensor data and preprocess it using Pandas
      (hourly readings, missing values interpolated, duplicates removed)
- [x] Train a simple anomaly detection model on the sensor readings
      (Isolation Forest, scikit-learn)
- [x] Implement a linear regression model to predict future sensor values
      (next 24 hours of temperature)
- [x] Visualize predictions vs actual readings using Matplotlib
      (`predictions_vs_actual.png`)
- [x] Python dashboard with failure alerts (Streamlit, `dashboard.py`)

## How to run
```bash
pip install -r requirements.txt
python predictive_maintenance.py
streamlit run dashboard.py
```

## Data note
If `sensor_data.csv` is not present, the script simulates 1 week of
hourly machine temperature/vibration data (including wear and anomaly
spikes) so the full pipeline can be demonstrated. To use real data,
log readings from an ESP32/Arduino (e.g. DHT11 + vibration sensor) into
`sensor_data.csv` with columns `timestamp,temperature,vibration` and
re-run — no code changes needed.

## Edge vs cloud computing for IoT
- **Edge:** processing on the device itself — low latency, works offline,
  less bandwidth, but limited compute.
- **Cloud:** processing on remote servers — powerful ML training and
  storage, but needs connectivity and adds delay.
- This project trains in the cloud/local PC; a trained model could later
  be deployed to the edge (ESP32) for real-time alerts.
