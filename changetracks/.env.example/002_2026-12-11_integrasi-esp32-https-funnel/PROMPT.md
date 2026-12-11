# Track 002 — `.env.example`

- **Waktu:** 2026-12-11T05:30:10+00:00
- **Berkas:** `.env.example`
- **Ringkasan:** integrasi-esp32-https-funnel
- **Status sebelum:** ada
- **Status sesudah:** ada
- **Ukuran:** 532 -> 563 byte
- **SHA256 sesudah:** fd55eee8c53821a9ada6da58d37faa1802781d987c0dbfa6a219ee6b14e12382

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
diff -u before.example after.example    # atau: cat diff.patch
```
