# Track 001 — `.gitignore`

- **Waktu:** 2026-12-11T05:30:10+00:00
- **Berkas:** `.gitignore`
- **Ringkasan:** integrasi-esp32-https-funnel
- **Status sebelum:** ada
- **Status sesudah:** ada
- **Ukuran:** 513 -> 547 byte
- **SHA256 sesudah:** 5bb92b53cdda5483b3f68cca8a9b53ba15c40f576085e40994b48149fc7ab482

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
diff -u before.txt after.txt    # atau: cat diff.patch
```
