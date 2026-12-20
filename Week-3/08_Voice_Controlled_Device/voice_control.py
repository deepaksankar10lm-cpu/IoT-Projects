"""
Voice-controlled IoT device using speech recognition.
Commands: "turn on light", "turn off light", "turn on fan", "turn off fan"
Sends the command over MQTT so an ESP32 can switch the relay.
pip install SpeechRecognition paho-mqtt
"""
import speech_recognition as sr
import paho.mqtt.publish as publish

MQTT_BROKER = "broker.hivemq.com"   # free public broker for testing
TOPIC = "deepak/home/device"

COMMANDS = {
    "turn on light": "LIGHT_ON", "turn off light": "LIGHT_OFF",
    "turn on fan": "FAN_ON", "turn off fan": "FAN_OFF",
}

recognizer = sr.Recognizer()
with sr.Microphone() as mic:
    print("Listening... say a command")
    audio = recognizer.listen(mic)
try:
    text = recognizer.recognize_google(audio).lower()
    print("You said:", text)
    for phrase, command in COMMANDS.items():
        if phrase in text:
            publish.single(TOPIC, command, hostname=MQTT_BROKER)
            print("Sent via MQTT:", command)
            break
    else:
        print("Command not recognized.")
except sr.UnknownValueError:
    print("Could not understand audio.")
