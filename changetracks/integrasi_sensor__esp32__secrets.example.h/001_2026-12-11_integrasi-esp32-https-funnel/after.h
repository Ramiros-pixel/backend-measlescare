#pragma once

// Salin menjadi secrets.h. secrets.h diabaikan Git.
#define WIFI_SSID "GANTI_DENGAN_SSID_WIFI"
#define WIFI_PASSWORD "GANTI_DENGAN_PASSWORD_WIFI"

// Gunakan secret KIOSK_API_KEY yang sama dengan environment backend.
#define KIOSK_API_KEY "GANTI_DENGAN_KUNCI_PERANGKAT_KIOSK"

// Funnel menyediakan API pada mount /api melalui HTTPS port 443.
#define API_BASE_URL "https://orangepi4pro-2.tail2d4b04.ts.net/api"

// Harus ada di allowlist MQTT_ALLOWED_DEVICES backend.
#define SENSOR_DEVICE_ID "ESP32_SENSOR_01"
