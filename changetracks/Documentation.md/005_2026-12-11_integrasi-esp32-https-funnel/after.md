# Documentation API — Huawei ICT Backend

Backend FastAPI untuk pencatatan gejala kesehatan dengan deteksi kamera.

- **Base URL:** `http://localhost:8000`
- **Prefix API:** `/api`
- **Swagger UI (interaktif):** http://localhost:8000/docs
- **OpenAPI JSON:** http://localhost:8000/openapi.json

## Autentikasi

Menggunakan **JWT Bearer Token**. Setiap request ke endpoint terproteksi harus
menyertakan header:

```
Authorization: Bearer <access_token>
```

Token didapat dari `POST /api/auth/login`, berlaku 120 menit (bisa diubah di `.env`).

## Aturan Role

| Role | id_Role | Hak akses |
| :--- | :--- | :--- |
| **Admin** | `R1` | Melihat history/data **seluruh user**, bisa filter per NIK, mengakses daftar user |
| **User** | `R2` | Hanya dapat melihat **riwayat miliknya sendiri** (berdasarkan NIK di token) |

Aturan ini diterapkan otomatis di server: user biasa yang mencoba mengakses data
orang lain mendapat **403 Forbidden**, dan tanpa/with invalid token mendapat **401**.

## Menjalankan

```bash
# 1. aktifkan venv
.venv\Scripts\activate        # Windows

# 2. pastikan MySQL (Laragon) jalan, database db_huawei tersedia

# 3. jalankan server
uvicorn app.main:app --port 8000
```

Saat pertama kali start, aplikasi otomatis membuat tabel sesuai ERD
(`Role`, `Users`, `Gejala`, `Camera`, `Status`) + seed:
- Role `R1`=Admin, `R2`=User
- Akun admin default: **NIK `admin` / password `admin123`** (segera ganti untuk production)

---

## Akses publik dengan Tailscale Funnel

Backend dapat diakses dari internet lewat HTTPS Funnel pada mount `/api`. Compose mengikat port backend ke `127.0.0.1:8000`, jadi backend tidak membuka port 8000 langsung ke jaringan. Skrip menjalankan Funnel pada port HTTPS 443 dan meneruskan `https://<nama-node>.<tailnet>.ts.net/api/...` ke `http://127.0.0.1:8000/...` (Compose mengatur `API_PREFIX=""`).

Prasyarat: Tailscale aktif pada host yang sama dengan backend, MagicDNS dan HTTPS aktif di tailnet, serta kebijakan tailnet mengizinkan Funnel. Akses pertama mungkin meminta persetujuan Funnel di admin Tailscale. Funnel membuat endpoint dapat diakses publik; pastikan rahasia `.env` kuat dan ganti kredensial admin seed (`admin` / `admin123`) sebelum mengaktifkannya.

```bash
cd backend-measlescare
# Pastikan backend dan database berjalan, misalnya: docker compose up -d backend
./scripts/tailscale-funnel.sh enable
./scripts/tailscale-funnel.sh status
```

Matikan mount ini dengan `./scripts/tailscale-funnel.sh disable`. Perintah `disable` hanya menonaktifkan konfigurasi Funnel `/api` pada port 443. Untuk melihat nama host publik, gunakan keluaran `status` atau `tailscale status`.

Untuk frontend yang di-deploy terpisah, set `VITE_API_BASE_URL` ke origin Funnel, misalnya `https://nama-node.nama-tailnet.ts.net` (tanpa `/api`; frontend menambahkan `/api` sendiri). Health check lokal backend tetap `http://127.0.0.1:8000/`.

## Endpoint

### Meta

#### `GET /`
Health check.

```json
{ "status": "ok", "app": "Huawei ICT Backend" }
```

---

### Auth

#### `POST /api/auth/register` — daftar akun baru
Body:

```json
{
  "NIK": "3201234567890001",
  "Name": "Bagas Pratama",
  "Tempat_Tgl_Lahir": "Bandung, 17 Mei 2003",
  "Alamat": "Jl. Merdeka No. 10, Bandung",
  "id_Role": "R2",
  "password": "rahasia123",
  "rfid_uid": "E0040100ABCDEF0001"
}
```

Respons **201**:

```json
{
  "NIK": "3201234567890001",
  "Name": "Bagas Pratama",
  "Tgl_lahir": "2003-05-17",
  "Alamat": "Jl. Merdeka No. 10, Bandung",
  "id_Role": "R2",
  "role_name": "User"
}
```

