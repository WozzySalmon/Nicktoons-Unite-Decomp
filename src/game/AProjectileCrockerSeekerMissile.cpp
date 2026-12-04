// Unit 0x7F16F954-0x7F17031C (was game/Unk7F16F954.cpp):
// AProjectileCrockerSeekerMissile (include/game/AProjectileCrockerSeekerMissile.h).

#include <new>
// The original's .rodata has TTextureFactory's strings after "bad_alloc",
// before this unit's floats and vtable.
#include "toshi/TTextureFactory.h"
#include "game/AProjectileCrockerSeekerMissile.h"
#include "game/ACalamitous.h"
#include "game/APlayerEntity.h"
#include "game/TUnk801958E8.h"
#include "game/TUnk7F063540.h"

// Pooled names (a TPString8Initialiser table fills them in).
extern TPString8 lbl_80196EF4;
extern TPString8 lbl_80196EF8;
extern TPString8 lbl_80196F00;
extern TPString8 lbl_80196F04;

extern TINT lbl_80198068 __asm__("lbl_80198068");
extern const TFLOAT lbl_801984F0;

// The two distance helpers in game/Unk7F16C7F8.cpp. The first ignores its
// last two vector arguments; the caller still passes them.
void Unk7F16D8D4(TFLOAT *a_pOut0, TFLOAT *a_pOut1, const TVector4 &a_rUnk20,
                 const TVector4 &a_rVector, const TVector4 &a_rUnk10) __asm__("fn_7F16D8D4");
void Unk7F16DA10(TFLOAT *a_pOut0, TFLOAT *a_pOut1, const TVector4 &a_rUnk20,
                 TFLOAT a_f1, TFLOAT a_f2, const TVector4 &a_rVector,
                 const TVector4 &a_rUnk10, TFLOAT a_f3, TFLOAT a_f4) __asm__("fn_7F16DA10");

TDEFINE_CLASS(AProjectileCrockerSeekerMissile, AProjectile, 0x10000, 16);

AProjectileCrockerSeekerMissile::AProjectileCrockerSeekerMissile()
    : AProjectile(0x1A)
{
}

AProjectileCrockerSeekerMissile::~AProjectileCrockerSeekerMissile() {}

TUnk7F1700B4::TUnk7F1700B4()
{
    m_iUnk08 = 0;
}

AProjectileCrockerSeekerMissile *TUnk7F1700B4::Unk7F1700C0()
{
    return static_cast<AProjectileCrockerSeekerMissile *>(this);
}

void TUnk7F1700B4::Unk7F1700C8(const TVector4 &a_rVector)
{
    if (m_iUnk08 == 0) {
        Unk7F16D8D4(&m_fUnk00, &m_fUnk04, Unk7F1700C0()->m_vUnk20, a_rVector,
                    Unk7F1700C0()->m_vUnk10);
        m_iUnk08 = 1;
    }
}

void TUnk7F1700B4::Unk7F170134(TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, const TVector4 &a_rVector, TFLOAT a_f4)
{
    if (m_iUnk08 != 0) {
        TVector4 oVector(Unk7F1700C0()->m_vUnk20);
        Unk7F16DA10(&m_fUnk00, &m_fUnk04, oVector, a_f1, a_f2, a_rVector,
                    Unk7F1700C0()->m_vUnk10, a_f3, a_f4);
        Unk7F1700C0()->m_vUnk20 = oVector;
    }
}

