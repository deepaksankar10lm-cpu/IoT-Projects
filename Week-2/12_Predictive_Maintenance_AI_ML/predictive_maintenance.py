"""
Week 2 Mini Project (AI & ML for IoT Data)
Predictive Maintenance System

- Collects 1 week of vibration/temperature sensor data
  (simulated hourly data is generated if no real sensor CSV is available;
   replace sensor_data.csv with real ESP32/Arduino readings to use live data)
- Cleans and preprocesses the data using Pandas
- Trains an anomaly detection model (Isolation Forest)
- Trains a linear regression model to predict future temperature values
- Visualizes predictions vs actual readings using Matplotlib
- Prints alerts when equipment might fail

Run:  pip install -r requirements.txt && python predictive_maintenance.py
"""
import os
import numpy as np
import pandas as pd
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from sklearn.ensemble import IsolationForest
from sklearn.linear_model import LinearRegression
from sklearn.metrics import mean_absolute_error

HERE = os.path.dirname(os.path.abspath(__file__))
DATA_FILE = os.path.join(HERE, "sensor_data.csv")


def collect_sensor_data():
    """Load real sensor data if present, else simulate 1 week (168 hours)."""
    if os.path.exists(DATA_FILE):
        print("Loading sensor data from sensor_data.csv")
        return pd.read_csv(DATA_FILE, parse_dates=["timestamp"])

    print("No sensor_data.csv found - simulating 1 week of sensor data")
    rng = np.random.default_rng(42)
    hours = 24 * 7
    t = np.arange(hours)
    # Normal machine behaviour: daily temperature cycle + small vibration
    temperature = 55 + 6 * np.sin(2 * np.pi * t / 24) + rng.normal(0, 1.2, hours)
    vibration = 2.2 + 0.4 * np.sin(2 * np.pi * t / 24 + 1) + rng.normal(0, 0.25, hours)
    # Gradual wear in the last 2 days: temperature and vibration creep up
    wear = np.clip((t - 120) / 48, 0, 1)
    temperature += wear * 14
    vibration += wear * 3.2
    # A few sudden anomaly spikes
    for idx in [35, 82, 141, 160]:
        temperature[idx] += rng.uniform(10, 16)
        vibration[idx] += rng.uniform(2.5, 4.0)
    df = pd.DataFrame({
        "timestamp": pd.date_range("2026-12-13", periods=hours, freq="h"),
        "temperature": np.round(temperature, 2),
        "vibration": np.round(np.abs(vibration), 2),
    })
    # Introduce a few missing values to demonstrate cleaning
    df.loc[[10, 55, 99], "temperature"] = np.nan
    df.to_csv(DATA_FILE, index=False)
    return df


def clean_data(df):
    """Cleaning & preprocessing using Pandas."""
    df = df.copy()
    df["timestamp"] = pd.to_datetime(df["timestamp"])
    df = df.sort_values("timestamp").drop_duplicates("timestamp")
    df[["temperature", "vibration"]] = df[["temperature", "vibration"]].interpolate().ffill().bfill()
    df["hour"] = np.arange(len(df))
    return df


def main():
    df = clean_data(collect_sensor_data())
    print(f"\nDataset: {len(df)} hourly readings "
          f"({df['timestamp'].iloc[0]} to {df['timestamp'].iloc[-1]})")
    print(df[["temperature", "vibration"]].describe().round(2))

    # ---- Anomaly detection (Isolation Forest) ----
    model = IsolationForest(contamination=0.05, random_state=42)
    df["anomaly"] = model.fit_predict(df[["temperature", "vibration"]]) == -1
    anomalies = df[df["anomaly"]]
    print(f"\nAnomalies detected: {len(anomalies)}")
    print(anomalies[["timestamp", "temperature", "vibration"]].to_string(index=False))

    # ---- Linear regression: predict future temperature ----
    # Features: time trend + daily cycle (sin/cos of hour of day)
    def features(hours):
        return pd.DataFrame({
            "hour": hours,
            "sin_day": np.sin(2 * np.pi * hours / 24),
            "cos_day": np.cos(2 * np.pi * hours / 24),
        })
    train, test = df.iloc[:-24], df.iloc[-24:]  # last day = test
    reg = LinearRegression().fit(features(train["hour"]), train["temperature"])
    df["predicted_temperature"] = reg.predict(features(df["hour"]))
    mae = mean_absolute_error(test["temperature"], reg.predict(features(test["hour"])))
    future_temp = reg.predict(features(np.arange(len(df), len(df) + 24)))
    print(f"\nLinear regression MAE (last 24h): {mae:.2f} C")
    print(f"Predicted temperature next 24h: min {future_temp.min():.1f} C, "
          f"max {future_temp.max():.1f} C")

    # ---- Alerts ----
    alerts = []
    if len(anomalies) > 0:
        alerts.append(f"{len(anomalies)} anomalous readings detected - inspect equipment.")
    if future_temp.max() >= 75:
        alerts.append(f"Predicted temperature reaches {future_temp.max():.1f} C in the "
                      "next 24h - equipment might fail, schedule maintenance!")
    if df["vibration"].iloc[-24:].mean() > 4.0:
        alerts.append("Average vibration in last 24h is high - bearing wear suspected.")
    print("\n=== ALERTS ===")
    print("\n".join(alerts) if alerts else "No alerts. Equipment healthy.")
    with open(os.path.join(HERE, "alerts.txt"), "w") as f:
        f.write("\n".join(alerts) if alerts else "No alerts. Equipment healthy.")

    # ---- Visualization (Matplotlib) ----
    fig, axes = plt.subplots(2, 1, figsize=(12, 8), sharex=True)
    axes[0].plot(df["timestamp"], df["temperature"], label="Actual temperature")
    axes[0].plot(df["timestamp"], df["predicted_temperature"], "--",
                 label="Predicted (linear regression)")
    axes[0].scatter(anomalies["timestamp"], anomalies["temperature"],
                    color="red", zorder=5, label="Anomaly")
    axes[0].set_ylabel("Temperature (C)")
    axes[0].set_title("Predictive Maintenance - Temperature: Actual vs Predicted")
    axes[0].legend(); axes[0].grid(alpha=0.3)
    axes[1].plot(df["timestamp"], df["vibration"], color="darkorange",
                 label="Vibration (mm/s)")
    axes[1].scatter(anomalies["timestamp"], anomalies["vibration"],
                    color="red", zorder=5, label="Anomaly")
    axes[1].set_ylabel("Vibration (mm/s)")
    axes[1].set_xlabel("Time")
    axes[1].legend(); axes[1].grid(alpha=0.3)
    fig.tight_layout()
    chart = os.path.join(HERE, "predictions_vs_actual.png")
    fig.savefig(chart, dpi=150)
    print(f"\nChart saved: {chart}")

    df.to_csv(os.path.join(HERE, "processed_data.csv"), index=False)
    print("Processed data saved: processed_data.csv")


if __name__ == "__main__":
    main()
