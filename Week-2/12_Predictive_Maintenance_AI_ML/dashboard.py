"""
Python Dashboard - Predictive Maintenance Alerts
Run:  pip install -r requirements.txt
      python predictive_maintenance.py   (first, to generate data)
      streamlit run dashboard.py
"""
import os
import pandas as pd
import streamlit as st

HERE = os.path.dirname(os.path.abspath(__file__))
st.set_page_config(page_title="Predictive Maintenance Dashboard", layout="wide")
st.title("🔧 Predictive Maintenance Dashboard")
st.caption("Week 2 Mini Project - AI & ML for IoT Data | Deepak")

data_path = os.path.join(HERE, "processed_data.csv")
if not os.path.exists(data_path):
    st.warning("Run `python predictive_maintenance.py` first to generate data.")
    st.stop()

df = pd.read_csv(data_path, parse_dates=["timestamp"])
anomalies = df[df["anomaly"] == True]

col1, col2, col3 = st.columns(3)
col1.metric("Latest Temperature", f"{df['temperature'].iloc[-1]:.1f} °C")
col2.metric("Latest Vibration", f"{df['vibration'].iloc[-1]:.2f} mm/s")
col3.metric("Anomalies Detected", len(anomalies))

alerts_path = os.path.join(HERE, "alerts.txt")
if os.path.exists(alerts_path):
    alerts = open(alerts_path).read().strip()
    if "No alerts" in alerts:
        st.success(alerts)
    else:
        st.error("⚠️ " + alerts.replace("\n", "\n\n⚠️ "))

st.subheader("Temperature: Actual vs Predicted")
st.line_chart(df.set_index("timestamp")[["temperature", "predicted_temperature"]])
st.subheader("Vibration")
st.line_chart(df.set_index("timestamp")[["vibration"]])
st.subheader("Anomalous Readings")
st.dataframe(anomalies[["timestamp", "temperature", "vibration"]])
