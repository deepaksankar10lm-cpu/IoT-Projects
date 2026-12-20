"""
Real-time Smart Home Dashboard (Streamlit)
Shows sensor data, device states, occupancy and energy from the
ESP32 MQTT pipeline log / demonstration data.
Run: streamlit run dashboard.py
"""
import os
import pandas as pd
import streamlit as st

HERE = os.path.dirname(os.path.abspath(__file__))
st.set_page_config(page_title="AI Smart Home Dashboard", layout="wide")
st.title("🏠 AI-Powered Smart Home Dashboard")
st.caption("Week 4 Major Project | Deepak")

sim = os.path.join(HERE, "..", "02_AI_Occupancy_Energy_Optimization",
                   "energy_simulation.csv")
if not os.path.exists(sim):
    st.info("Run occupancy_model.py first to generate data.")
    st.stop()

df = pd.read_csv(sim)
latest = df.iloc[-1]
c1, c2, c3, c4 = st.columns(4)
c1.metric("Temperature", f"{latest['temperature']:.1f} °C")
c2.metric("Humidity", f"{latest['humidity']:.0f} %")
c3.metric("Occupied", "Yes" if latest["predicted_occupied"] else "No")
c4.metric("Light / Fan",
          f"{'ON' if latest['light_on'] else 'OFF'} / "
          f"{'ON' if latest['fan_on'] else 'OFF'}")
st.subheader("Sensor Data (last 24 hours)")
st.line_chart(df.set_index("hour")[["temperature", "humidity"]])
st.subheader("Automation Decisions")
st.dataframe(df[["hour", "temperature", "light", "sound",
                 "predicted_occupied", "light_on", "fan_on"]])
smart_wh = df["light_on"].sum() * 9 + df["fan_on"].sum() * 55
st.success(f"Energy used today: {smart_wh:.0f} Wh "
           f"(saved {(1 - smart_wh / (24 * 64)) * 100:.0f}% vs always-on)")
