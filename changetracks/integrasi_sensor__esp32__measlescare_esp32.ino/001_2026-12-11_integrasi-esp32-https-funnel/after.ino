#include <Adafruit_MLX90614.h>
#include <ArduinoJson.h>
#include <HTTPClient.h>
#include <MFRC522.h>
#include <SPI.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <Wire.h>
#include <esp_system.h>
#include <stdio.h>

#include "secrets.h"

// Pin ESP32 sesuai wiring yang diberikan.
static constexpr uint8_t MLX_SDA_PIN = 21;
static constexpr uint8_t MLX_SCL_PIN = 22;
static constexpr uint8_t RFID_SS_PIN = 5;
static constexpr uint8_t RFID_RST_PIN = 27;
static constexpr uint8_t RFID_SCK_PIN = 18;
static constexpr uint8_t RFID_MISO_PIN = 19;
static constexpr uint8_t RFID_MOSI_PIN = 23;

static constexpr float MIN_BODY_TEMP_C = 30.0f;
static constexpr float MAX_BODY_TEMP_C = 45.0f;
static constexpr uint32_t WIFI_TIMEOUT_MS = 30000;
static constexpr uint32_t HTTP_TIMEOUT_MS = 15000;

MFRC522 rfid(RFID_SS_PIN, RFID_RST_PIN);
Adafruit_MLX90614 mlx;

String apiUrl(const char *path) {
  return String(API_BASE_URL) + path;
}

void connectWifi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Menghubungkan Wi-Fi");

  const uint32_t started = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - started < WIFI_TIMEOUT_MS) {
    delay(500);
    Serial.print('.');
  }
  Serial.println();

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Wi-Fi belum tersambung; akan mencoba lagi.");
    return;
  }

  Serial.println("Wi-Fi tersambung.");
}

bool ensureClock() {
  configTime(0, 0, "pool.ntp.org", "time.google.com");
  for (int attempt = 0; attempt < 30; ++attempt) {
    if (time(nullptr) > 1700000000) {
      return true;
    }
    delay(500);
  }
  Serial.println("Sinkronisasi waktu NTP gagal; HTTPS tidak akan dikirim.");
  return false;
}

int postJson(
    const char *path,
    const String &body,
    const String &sessionToken,
    String &responseBody) {
  if (WiFi.status() != WL_CONNECTED || time(nullptr) <= 1700000000) {
    return -1;
  }

  WiFiClientSecure tls;
  // Memverifikasi sertifikat HTTPS publik memakai CA bundle bawaan ESP32.
  tls.useBuiltinCACertBundle();

  HTTPClient http;
  http.setTimeout(HTTP_TIMEOUT_MS);
  if (!http.begin(tls, apiUrl(path))) {
    return -1;
  }

  http.addHeader("Content-Type", "application/json");
  http.addHeader("X-Kiosk-Key", KIOSK_API_KEY);
  if (sessionToken.length() > 0) {
    http.addHeader("X-Kiosk-Session", sessionToken);
  }

  const int statusCode = http.POST(body);
  if (statusCode > 0) {
    responseBody = http.getString();
  }
  http.end();
  return statusCode;
}

String readUidHex() {
  String uid;
  uid.reserve(rfid.uid.size * 2);
  for (byte i = 0; i < rfid.uid.size; ++i) {
    if (rfid.uid.uidByte[i] < 0x10) {
      uid += '0';
    }
    uid += String(rfid.uid.uidByte[i], HEX);
  }
  uid.toUpperCase();
  return uid;
}

String makeEventId() {
  char mac[17];
  snprintf(mac, sizeof(mac), "%012llX",
           static_cast<unsigned long long>(ESP.getEfuseMac()));
  return String(mac) + "-" + String(millis()) + "-" + String(esp_random(), HEX);
}

void revokeSession(const String &sessionToken) {
  String response;
  const int statusCode = postJson("/kiosk-session/revoke", "{}", sessionToken, response);
  if (statusCode != 200) {
    Serial.printf("Sesi belum berhasil ditutup (HTTP %d).\n", statusCode);
  }
}

