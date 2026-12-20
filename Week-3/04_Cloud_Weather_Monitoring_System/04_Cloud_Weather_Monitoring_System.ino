/*
  IoT Week 1 Mini Project
  Weather Monitoring Station using ESP32 + DHT11 + ThingSpeak (MQTT)

  Wiring:
    DHT11 VCC  -> ESP32 3V3
    DHT11 GND  -> ESP32 GND
    DHT11 DATA -> ESP32 GPIO 4
    (Bare DHT11 sensor: add 10k ohm pull-up resistor between DATA and 3V3.
     DHT11 module boards usually already have this resistor.)

  Libraries to install from Arduino Library Manager:
    1. DHT sensor library by Adafruit
    2. Adafruit Unified Sensor
    3. PubSubClient by Nick O'Leary

  ThingSpeak channel fields:
    Field 1 = Temperature (deg C)
    Field 2 = Humidity (%)
    Field 3 = Alert (0 = Normal, 1 = Extreme value)
*/

#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>

// ---------- FILL THESE VALUES ----------
const char* WIFI_SSID     = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

const long  CHANNEL_ID    = 0000000;              // ThingSpeak Channel ID
const char* MQTT_USERNAME = "YOUR_MQTT_USERNAME"; // ThingSpeak > Devices > MQTT
const char* MQTT_PASSWORD = "YOUR_MQTT_API_KEY";  // MQTT API Key
const char* MQTT_CLIENT_ID = "ESP32WeatherStationDeepak";
// ---------------------------------------

#define DHTPIN 4
#define DHTTYPE DHT11

const char* MQTT_SERVER = "mqtt3.thingspeak.com";
const int   MQTT_PORT   = 1883;

// Alert thresholds - change if your teacher gives different limits
const float TEMP_HIGH = 35.0;
const float TEMP_LOW  = 15.0;
const float HUM_HIGH  = 85.0;
const float HUM_LOW   = 30.0;

DHT dht(DHTPIN, DHTTYPE);
WiFiClient espClient;
PubSubClient mqtt(espClient);

void connectWiFi() {
  Serial.print("Connecting to WiFi");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
}

void connectMQTT() {
  while (!mqtt.connected()) {
    Serial.print("Connecting to ThingSpeak MQTT...");
    if (mqtt.connect(MQTT_CLIENT_ID, MQTT_USERNAME, MQTT_PASSWORD)) {
      Serial.println(" connected");
    } else {
      Serial.print(" failed, rc=");
      Serial.print(mqtt.state());
      Serial.println(" - retrying in 5 seconds");
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  connectWiFi();
  mqtt.setServer(MQTT_SERVER, MQTT_PORT);
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) connectWiFi();
  if (!mqtt.connected()) connectMQTT();
  mqtt.loop();

  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();  // Celsius

  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("Failed to read from DHT11 sensor!");
    delay(2000);
    return;
  }

  int alert = (temperature >= TEMP_HIGH || temperature <= TEMP_LOW ||
               humidity >= HUM_HIGH || humidity <= HUM_LOW) ? 1 : 0;

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.print(" C   Humidity: ");
  Serial.print(humidity);
  Serial.print(" %   Alert: ");
  Serial.println(alert);

  String topic = "channels/" + String(CHANNEL_ID) + "/publish";
  String payload = "field1=" + String(temperature, 1) +
                   "&field2=" + String(humidity, 1) +
                   "&field3=" + String(alert) +
                   "&status=" + (alert ? "EXTREME_VALUE_ALERT" : "NORMAL");

  if (mqtt.publish(topic.c_str(), payload.c_str())) {
    Serial.println("Published to ThingSpeak");
  } else {
    Serial.println("Publish failed");
  }

  // ThingSpeak free accounts accept updates every 15 seconds or more.
  delay(20000);
}
