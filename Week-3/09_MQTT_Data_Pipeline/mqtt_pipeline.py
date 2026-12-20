"""
Real-time MQTT data pipeline with alerting.
Subscribes to sensor topics, logs readings to CSV, alerts on extremes.
pip install paho-mqtt
"""
import csv
import os
from datetime import datetime
import paho.mqtt.client as mqtt

BROKER = "broker.hivemq.com"
TOPIC = "deepak/home/sensors/#"
LOG = os.path.join(os.path.dirname(os.path.abspath(__file__)), "mqtt_log.csv")

def on_connect(client, userdata, flags, rc):
    print("Connected to MQTT broker, rc =", rc)
    client.subscribe(TOPIC)

def on_message(client, userdata, msg):
    value = msg.payload.decode(errors="ignore")
    print(f"{datetime.now():%H:%M:%S}  {msg.topic} = {value}")
    with open(LOG, "a", newline="") as f:
        csv.writer(f).writerow([datetime.now().isoformat(), msg.topic, value])
    try:
        number = float(value)
        if "temperature" in msg.topic and number >= 40:
            print("ALERT: High temperature!")
        if "vibration" in msg.topic and number >= 6:
            print("ALERT: High vibration - equipment might fail!")
    except ValueError:
        pass

client = mqtt.Client()
client.on_connect = on_connect
client.on_message = on_message
client.connect(BROKER, 1883, 60)
print("MQTT pipeline running. Ctrl+C to stop.")
client.loop_forever()
