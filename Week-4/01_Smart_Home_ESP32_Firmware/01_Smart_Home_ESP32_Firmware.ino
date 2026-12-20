/*
  Week 4 Major Project: AI-Powered Smart Home Automation & Monitoring
  Board: ESP32

  Sensors:
    DHT11 temperature/humidity -> GPIO 4
    PIR motion sensor          -> GPIO 27
    LDR light sensor           -> GPIO 34 (analog)
    Sound sensor               -> GPIO 35 (analog)
  Actuators (relay module, use LEDs for prototype):
    Light relay -> GPIO 26
    Fan relay   -> GPIO 25

  Automation logic:
    - Occupied (motion) + dark  -> light ON
    - Occupied + temperature >= 30 C -> fan ON
    - No motion for 5 minutes   -> light and fan OFF (energy saving)
  Communication:
    - Publishes sensor JSON to MQTT topic deepak/home/sensors
    - Subscribes to deepak/home/control for remote/voice commands
      (LIGHT_ON, LIGHT_OFF, FAN_ON, FAN_OFF, AUTO)
    - Use a TLS broker (port 8883) with WiFiClientSecure for encrypted
      communication in deployment; see README for certificate setup.

  Libraries: DHT sensor library, Adafruit Unified Sensor, PubSubClient
*/
#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>

const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const char* MQTT_BROKER = "broker.hivemq.com";  // replace with your TLS broker
const int MQTT_PORT = 1883;                     // 8883 for TLS

#define DHTPIN 4
#define DHTTYPE DHT11
const int PIR_PIN = 27, LDR_PIN = 34, SOUND_PIN = 35;
const int LIGHT_RELAY = 26, FAN_RELAY = 25;
const int DARK_THRESHOLD = 1200;        // ESP32 analog: 0-4095, tune this
const float TEMP_THRESHOLD = 30.0;
const unsigned long VACANT_TIMEOUT = 5UL * 60UL * 1000UL;

DHT dht(DHTPIN, DHTTYPE);
WiFiClient espClient;                   // WiFiClientSecure for TLS deployment
PubSubClient mqtt(espClient);
bool autoMode = true, lightOn = false, fanOn = false;
unsigned long lastMotion = 0, lightOnTime = 0, fanOnTime = 0;
float energyWh = 0;                     // estimated: light 9W, fan 55W
unsigned long lastEnergyCheck = 0;

void setLight(bool on) { lightOn = on; digitalWrite(LIGHT_RELAY, on ? HIGH : LOW); }
void setFan(bool on)   { fanOn = on;   digitalWrite(FAN_RELAY, on ? HIGH : LOW); }

void onMessage(char* topic, byte* payload, unsigned int length) {
  String cmd;
  for (unsigned int i = 0; i < length; i++) cmd += (char)payload[i];
  Serial.println("Command received: " + cmd);
  if (cmd == "AUTO") autoMode = true;
  else {
    autoMode = false;
    if (cmd == "LIGHT_ON") setLight(true);
    else if (cmd == "LIGHT_OFF") setLight(false);
    else if (cmd == "FAN_ON") setFan(true);
    else if (cmd == "FAN_OFF") setFan(false);
  }
}

void connectWiFi() {
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.println("\nWi-Fi connected: " + WiFi.localIP().toString());
}

void connectMQTT() {
  while (!mqtt.connected()) {
    if (mqtt.connect("DeepakSmartHomeESP32")) {
      Serial.println("MQTT connected");
      mqtt.subscribe("deepak/home/control");
    } else { delay(3000); }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIR_PIN, INPUT);
  pinMode(LIGHT_RELAY, OUTPUT); pinMode(FAN_RELAY, OUTPUT);
  setLight(false); setFan(false);
  dht.begin(); connectWiFi();
  mqtt.setServer(MQTT_BROKER, MQTT_PORT);
  mqtt.setCallback(onMessage);
  lastMotion = millis(); lastEnergyCheck = millis();
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) connectWiFi();
  if (!mqtt.connected()) connectMQTT();
  mqtt.loop();

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();
  int light = analogRead(LDR_PIN);
  int sound = analogRead(SOUND_PIN);
  bool motion = digitalRead(PIR_PIN) == HIGH;
  if (motion) lastMotion = millis();
  bool occupied = (millis() - lastMotion) < VACANT_TIMEOUT;

  if (autoMode && !isnan(temperature)) {
    setLight(occupied && light < DARK_THRESHOLD);
    setFan(occupied && temperature >= TEMP_THRESHOLD);
  }

  // Energy estimation
  unsigned long now = millis();
  float hours = (now - lastEnergyCheck) / 3600000.0;
  energyWh += ((lightOn ? 9 : 0) + (fanOn ? 55 : 0)) * hours;
  lastEnergyCheck = now;

  char payload[220];
  snprintf(payload, sizeof(payload),
    "{\"temperature\":%.1f,\"humidity\":%.1f,\"light\":%d,\"sound\":%d,"
    "\"motion\":%s,\"occupied\":%s,\"light_on\":%s,\"fan_on\":%s,\"energy_wh\":%.2f}",
    temperature, humidity, light, sound,
    motion ? "true" : "false", occupied ? "true" : "false",
    lightOn ? "true" : "false", fanOn ? "true" : "false", energyWh);
  mqtt.publish("deepak/home/sensors", payload);
  Serial.println(payload);
  delay(5000);
}