void AProjectileCrockerSeekerMissile::Unk05(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    m_fUnk58 = 0.0f;
    m_fUnk5C = 0.0f;
    m_vUnk10 = a_rUnk10;
    m_vUnk20 = a_rUnk20;
    m_iUnk30 = 1;
    Unk7F16C540();

    TVector4 oDirection(m_vUnk20);
    oDirection.Normalise();
    m_pUnk64 = (AParticleSystemGeneric *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
        lbl_80196F04, m_vUnk10, oDirection, TTRUE);
    m_pUnk60 = (AParticleSystemGeneric *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
        lbl_80196EF4, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
    if (m_pUnk60) {
        AParticleEmitter *pObj = ((AParticleSystemGeneric *)m_pUnk60)->GetEmitter(lbl_80196EF4);
        m_pUnk68 = pObj->Unk7F233D80();
        if (m_pUnk68) {
            m_pUnk68->m_fUnk5C = 1.0f;
            m_pUnk68->m_vUnk10 = m_vUnk10;
        }
    } else {
        m_pUnk68 = TNULL;
    }
}

void AProjectileCrockerSeekerMissile::Unk03(TFLOAT a_fDeltaTime)
{
    TVector4 oVector(m_pUnk54->m_vTranslation);
    TVector4 *pVector = m_pUnk54->Unk7F084640();
    oVector.y -= pVector->y * 0.5f;

    m_fUnk5C += a_fDeltaTime;
    if (!(m_fUnk5C <= 0.25f))
        Unk7F1700C8(oVector);
    TFLOAT fAngle = 450.0f;
    Unk7F170134(a_fDeltaTime, fAngle * 0.0174532942f, 10.0f, oVector, 8.0f);

    TVector4 oPrevious(m_vUnk10.x, m_vUnk10.y, m_vUnk10.z, m_vUnk10.w);
    AProjectile::Unk03(a_fDeltaTime);

    if (m_pUnk64) {
        m_pUnk64->m_vPosition = m_vUnk10;
    }
    if (m_pUnk68) {
        m_pUnk68->m_vUnk10 = m_vUnk10;
    }

    TVector4 oDirection = m_vUnk10 - oPrevious;
    oDirection.Normalise();
    TFLOAT fDistance = TVector4::Distance(oPrevious, m_vUnk10);
    if (!(lbl_801984F0 >= fDistance)) {
        TUnk7F0649Hit aHits[0x100];
        for (TINT i = 0; i < 0x100; i++) {
            TUnk7F0649Hit *pHit = &aHits[i];
            pHit->m_iUnk0 = 0;
            pHit->m_iUnk4 = -1;
            pHit->m_iUnk8 = -1;
            pHit->m_fUnkC = -1.0f;
            pHit->m_iUnk10 = 0;
        }

        TUnk7F068444 *pRayHit = TUnk801958E8::ms_pSingleton->Unk7F063540(
            oPrevious, oDirection, fDistance, aHits, m_pUnk50->m_pUnk20,
            TNULL, 0, -0x294, lbl_80198068);
        if (pRayHit) {
            TUnk7F063540Result *pResult = (TUnk7F063540Result *)pRayHit;
            TObject &rObject = *pResult;
            if (!rObject.GetClass()->IsA(&ACalamitous::ms_oClass)) {
                if (rObject.GetClass()->IsA(&APlayerEntity::ms_oClass)) {
                    TVector4 oScaled = oDirection * fDistance;
                    TVector4 oHit = oPrevious + oScaled;
                    void *pUnk = m_pUnk50 ? (void *)m_pUnk50->m_pUnk18 : TNULL;
                    TVector4 oFinal(oHit);
                    ANTCharEntity &rChar = static_cast<ANTCharEntity &>(rObject);
                    rChar.Unk7F084650(pUnk, 0x5A, &oFinal);
                }
                Unk06();
            }
        }
    }

    m_fUnk58 += a_fDeltaTime;
    if (!(m_fUnk58 <= g_pUnk80195B1C->m_pUnkC->m_fUnkE4))
        Unk06();
}

void AProjectileCrockerSeekerMissile::Unk06()
{
    TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196EF8, m_vUnk10, TVector4::VEC_NEGY, TTRUE);
    TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196F00, m_vUnk10, TVector4::VEC_NEGY, TTRUE);

    if (m_pUnk64) {
        ((AParticleSystemGeneric *)m_pUnk64)->Unk7F22CF48(0, 1);
        m_pUnk64 = TNULL;
    }
    if (m_pUnk68) {
        m_pUnk68->Reset();
        m_pUnk68 = TNULL;
    }
    if (m_pUnk60) {
        m_pUnk60->Unk7F22CF78();
        m_pUnk60 = TNULL;
    }
    AProjectile::Unk06();
}

void AProjectileCrockerSeekerMissile::Unk07()
{
    Unk06();
}
