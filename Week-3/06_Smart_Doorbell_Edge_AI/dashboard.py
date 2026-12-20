"""
Smart Doorbell Dashboard - visitor event log
Run: streamlit run dashboard.py
"""
import os
import pandas as pd
import streamlit as st

HERE = os.path.dirname(os.path.abspath(__file__))
st.set_page_config(page_title="Smart Doorbell Dashboard", layout="wide")
st.title("🔔 Smart Doorbell Dashboard")
st.caption("Week 3 Mini Project - Edge AI & Computer Vision | Deepak")

log = os.path.join(HERE, "events.csv")
if not os.path.exists(log):
    st.info("No visitor events yet. Run smart_doorbell.py first.")
    st.stop()

df = pd.read_csv(log, parse_dates=["timestamp"])
col1, col2, col3 = st.columns(3)
col1.metric("Total Visitors", len(df))
col2.metric("Known", (df["status"] == "KNOWN").sum())
col3.metric("Unknown", (df["status"] == "UNKNOWN").sum())
st.subheader("Visitor Events")
st.dataframe(df.sort_values("timestamp", ascending=False))
st.subheader("Latest Snapshot")
latest = os.path.join(HERE, "snapshots", str(df["snapshot"].iloc[-1]))
if os.path.exists(latest):
    st.image(latest)
