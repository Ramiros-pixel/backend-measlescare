# Track 001 — `app/routers/auth.py`

- **Waktu:** 2026-12-04T04:12:30+00:00
- **Berkas:** `app/routers/auth.py`
- **Ringkasan:** register-dan-login-rfid
- **Status sebelum:** ada
- **Status sesudah:** ada
- **Ukuran:** 2020 -> 3396 byte
- **SHA256 sesudah:** 565befca7cf87fb3965e40951fb4c809db6465f9ae388f8c4f99fe4d03b41316

## Prompt asli

> Tambahkan register akun dengan kartu RFID dan login cukup dengan tap kartu; hubungkan dengan backend, database, dan frontend.

## Alasan / konteks

Simpan UID kartu saat pendaftaran dan terbitkan JWT pada login RFID; role pendaftaran publik dipaksa menjadi User.

## Berkas lain yang ikut berubah pada prompt ini

- `app/schemas/main.py`
- `Documentation.md`
- `dokumentasi_database_erd.md`
- `../frontend-measlescare/src/api/endpoints.ts`
- `../frontend-measlescare/src/auth/AuthContext.tsx`
- `../frontend-measlescare/src/auth/context.ts`
- `../frontend-measlescare/src/pages/LoginPage.tsx`
- `../frontend-measlescare/src/pages/RegisterPage.tsx`

## Cara memverifikasi

```bash
diff -u before.py after.py    # atau: cat diff.patch
```
