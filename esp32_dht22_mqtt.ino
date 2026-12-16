#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>

// =================KONFIGURASI WIFI=================
// Ganti dengan nama dan password WiFi yang dipakai
const char* ssid = "NAMA_WIFI";
const char* password = "PASSWORD_WIFI";

// =================KONFIGURASI MQTT=================
// Ganti dengan IP laptop yang menjalankan MQTT broker
// (cek lagi di ipconfig kalau IP laptop berubah)
const char* mqtt_server = "192.168.1.100";
const int mqtt_port = 1883;

// Ganti dengan username dan password MQTT broker
const char* mqtt_user = "USERNAME_MQTT";
const char* mqtt_password = "PASSWORD_MQTT";
const char* mqtt_topic = "praktikum/iot";

// ================KONFIGURASI DHT22=================
#define DHTPIN 4
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

// =================MQTT CLIENT======================
WiFiClient espClient;
PubSubClient client(espClient);

unsigned long lastPublish = 0;
const long interval = 2000;

// =================KONEKSI WIFI=====================
void setup_wifi() {
  Serial.println();
  Serial.println("Menghubungkan ke WiFi...");
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi Berhasil Terhubung!");
  Serial.print("IP ESP32: ");
  Serial.println(WiFi.localIP());
}

// =================KONEKSI MQTT=====================
void reconnect() {
  while (!client.connected()) {
    Serial.print("Menghubungkan MQTT Broker...");
    String clientId = "ESP32-DHT22-";
    clientId += String((uint32_t)ESP.getEfuseMac(), HEX);

    bool connected;
    if (strlen(mqtt_user) > 0) {
      connected = client.connect(clientId.c_str(), mqtt_user, mqtt_password);
    } else {
      connected = client.connect(clientId.c_str());
    }

    if (connected) {
      Serial.println("MQTT Terhubung!");
      Serial.print("Broker: ");
      Serial.println(mqtt_server);
      Serial.print("Topic: ");
      Serial.println(mqtt_topic);
    } else {
      Serial.print("Gagal, status: ");
      Serial.println(client.state());
      delay(3000);
    }
  }
}

// ====================SETUP=========================
void setup() {
  Serial.begin(115200);
  delay(1000);
  dht.begin();
  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);
}

// ====================LOOP==========================
void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    WiFi.reconnect();
    delay(500);
    return;
  }

  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  if (millis() - lastPublish >= interval) {
    lastPublish = millis();

    float kelembapan = dht.readHumidity();
    float suhu = dht.readTemperature();

    if (isnan(kelembapan) || isnan(suhu)) {
      Serial.println("Gagal membaca sensor DHT22! Cek kabel DATA/VCC/GND.");
      return;
    }

    // FORMAT DATA JSON
    char payload[150];
    snprintf(
      payload,
      sizeof(payload),
      "{\"kelembapan\":%.1f,\"suhu\":%.1f}",
      kelembapan,
      suhu
    );

    bool sent = client.publish(mqtt_topic, payload);

    Serial.print("Kelembapan: ");
    Serial.print(kelembapan, 1);
    Serial.print("% | Suhu: ");
    Serial.print(suhu, 1);
    Serial.print("°C");
    Serial.println(sent ? " | MQTT TERKIRIM" : " | MQTT GAGAL");
  }
}
