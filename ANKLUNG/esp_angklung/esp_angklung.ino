#include <WiFi.h>
#include <PubSubClient.h>

// ================= WIFI =================
const char* ssid = "ICT-LAB WORKSPACE";
const char* password = "ICTLAB2024";


// ================= MQTT =================
const char* mqtt_server = "broker.hivemq.com";
const int   mqtt_port   = 1883;

const char* mqtt_user = "";
const char* mqtt_pass = "";

const char* topic_sub = "anklung/play";

// NON-TLS client
WiFiClient wifiClient;
PubSubClient mqttClient(wifiClient);

// ================= WIFI CONNECT =================
void setup_wifi() {
  delay(10);
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
}

// ================= MQTT CALLBACK =================
void callback(char* topic, byte* payload, unsigned int length) {
  String message = "";

  for (unsigned int i = 0; i < length; i++) {
    message += (char)payload[i];
  }

  int note = message.toInt(); // 1–14

  if (note >= 1 && note <= 14) {
    Serial.print("Kirim ke Arduino: ");
    Serial.println(note);

    Serial2.println(note); // kirim ke Arduino Mega
  }
}

// ================= MQTT RECONNECT =================
void reconnect() {
  while (!mqttClient.connected()) {
    Serial.print("Attempting MQTT connection...");

    String clientId = "ESP32-Angklung-";
    clientId += String(random(0xffff), HEX);

    if (mqttClient.connect(clientId.c_str())) {
      Serial.println("connected");
      mqttClient.subscribe(topic_sub);
      Serial.print("Subscribed to: ");
      Serial.println(topic_sub);
    } else {
      Serial.print("failed, rc=");
      Serial.print(mqttClient.state());
      Serial.println(" retry in 5 seconds");
      delay(5000);
    }
  }
}

// ================= SETUP =================
void setup() {
  Serial.begin(115200);
  Serial2.begin(115200, SERIAL_8N1, 16, 17); // TX2=17 RX2=16

  setup_wifi();

  mqttClient.setServer(mqtt_server, mqtt_port);
  mqttClient.setCallback(callback);
}

// ================= LOOP =================
void loop() {
  if (!mqttClient.connected()) {
    reconnect();
  }
  mqttClient.loop();
}
