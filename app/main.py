from fastapi import FastAPI
from fastapi.middleware.cors import CORSMiddleware

from app.core.config import settings
from app.db.session import Base, SessionLocal, engine
from app.db.migrations import migrate_database

# IMPORT MODELS
# Model Gejala, User, dan Role
from app.models import gejala as models

# Model Sistem Pakar
# Import ini diperlukan agar SQLAlchemy mengenali
# seluruh tabel sistem pakar pada Base.metadata.
from app.models import pakar as pakar_models
from app.models import reconciliation as reconciliation_models
from app.models import sensor as sensor_models

# IMPORT SEEDER
from app.seeders.pakar_seeder import (
    seed_master_gejala,
    seed_aturan_pakar,
)

# IMPORT ROUTERS
from app.routers import auth, face, gejala, users, kiosk, kiosk_session
from app.routers import pakar
from app.routers import measles
from app.routers import reconciliation

# FASTAPI APPLICATION
app = FastAPI(
    title=settings.APP_NAME,
    version="1.0.0",
    description=(
        "Backend FastAPI untuk pencatatan gejala kesehatan "
        "dengan deteksi kamera. "
        "Role Admin dapat melihat history seluruh user; "
        "user biasa hanya riwayatnya sendiri."
    ),
)

# CORS CONFIGURATION
app.add_middleware(
    CORSMiddleware,
    allow_origins=["*"],
    allow_credentials=True,
    allow_methods=["*"],
    allow_headers=["*"],
)

# ROUTERS
app.include_router(
    auth.router,
    prefix=settings.API_PREFIX
)

app.include_router(
    users.router,
    prefix=settings.API_PREFIX
)

app.include_router(
    gejala.router,
    prefix=settings.API_PREFIX
)

app.include_router(
    face.router,
    prefix=settings.API_PREFIX
)

app.include_router(
    pakar.router,
    prefix=settings.API_PREFIX
)

app.include_router(
    kiosk.router,
    prefix=settings.API_PREFIX
)

app.include_router(
    kiosk_session.router,
    prefix=settings.API_PREFIX
)

app.include_router(
    measles.router,
    prefix=settings.API_PREFIX
)
app.include_router(
    reconciliation.router,
    prefix=settings.API_PREFIX
)

# DATABASE INITIALIZATION
@app.on_event("startup")
def on_startup() -> None:
    """
    Membuat tabel database jika belum tersedia,
    melakukan seeding role, admin, dan master gejala.
    """

    from app.core.security import hash_password
    from app.models.gejala import KioskDevice, Role, User

    # 1. Membuat tabel yang belum tersedia
    Base.metadata.create_all(bind=engine)

    # 2. Memeriksa dan menambahkan kolom database yang belum tersedia
    migrate_database()

    db = SessionLocal()

    try:
        # 2. Seeder Role
        for rid, name in (
            ("R1", "Admin"),
            ("R2", "User"),
        ):
            if db.get(Role, rid) is None:
                db.add(
                    Role(
                        id_Role=rid,
                        Name=name,
                    )
                )

        db.commit()

        # Sinkronkan satu perangkat kiosk yang dikelola dari environment.
        # Secret hanya disimpan sebagai bcrypt hash di database.
        if settings.KIOSK_API_KEY:
            kiosk_device = db.get(KioskDevice, settings.KIOSK_DEVICE_ID)
            if kiosk_device is None:
                kiosk_device = KioskDevice(
                    id_device=settings.KIOSK_DEVICE_ID,
                    nama_device="ESP32 Kiosk",
                    secret_hash=hash_password(settings.KIOSK_API_KEY),
                    aktif=True,
                )
                db.add(kiosk_device)
            else:
                kiosk_device.secret_hash = hash_password(settings.KIOSK_API_KEY)
            db.commit()
            print(f">> Kiosk device siap: {settings.KIOSK_DEVICE_ID}")

        # 3. Seeder Akun Admin Awal
        if db.get(User, "admin") is None:
            db.add(
                User(
                    NIK="admin",
                    Name="Administrator",
                    Tempat_Tgl_Lahir="-",
                    Golongan_darah=None,
                    Email=None,
                    Alamat="-",
                    password=hash_password("admin123"),
                    id_Role="R1",
                )
            )

            db.commit()

            print(
                ">> Akun admin default dibuat: "
                "NIK=admin / password=admin123"
            )

        # 4. Seeder Master Gejala Sistem Pakar
        seed_master_gejala(db)
        
        # 5. Seeder Aturan Pakar
        seed_aturan_pakar(db)

    except Exception:
        db.rollback()
        raise

    finally:
        db.close()

# ROOT / HEALTH CHECK
@app.get("/", tags=["Meta"])
def root():
    """Health check sederhana."""

    return {
        "status": "ok",
        "app": settings.APP_NAME,
    }


# RUN APPLICATION

if __name__ == "__main__":
    import uvicorn

    uvicorn.run(
        app,
        host="127.0.0.1",
        port=8000,
    )
