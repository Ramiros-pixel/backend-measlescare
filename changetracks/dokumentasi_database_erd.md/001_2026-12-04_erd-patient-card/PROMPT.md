# Track 001 — `dokumentasi_database_erd.md`

- **Waktu:** 2026-12-04T04:12:30+00:00
- **Berkas:** `dokumentasi_database_erd.md`
- **Ringkasan:** erd-patient-card
- **Status sebelum:** ada
- **Status sesudah:** ada
- **Ukuran:** 4204 -> 5238 byte
- **SHA256 sesudah:** 9e629a2ad7cc190bb15c7ed94d00e5ee9eaa83e1fe47abf1d36979b7bf57eca4

## Prompt asli

> Tambahkan register akun dengan kartu RFID dan login cukup dengan tap kartu; hubungkan dengan backend, database, dan frontend.

## Alasan / konteks

Dokumentasikan tabel patient_cards yang telah digunakan ORM untuk menautkan UID kartu ke akun.

## Berkas lain yang ikut berubah pada prompt ini

- `app/models/gejala.py`
- `Documentation.md`

## Cara memverifikasi

```bash
diff -u before.md after.md    # atau: cat diff.patch
```
