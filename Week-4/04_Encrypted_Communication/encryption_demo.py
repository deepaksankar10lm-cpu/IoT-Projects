"""
End-to-end encryption for IoT data transmission.
Sensor payloads are encrypted with AES (Fernet) before MQTT publishing,
so only the dashboard holding the key can read them.
pip install cryptography paho-mqtt
"""
import json
import os
from cryptography.fernet import Fernet

KEY_FILE = os.path.join(os.path.dirname(os.path.abspath(__file__)), "secret.key")

def get_key():
    if os.path.exists(KEY_FILE):
        return open(KEY_FILE, "rb").read()
    key = Fernet.generate_key()
    open(KEY_FILE, "wb").write(key)
    print("New encryption key generated and saved to secret.key")
    print("Keep this key private - share it only with your dashboard.")
    return key

if __name__ == "__main__":
    cipher = Fernet(get_key())
    sensor_data = {"temperature": 31.2, "humidity": 64,
                   "motion": True, "light_on": True}
    plaintext = json.dumps(sensor_data).encode()
    encrypted = cipher.encrypt(plaintext)
    print("Plain payload:    ", plaintext.decode())
    print("Encrypted payload:", encrypted.decode())
    print("Decrypted payload:", cipher.decrypt(encrypted).decode())
    # In deployment: publish `encrypted` to the MQTT topic instead of JSON.
