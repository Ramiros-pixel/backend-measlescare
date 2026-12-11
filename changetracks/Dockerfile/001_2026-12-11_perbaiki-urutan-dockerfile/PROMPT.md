# Track 001 — `Dockerfile`

- **Waktu:** 2026-12-11T03:57:28+00:00
- **Berkas:** `Dockerfile`
- **Ringkasan:** perbaiki-urutan-dockerfile
- **Status sebelum:** ada
- **Status sesudah:** ada
- **Ukuran:** 802 -> 652 byte
- **SHA256 sesudah:** 8a755f376473641682ea809fbfae4f6fda9263899991bc69d6b4c0610dd1cdd4

## Prompt asli

> kenapa ketika build docker error langsung speerti ini

## Alasan / konteks

requirements.txt disalin pada direktori default sebelum WORKDIR /app; instruksi install berikutnya berjalan dari /app dan gagal menemukan file. Pindahkan WORKDIR ke awal dan hilangkan langkah install/copy duplikat.

## Berkas lain yang ikut berubah pada prompt ini

- `requirements.txt`

## Cara memverifikasi

```bash
diff -u before.txt after.txt    # atau: cat diff.patch
```
