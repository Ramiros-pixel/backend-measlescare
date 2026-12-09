import re

from fastapi import APIRouter, Depends, HTTPException, status
from sqlalchemy.exc import IntegrityError

from app.core.security import (
    CurrentUser,
    DbSession,
    create_access_token,
    hash_password,
    role_name,
    verify_password,
)
from app.core.constants import RFID_UID_PATTERN
from app.core.rate_limit import rate_limit_rfid
from app.models.gejala import PatientCard, User
from app.schemas.main import LoginRequest, RFIDLoginRequest, Token, UserCreate, UserOut

router = APIRouter(prefix="/auth", tags=["Auth"])


def _to_user_out(db, user: User) -> UserOut:
    data = UserOut.model_validate(user)
    data.role_name = role_name(db, user.id_Role)
    return data


@router.post("/register", response_model=UserOut, status_code=status.HTTP_201_CREATED)
def register(payload: UserCreate, db: DbSession):
    """Daftar akun pasien dan tautkan kartu RFID ke NIK."""
    rfid_uid = payload.rfid_uid.strip().upper()
    if not re.fullmatch(RFID_UID_PATTERN, rfid_uid):
        raise HTTPException(status_code=422, detail="UID RFID harus 4-32 karakter heksadesimal")
    if db.get(User, payload.NIK):
        raise HTTPException(status_code=409, detail="NIK sudah terdaftar")
    if db.query(PatientCard).filter(PatientCard.rfid_uid == rfid_uid).first():
        raise HTTPException(status_code=409, detail="Kartu RFID sudah terdaftar")

    user = User(
        NIK=payload.NIK,
        Name=payload.Name,
        Tempat_Tgl_Lahir=payload.Tempat_Tgl_Lahir,
        Alamat=payload.Alamat,
        password=hash_password(payload.password),
        # Pendaftaran publik tidak boleh memilih role Admin.
        id_Role="R2",
    )
    db.add(user)
    db.add(PatientCard(rfid_uid=rfid_uid, NIK=payload.NIK))
    try:
        db.commit()
    except IntegrityError:
        db.rollback()
        raise HTTPException(status_code=409, detail="NIK atau kartu RFID sudah terdaftar")
    db.refresh(user)
    return _to_user_out(db, user)


@router.post("/login", response_model=Token)
def login(payload: LoginRequest, db: DbSession):
    """Login dengan NIK + password. Mengembalikan JWT (pakai header Bearer)."""
    user = db.get(User, payload.NIK)
    if user is None or not verify_password(payload.password, user.password):
        raise HTTPException(
            status_code=status.HTTP_401_UNAUTHORIZED,
            detail="NIK atau password salah",
        )
    return Token(access_token=create_access_token(nik=user.NIK, id_role=user.id_Role))


@router.post("/login/rfid", response_model=Token, dependencies=[Depends(rate_limit_rfid)])
def login_rfid(payload: RFIDLoginRequest, db: DbSession):
    """Login pasien dengan kartu RFID yang sudah ditautkan saat pendaftaran."""
    rfid_uid = payload.rfid_uid.strip().upper()
    if not re.fullmatch(RFID_UID_PATTERN, rfid_uid):
        raise HTTPException(status_code=401, detail="Kartu RFID tidak terdaftar")
    card = db.query(PatientCard).filter(PatientCard.rfid_uid == rfid_uid).first()
    user = db.get(User, card.NIK) if card else None
    if user is None or user.id_Role != "R2":
        raise HTTPException(status_code=401, detail="Kartu RFID tidak terdaftar")
    return Token(access_token=create_access_token(nik=user.NIK, id_role=user.id_Role))


@router.get("/me", response_model=UserOut)
def me(user: CurrentUser, db: DbSession):
    """Profil user yang sedang login."""
    return _to_user_out(db, user)
