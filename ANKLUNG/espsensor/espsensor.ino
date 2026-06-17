#include <WiFi.h>
#include <PubSubClient.h>
#include <Wire.h>
#include <Adafruit_INA219.h>

Adafruit_INA219 ina219;

// =======================
// WiFi + MQTT CONFIG
// =======================
const char* ssid = "ICT-LAB WORKSPACE";
const char* password = "ICTLAB2024";
const char* mqtt_server_host = "broker.hivemq.com"; // HANYA HOSTNAME BROKER
const int mqtt_port = 1883;                         // HANYA PORT
// const char* mqtt_server = "broker.hivemq.com:1883"; // BARIS LAMA, TIDAK DIGUNAKAN

WiFiClient espClient;
PubSubClient client(espClient);

// =======================
// SERIAL TO ARDUINO
// =======================
#define ARDUINO_SERIAL Serial2   // UART2
#define RX2 16                   // ESP32 RX
#define TX2 17                   // ESP32 TX

// =======================
// STATUS VARIABLE
// =======================
bool arduinoIsOn = false;

// =======================
// MQTT CALLBACK
// =======================
void callback(char* topic, byte* message, unsigned int length) {
  String msg = "";
  for (int i = 0; i < length; i++) msg += (char)message[i];

  Serial.print("MQTT message received: ");
  Serial.println(msg);

  // CONTROL FROM MQTT
  if (msg == "ON") {
    ARDUINO_SERIAL.println("ON");
  }
  else if (msg == "OFF") {
    ARDUINO_SERIAL.println("OFF");
  }
}

void reconnect() {
  while (!client.connected()) {
    Serial.println("Connecting to MQTT...");
    if (client.connect("ESP32_Anklung")) { // Pastikan Client ID ini unik
      Serial.println("Connected!");
      client.subscribe("anklung/control");
    } else {
      Serial.print("Failed, rc=");
      Serial.println(client.state());
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(115200);

  // INA219
  Wire.begin(22, 23);
  ina219.begin();
  // ina219.setCalibration_32V_2A();
  ina219.setCalibration_16V_400mA();

  // UART to Arduino
  ARDUINO_SERIAL.begin(9600, SERIAL_8N1, RX2, TX2);

  // WiFi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi...");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
  }
  Serial.println("Connected.");

  // MQTT
  client.setServer(mqtt_server_host, mqtt_port); // PERBAIKAN: Menggunakan HOST dan PORT terpisah
  client.setCallback(callback);
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  // READ POWER
  float voltage = ina219.getBusVoltage_V();
  float current = ina219.getCurrent_mA();
  float power = voltage * (current / 1000.0); // watt
  Serial.print(power);
  Serial.printf("V=%.2f V | I=%.2f mA | P=%.2f mW\n", voltage, current, power * 1000);
 
  // DECIDE STATUS
  bool newStatus = ( power * 1000) > 20.0; // Arduino dianggap ON jika >20 mA
  
  if (newStatus != arduinoIsOn) {
    arduinoIsOn = newStatus;

    if (arduinoIsOn) {
      client.publish("anklung/status", "ANKLUNG SIAP DIMAINKAN");
    } else {
      client.publish("anklung/status", "ANKLUNG BELUM DINYALAKAN");
    }
  }

  delay(1000);
}