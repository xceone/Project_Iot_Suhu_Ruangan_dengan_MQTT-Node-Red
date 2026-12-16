# Project IoT Suhu Ruangan dengan MQTT dan Node-RED

Project akhir Internet of Things (IoT): memantau suhu dan kelembapan ruangan
menggunakan sensor DHT22 yang terhubung ke ESP32. Data dikirim melalui
protokol MQTT ke broker, lalu ditampilkan dan diolah dengan Node-RED.

## Perangkat dan Teknologi

- ESP32
- Sensor DHT22 (pin data: GPIO 4)
- MQTT broker (port 1883)
- Node-RED untuk dashboard dan pengolahan data
- Docker untuk menjalankan broker dan Node-RED

## Cara Kerja

1. ESP32 membaca suhu dan kelembapan dari sensor DHT22 setiap 2 detik.
2. Data dikirim ke MQTT broker pada topik `praktikum/iot` dalam format JSON:

   ```json
   {"kelembapan":61.4,"suhu":25.7}
   ```

3. Node-RED menerima data dari topik tersebut, menampilkannya di dashboard,
   dan menyimpannya untuk analisis.

## Konfigurasi

Sebelum mengunggah kode ke ESP32, sesuaikan bagian konfigurasi di
`esp32_dht22_mqtt.ino`:

- `ssid` dan `password`: nama dan password WiFi yang dipakai.
- `mqtt_server`: IP laptop/komputer yang menjalankan MQTT broker.
- `mqtt_user` dan `mqtt_password`: akun MQTT broker.

Nilai pada repositori ini adalah contoh (placeholder), bukan kredensial asli.

## Library Arduino

- WiFi (bawaan ESP32)
- PubSubClient
- DHT sensor library