Error: `409` NIK atau kartu RFID sudah terdaftar · `422` UID bukan 4-32 karakter heksadesimal.
UID dinormalisasi ke huruf besar dan disimpan pada `patient_cards` bersama NIK. Password di-hash **bcrypt** sebelum disimpan. Pendaftaran publik selalu membuat role `R2`; nilai `id_Role` dari klien tidak memberi hak memilih role.

#### `POST /api/auth/login` — login, dapat token
Body:

```json
{ "NIK": "3201234567890001", "password": "rahasia123" }
```

Respons **200**:

```json
{ "access_token": "eyJhbGciOi...", "token_type": "bearer" }
```

Error: `401` NIK atau password salah.

#### `POST /api/auth/login/rfid` — login dengan kartu RFID
Body:

```json
{ "rfid_uid": "E0040100ABCDEF0001" }
```

Respons **200** sama seperti `/api/auth/login` dan berisi JWT Bearer. UID kartu dicocokkan dengan `patient_cards`; hanya akun ber-role User yang dapat login lewat kartu. Frontend kiosk menerima scan dari `GET /api/kiosk/rfid/latest` (reader MFRC522 mengirim melalui MQTT), lalu mengirim UID ke endpoint login ini.
Error: `401` kartu tidak terdaftar atau bukan akun User · `422` format request tidak valid.

Login RFID menerbitkan token sesi aplikasi yang sama dengan login kata sandi. Kartu menjadi kredensial pemegang; siapa pun yang membawa atau menyalin UID dapat menggunakannya.

#### `GET /api/auth/me` — profil user yang sedang login *(Bearer)*
Respons **200**:

```json
{
  "NIK": "3201234567890001",
  "Name": "Bagas Pratama",
  "Tgl_lahir": "2003-05-17",
  "Alamat": "Jl. Merdeka No. 10, Bandung",
  "id_Role": "R2",
  "role_name": "User"
}
```

---

### Users

#### `GET /api/users` — daftar semua user *(khusus Admin)*
Respons **200**: array objek user (sama seperti `/auth/me`).

Error: `403` Akses khusus Admin.

#### `GET /api/users/me` — profil sendiri *(Bearer)*

#### `GET /api/users/{nik}` — detail user *(Bearer)*
- Admin: boleh lihat semua NIK.
- User biasa: hanya NIK sendiri, selain itu **403** · **404** bila tidak ada.

---

### Gejala (riwayat pencatatan)

#### `POST /api/gejala` — catat gejala baru *(Bearer)*
Gejala dicatat atas NIK user yang sedang login. `id_gejala` dibuat otomatis,
`Tanggal` otomatis (waktu server).

Body:

```json
{ "Suhu": 38.2, "Batuk": "kering" }
```

Respons **201**:

```json
{
  "id_gejala": "ee52c46cf5d441a7a21f",
  "NIK": "3201234567890001",
  "Batuk": "kering",
  "Suhu": 38.2,
  "Tanggal": "2026-10-18T18:11:25"
}
```

Validasi: `Suhu` 30–45 · `Batuk` maks 20 karakter.

#### `GET /api/gejala/history` — riwayat gejala *(Bearer)* ⭐ endpoint utama
Mengembalikan riwayat gabungan: gejala + hasil deteksi kamera + laporan.

- **User biasa** → otomatis hanya riwayat miliknya sendiri.
- **Admin** → riwayat **semua user**; opsional filter `?nik=<NIK>`.

Query params:

| Param | Tipe | Keterangan |
| :--- | :--- | :--- |
| `limit` | int (1–200, default 50) | jumlah maksimum catatan |
| `nik` | string | filter NIK (dipakai Admin; user biasa hanya boleh NIK sendiri) |

Respons **200** (contoh):

```json
[
  {
    "id_gejala": "ee52c46cf5d441a7a21f",
    "NIK": "3201234567890001",
    "nama_user": "Bagas Pratama",
    "Batuk": "kering",
    "Suhu": 38.2,
    "Tanggal": "2026-10-18T18:11:25",
    "cameras": [
      {
        "id_cam": "02f7a0b1c77644a7b217",
        "Status": "terdeteksi mengantuk",
        "Tanggal": "2026-10-18T18:11:47",
        "reports": [ { "id_rept": "..." } ]
      }
    ]
  }
]
```

Error: `403` user biasa memaksa `?nik=` milik orang lain.

#### `GET /api/gejala/{id_gejala}` — detail satu gejala *(Bearer)*
Struktur respons sama dengan item history di atas.
Admin: semua · User: miliknya saja (`403`/`404` bila melanggar).