void processCard(const String &uid, float objectTemp, float ambientTemp) {
  JsonDocument identifyBody;
  identifyBody["rfid_uid"] = uid;
  String requestBody;
  serializeJson(identifyBody, requestBody);

  String responseBody;
  int statusCode = postJson(
      "/kiosk-session/identify-rfid", requestBody, "", responseBody);
  if (statusCode != 200) {
    Serial.printf("Kartu ditolak atau perangkat belum terdaftar (HTTP %d).\n", statusCode);
    return;
  }

  JsonDocument sessionResponse;
  if (deserializeJson(sessionResponse, responseBody)) {
    Serial.println("Respons sesi tidak dapat dibaca.");
    return;
  }
  const char *tokenValue = sessionResponse["access_token"] | "";
  if (tokenValue[0] == '\0') {
    Serial.println("Backend tidak mengembalikan token sesi.");
    return;
  }
  const String sessionToken(tokenValue);

  JsonDocument readingBody;
  readingBody["event_id"] = makeEventId();
  readingBody["device_id"] = SENSOR_DEVICE_ID;
  readingBody["rfid_uid"] = uid;
  readingBody["object_temp"] = objectTemp;
  readingBody["ambient_temp"] = ambientTemp;
  readingBody["uptime_ms"] = millis();
  readingBody["source_format"] = "esp32";
  serializeJson(readingBody, requestBody);

  responseBody = "";
  statusCode = postJson(
      "/kiosk-session/reading", requestBody, "", responseBody);
  if (statusCode != 200) {
    Serial.printf("Pengiriman telemetri gagal (HTTP %d).\n", statusCode);
    revokeSession(sessionToken);
    return;
  }

  JsonDocument readingResponse;
  if (deserializeJson(readingResponse, responseBody) ||
      String(readingResponse["status"] | "") != "ACCEPTED") {
    Serial.println("Backend mencatat telemetri sebagai ditolak.");
    revokeSession(sessionToken);
    return;
  }

  JsonDocument gejalaBody;
  gejalaBody["Suhu"] = objectTemp;
  gejalaBody["Batuk"] = nullptr;
  serializeJson(gejalaBody, requestBody);

  responseBody = "";
  statusCode = postJson(
      "/kiosk-session/gejala", requestBody, sessionToken, responseBody);
  if (statusCode == 201) {
    Serial.println("Pembacaan diterima dan catatan gejala tersimpan.");
  } else {
    Serial.printf("Telemetri tercatat, tetapi catatan gejala gagal (HTTP %d).\n", statusCode);
  }

  revokeSession(sessionToken);
}

void setup() {
  Serial.begin(115200);
  delay(300);

  connectWifi();
  if (WiFi.status() == WL_CONNECTED) {
    ensureClock();
  }

  Wire.begin(MLX_SDA_PIN, MLX_SCL_PIN);
  if (!mlx.begin()) {
    Serial.println("MLX90614 tidak ditemukan; periksa SDA/SCL dan catu daya.");
  }

  SPI.begin(RFID_SCK_PIN, RFID_MISO_PIN, RFID_MOSI_PIN, RFID_SS_PIN);
  rfid.PCD_Init();
  Serial.println("MFRC522 siap. Tempelkan kartu pasien yang sudah terdaftar.");
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    connectWifi();
    if (WiFi.status() == WL_CONNECTED) {
      ensureClock();
    }
    delay(500);
    return;
  }

  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) {
    delay(50);
    return;
  }

  const String uid = readUidHex();
  const float objectTemp = mlx.readObjectTempC();
  const float ambientTemp = mlx.readAmbientTempC();

  if (isnan(objectTemp) || objectTemp < MIN_BODY_TEMP_C || objectTemp > MAX_BODY_TEMP_C) {
    Serial.println("Suhu objek di luar rentang pencatatan (30–45 °C); kartu dilewati.");
  } else if (isnan(ambientTemp)) {
    Serial.println("Pembacaan suhu ambien gagal; kartu dilewati.");
  } else {
    processCard(uid, objectTemp, ambientTemp);
  }

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
  delay(2500);
}
