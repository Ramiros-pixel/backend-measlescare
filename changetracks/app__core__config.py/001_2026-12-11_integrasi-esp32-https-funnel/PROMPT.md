# Track 001 — `app/core/config.py`

- **Waktu:** 2026-12-11T05:30:10+00:00
- **Berkas:** `app/core/config.py`
- **Ringkasan:** integrasi-esp32-https-funnel
- **Status sebelum:** ada
- **Status sesudah:** ada
- **Ukuran:** 899 -> 973 byte
- **SHA256 sesudah:** 3b61f1434d4acf4344a750607c2b57668dc14c49a85fe52490dca06ab2586eec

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
diff -u before.py after.py    # atau: cat diff.patch
```
