# Track 001 — `integrasi_sensor/esp32/measlescare_esp32.ino`

- **Waktu:** 2026-12-11T05:30:10+00:00
- **Berkas:** `integrasi_sensor/esp32/measlescare_esp32.ino`
- **Ringkasan:** integrasi-esp32-https-funnel
- **Status sebelum:** BELUM ADA
- **Status sesudah:** ada
- **Ukuran:** 0 -> 6783 byte
- **SHA256 sesudah:** 16a7d43e68a3dd752e3d30d8879b1cbc44bd171ac7db7d2841effec0bf73380a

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
diff -u before.ino after.ino    # atau: cat diff.patch
```
