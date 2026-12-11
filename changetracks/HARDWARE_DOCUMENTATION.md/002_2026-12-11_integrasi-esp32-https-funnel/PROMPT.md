# Track 002 — `HARDWARE_DOCUMENTATION.md`

- **Waktu:** 2026-12-11T05:30:10+00:00
- **Berkas:** `HARDWARE_DOCUMENTATION.md`
- **Ringkasan:** integrasi-esp32-https-funnel
- **Status sebelum:** ada
- **Status sesudah:** ada
- **Ukuran:** 9900 -> 11526 byte
- **SHA256 sesudah:** 7cd99792e121c0a952e96047af86ac1fa58b95a42484f1c94e46c0c00b962542

## Prompt asli

> buatkan code yang compatible dengan esp32 dong untuk integrasi langsung ke backend docker dengan mengambil tailscale funnel ...

## Alasan / konteks

Menambahkan firmware ESP32 langsung ke API backend melalui Tailscale Funnel, termasuk provisioning autentikasi kiosk dari environment tanpa perubahan skema database.

## Berkas lain yang ikut berubah pada prompt ini

- `.env.example`
- `.gitignore`
- `Documentation.md`
- `HARDWARE_DOCUMENTATION.md`
- `app/core/config.py`
- `app/main.py`
- `docker-compose.yml`
- `integrasi_sensor/esp32/measlescare_esp32.ino`
- `integrasi_sensor/esp32/secrets.example.h`

## Cara memverifikasi

```bash
diff -u before.md after.md    # atau: cat diff.patch
```
