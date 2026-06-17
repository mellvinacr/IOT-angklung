#include <WiFi.h>
#include <WiFiClientSecure.h> 
#include <PubSubClient.h>

const char* ssid = "ICT-LAB WORKSPACE";
const char* password = "ICTLAB2024";

const char* mqtt_server = "143ddc416d9a4f998c0284a2193eccdf.s1.eu.hivemq.cloud";
const char* mqtt_user = "Device11";
const char* mqtt_pass = "Device11";
const int   mqtt_port = 8883; 
const char* mqtt_topic = "angklung/play";

WiFiClientSecure wifiClient;
PubSubClient mqttClient(wifiClient);

void setup() {
  Serial.begin(115200);
  // Menggunakan Serial2 untuk kirim ke Arduino (TX:17, RX:16)
  Serial2.begin(115200, SERIAL_8N1, 16, 17);

  setup_wifi();

  mqttClient.setServer(mqtt_server, mqtt_port);
  mqttClient.setCallback(callback);   
  wifiClient.setInsecure();
}

void setup_wifi() {
  delay(10);
  Serial.println("\nConnecting to WiFi...");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected. IP: ");
  Serial.println(WiFi.localIP());
}

void callback(char* topic, byte* payload, unsigned int length) {
  String message = "";
  for (int i = 0; i < length; i++) {
    message += (char)payload[i];
  }
  message.trim(); // Hilangkan spasi/enter jika ada
  
  // int sendVal = -1;

  // // --- LOGIKA PEMILIHAN LAGU (Input Teks) ---
  // if (message == "indonesia_raya")      sendVal = 0;
  // else if (message == "kartini")        sendVal = 1;
  // else if (message == "pusaka")         sendVal = 2;
  // else if (message == "bandung")        sendVal = 3;
  // else if (message == "negeri")         sendVal = 4;
  // else if (message == "apuse")          sendVal = 5;
  // else if (message == "manuk_dadali")   sendVal = 6;
  
  // --- LOGIKA NADA SATUAN (Input Angka 1-14) ---
  // else {
    int note = message.toInt();
    if (note >= 1 && note <= 5) {
      // Kita tambahkan offset +9 agar nada 1 menjadi index 10 di Arduino
      // (1+9=10, 2+9=11, dst sesuai fungsi playSingleNote di Arduino)
      sendVal = note - 1;
       Serial.print("MQTT: "); Serial.print(message);
       Serial.print(" -> Kirim Index ke Arduino: "); Serial.println(sendVal); 
       Serial2.write((byte)sendVal);
    }
  }

  // Kirim ke Arduino jika valid
  // if (sendVal != -1) {
  //   Serial.print("MQTT: "); Serial.print(message);
  //   Serial.print(" -> Kirim Index ke Arduino: "); Serial.println(sendVal);
    
  //   // Kirim sebagai byte tunggal agar mudah dibaca Serial.read() di Arduino
  //   Serial2.write((byte)sendVal); 
  // } else {
  //   Serial.println("Perintah MQTT tidak dikenal.");
  // }
}

void reconnect() {
  while (!mqttClient.connected()) {
    Serial.print("Attempting MQTT connection...");
    String clientId = "ESP32Client-" + String(random(0xffff), HEX);
    if (mqttClient.connect(clientId.c_str(), mqtt_user, mqtt_pass)) {
      Serial.println("connected!");
      mqttClient.subscribe(mqtt_topic);
    } else {
      Serial.print("failed, rc=");
      Serial.print(mqttClient.state());
      Serial.println(" try зgain in 5 seconds");
      delay(5000);
    }
  }
}

void loop() {
  if (!mqttClient.connected()) reconnect();
  mqttClient.loop();
}