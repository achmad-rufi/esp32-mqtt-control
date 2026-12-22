#include <WiFi.h>
#include <PubSubClient.h>

const char* ssid = "NAMA_WIFI_ANDA";
const char* password = "PASSWORD_WIFI_ANDA";
const char* mqtt_server = "broker.hivemq.com";

// Topik - Berikan nama unik agar tidak tertukar dengan pengguna lain
const char* topic_control = "myunique/led/control";
const char* topic_status = "myunique/seruntul/status"; 

WiFiClient espClient;
PubSubClient client(espClient);
const int ledPin = 2;

void setup() {
  pinMode(ledPin, OUTPUT);
  Serial.begin(115200);
  setup_wifi();
  client.setServer(mqtt_server, 1883);
  client.setCallback(callback);
}

void setup_wifi() {
  delay(10);
  Serial.print("Connecting to ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected");
}

void callback(char* topic, byte* payload, unsigned int length) {
  String message;
  for (int i = 0; i < length; i++) message += (char)payload[i];
  
  if (message == "ON") digitalWrite(ledPin, HIGH);
  else if (message == "OFF") digitalWrite(ledPin, LOW);
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection...");
    // Last Will and Testament: Jika ESP32 diskonek, broker kirim "Offline" ke topic_status
    if (client.connect("ESP32_Client_Unique_99", topic_status, 1, true, "Offline")) {
      Serial.println("connected");
      // Kirim status "Online" saat berhasil terhubung
      client.publish(topic_status, "Online", true);
      client.subscribe(topic_control);
    } else {
      delay(5000);
    }
  }
}

void loop() {
  if (!client.connected()) reconnect();
  client.loop();
}