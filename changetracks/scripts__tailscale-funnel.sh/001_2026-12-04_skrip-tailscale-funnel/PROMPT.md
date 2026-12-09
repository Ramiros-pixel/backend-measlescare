# Track 001 — `scripts/tailscale-funnel.sh`

- **Waktu:** 2026-12-04T04:34:26+00:00
- **Berkas:** `scripts/tailscale-funnel.sh`
- **Ringkasan:** skrip-tailscale-funnel
- **Status sebelum:** BELUM ADA
- **Status sesudah:** ada
- **Ukuran:** 0 -> 1250 byte
- **SHA256 sesudah:** 491c47c21a8fe6afe4a29ff9c98f93fc2f513de1154a2e45f21443f4bb4200be

## Prompt asli

> integrasikan backend dengan menggunakan funnel tailscale

## Alasan / konteks

Menambahkan helper untuk mengaktifkan, memeriksa status, dan menonaktifkan Funnel secara terarah pada /api; backend tetap loopback.

## Berkas lain yang ikut berubah pada prompt ini

- `Documentation.md`

## Cara memverifikasi

```bash
diff -u before.sh after.sh    # atau: cat diff.patch
```
