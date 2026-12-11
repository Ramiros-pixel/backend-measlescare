# Track 005 — `Documentation.md`

- **Waktu:** 2026-12-11T05:30:10+00:00
- **Berkas:** `Documentation.md`
- **Ringkasan:** integrasi-esp32-https-funnel
- **Status sebelum:** ada
- **Status sesudah:** ada
- **Ukuran:** 12593 -> 14341 byte
- **SHA256 sesudah:** 443292a1fa1dd53834462aa625b7eaec25ccd6e02b540d3060cb3d72eec7387f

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