---

### Camera (hasil deteksi)

#### `POST /api/camera` — rekam hasil deteksi kamera *(Bearer)*
Body:

```json
{ "Status": "terdeteksi mengantuk", "id_gejala": "ee52c46cf5d441a7a21f" }
```

Respons **201**:

```json
{
  "id_cam": "02f7a0b1c77644a7b217",
  "Status": "terdeteksi mengantuk",
  "id_gejala": "ee52c46cf5d441a7a21f",
  "Tanggal": "2026-10-18T18:11:47"
}
```

User hanya boleh merekam pada gejala miliknya; Admin pada semua.
Error: `404` id_gejala tidak ditemukan · `403` bukan milik Anda.

#### `GET /api/camera` — daftar rekaman kamera *(Bearer)*
Admin: semua · User: hanya rekaman pada gejala miliknya. Query `limit` sama seperti history.

---

## Integrasi Sensor (MQTT -> Database)

### Mode langsung ESP32 melalui Tailscale Funnel

Firmware ESP32 dapat mengirim data langsung melalui HTTPS pada port 443, tanpa MQTT bridge. URL API memakai mount Funnel `/api`, misalnya `https://orangepi4pro-2.tail2d4b04.ts.net/api`.

Urutan request perangkat:

1. `POST /kiosk-session/identify-rfid` dengan header `X-Kiosk-Key` dan body `{ "rfid_uid": "..." }`. Kartu harus sudah tertaut ke akun di `patient_cards`. Backend membuat sesi kiosk 20 menit dan mengembalikan `access_token`.
2. `POST /kiosk-session/reading` dengan header `X-Kiosk-Key` dan payload telemetri (`event_id`, `device_id`, `rfid_uid`, `object_temp`, `ambient_temp`, `uptime_ms`, `source_format`). Backend mengembalikan status `ACCEPTED` atau status penolakan yang tercatat di `sensor_readings`.
3. Setelah status `ACCEPTED`, `POST /kiosk-session/gejala` dengan header `X-Kiosk-Key`, `X-Kiosk-Session: <access_token>`, dan body `{ "Suhu": 36.7, "Batuk": null }` untuk menyimpan catatan pada `Gejala`.
4. `POST /kiosk-session/revoke` dengan kedua header tersebut untuk menutup sesi.

`KIOSK_API_KEY` dan `KIOSK_DEVICE_ID` pada environment backend mengelola satu perangkat kiosk. Saat startup, backend membuat atau menyegarkan hash secret perangkat di tabel `kioskdevices`; secret mentah tidak disimpan di database. `device_id` pada payload sensor harus tercantum di `MQTT_ALLOWED_DEVICES` (default mencakup `ESP32_SENSOR_01`). Jangan gunakan key yang sama untuk perangkat tambahan.

Sketch Arduino dan contoh konfigurasi pin ESP32 ada di `integrasi_sensor/esp32/`. HTTPS memverifikasi sertifikat CA; jangan menonaktifkan verifikasi TLS. Hasil sensor merupakan alat bantu pencatatan, bukan diagnosis.

Mode MQTT di bawah tetap tersedia untuk publisher/bridge yang sudah ada.

### `GET /api/kiosk-session/reading/latest`

- **Auth:** header `X-Kiosk-Key` dan `X-Kiosk-Session` (sesi aktif, terikat device).
- **Request:** tanpa body.
- **Response 200:** `{ "data": { "event_id": "...", "suhu": 36.7, "received_at": "..." }, "message": "..." }`.
  Bila belum ada data: `{ "data": null, "message": "..." }`.
- **Error:** `401` kunci/sesi tidak valid atau kedaluwarsa; `403` sesi milik device lain.
- Hanya record `ACCEPTED` yang terikat pada sesi dari token dikembalikan.

### `GET /api/kiosk/rfid/latest?after_id=<id>`

- **Auth:** header `X-Kiosk-Key` milik perangkat kiosk aktif.
- **Request:** query `after_id` opsional (integer, default `0`), tanpa body.
- **Response 200:** `{ "data": { "id_reading": 123, "rfid_uid": "..." } }`, atau `{ "data": null }`.
- Scan 15 detik terakhir dikembalikan hanya ke perangkat kiosk; registrasi UID diperiksa oleh endpoint identifikasi.
- Dipakai frontend kiosk untuk mendeteksi scan MQTT; setelah itu frontend memanggil `POST /api/kiosk-session/identify-rfid` untuk membuka sesi skrining.

