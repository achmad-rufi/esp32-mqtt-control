# ESP32 MQTT Control & Web Dashboard

Proyek kendali LED jarak jauh pada **ESP32** menggunakan protokol **MQTT** (`broker.hivemq.com`) lengkap dengan indikator status *Online/Offline* (*Last Will and Testament* / LWT) dan dashboard web berbasis **Paho MQTT over WebSocket Secure (WSS)** yang siap dijalankan di **GitHub Pages (HTTPS)**.

---

## Arsitektur Komunikasi

```mermaid
flowchart LR
    WEB["Web Dashboard (index.html / Paho MQTT)"] <-->|"WSS Port 8884 (TLS)"| BROKER["HiveMQ Public Broker (broker.hivemq.com)"]
    BROKER <-->|"MQTT TCP Port 1883"| ESP["ESP32 (PubSubClient + LED Pin 2)"]
```

* **Topik Kontrol:** `myunique/led/control` (payload: `"ON"` / `"OFF"`).
* **Topik Status (LWT):** `myunique/seruntul/status` (`"Online"` saat terhubung, otomatis `"Offline"` oleh broker via *Last Will* jika koneksi ESP32 terputus).

---

## Struktur Repositori

```text
esp32-mqtt-control/
├── firmware/
│   └── esp32_mqtt_led/
│       └── esp32_mqtt_led.ino    # Firmware ESP32 Wi-Fi + PubSubClient + LWT
├── index.html                    # Dashboard web Paho MQTT (siap GitHub Pages HTTPS)
├── .gitignore
├── LICENSE
└── README.md
```

---

## Cara Menggunakan

1. **Firmware ESP32:**
   * Buka `firmware/esp32_mqtt_led/esp32_mqtt_led.ino` di Arduino IDE.
   * Pasang library **`PubSubClient`** (`WiFi` bawaan core ESP32).
   * Ganti `ssid` dan `password` Wi-Fi Anda, serta sesuaikan nama topik (`topic_control` & `topic_status`) agar unik.
   * Unggah ke board ESP32 (LED kontrol memakai `GPIO 2` / LED bawaan board).
2. **Dashboard Web (`index.html`):**
   * Pastikan konstanta `TOPIC_CONTROL` dan `TOPIC_STATUS` di `index.html` sama dengan yang ada di firmware ESP32.
   * Buka langsung atau aktifkan **GitHub Pages** pada branch `main` (koneksi memakai `broker.hivemq.com:8884` dengan `useSSL: true`).

---

## Lisensi

Proyek ini dilisensikan di bawah [MIT License](LICENSE).