### `POST /api/kiosk-session/identify-rfid`

- **Auth:** header `X-Kiosk-Key` perangkat kiosk.
- **Request:** `{ "rfid_uid": "E0040100ABCDEF0001" }`.
- **Response 200:** token sesi kiosk dan data pasien (`NIK`, `Name`, `Tempat_Tgl_Lahir`); sesi berlaku 20 menit dan terikat ke perangkat.
- **Error:** `401` perangkat tidak valid; `404` UID/kartu pasien tidak terdaftar; `429` terlalu banyak permintaan.
- Scan kartu terdaftar membuat sesi langsung. Sesi aktif lama pada perangkat yang sama dicabut agar pembacaan sensor tetap terikat ke satu pasien.

Bukan endpoint REST — alur data sensor kiosk ke database. Implementasi lengkap
di folder `integrasi_sensor/` (README di sana), ringkasan:

- **Publisher (firmware)** — `integrasi_sensor/firmware/sensor_publisher.py`,
  berjalan di Orange Pi / Raspberry Pi: membaca RFID (MFRC522) + suhu IR
  (MLX90614), publish JSON QoS 1 ke topik `measlescare/sensor/reading`.
- **Bridge** — `integrasi_sensor/bridge/mqtt_bridge.py`, proses Python terpisah
  dari backend FastAPI: subscribe topik `measlescare/sensor/reading` dan
  meneruskan payload ke endpoint internal `POST /api/kiosk-session/reading`.
  Backend memvalidasi device/sesi dan mencatat pembacaan di `sensor_readings`.
- **Frontend kiosk** — polling endpoint `GET /api/kiosk-session/reading/latest`
  selama langkah suhu. Suhu valid terbaru untuk sesi tersebut mengisi kolom suhu.
- **Broker** — service `mosquitto` di `docker-compose.yml` (port 1883).

Contoh payload publisher:

```json
{
  "device_id": "kiosk-01",
  "event_id": "unique-event-id",
  "rfid_uid": "E0040100ABCDEF0001",
  "suhu": 36.7,
  "sensor": "mlx90614",
  "ts": "2026-11-18T15:04:05+00:00"
}
```

Pembacaan hanya diterima saat ada tepat satu sesi kiosk aktif, device terdaftar
di `MQTT_ALLOWED_DEVICES`, suhu 30-45 °C, dan UID (bila ada) cocok dengan pasien
sesi. Duplikat `event_id` dilewati. Endpoint latest mengharuskan `X-Kiosk-Key`
dan `X-Kiosk-Session` yang valid serta hanya mengembalikan pembacaan ACCEPTED
untuk sesi itu. GPIO & sistem kerja: `HARDWARE_DOCUMENTATION.md`.
Hasil sensor adalah alat bantu pencatatan, bukan diagnosis medis.

---

## Ringkasan Kode Status

| Kode | Arti |
| :--- | :--- |
| 200 | Sukses |
| 201 | Data berhasil dibuat |
| 401 | Token tidak ada / tidak valid / kedaluwarsa |
| 403 | Token valid, tapi bukan Admin / mencoba akses data user lain |
| 404 | Data tidak ditemukan |
| 409 | NIK sudah terdaftar (register) |
| 422 | Body/parameter tidak sesuai skema |

## Struktur Proyek

```
Backend/
├── app/
│   ├── main.py              # entry FastAPI + auto create table + seed
│   ├── core/
│   │   ├── config.py        # konfigurasi (.env)
│   │   └── security.py      # JWT, bcrypt, dependency role Admin/User
│   ├── db/session.py        # engine SQLAlchemy + SessionLocal
│   ├── models/gejala.py     # model ORM: Role, Users, Gejala, Camera, Status
│   ├── schemas/main.py      # skema Pydantic (request/response)
│   └── routers/
│       ├── auth.py          # register, login, me
│       ├── users.py         # list/detail user (Admin)
│       └── gejala.py        # gejala, history, camera
├── .env                     # DATABASE_URL, SECRET_KEY (jangan di-commit)
├── requirements.txt
└── Documentation.md
```

## Catatan Teknis

- Database mengikuti `dokumentasi_database_erd.md`; kolom tambahan `password`
  (VARCHAR 255, bcrypt) ditambahkan pada tabel `Users` untuk autentikasi.
- ORM SQLAlchemy 2.0, driver PyMySQL, sesi database per-request via dependency.
- Password tidak pernah dikirim balik di respons apa pun.
