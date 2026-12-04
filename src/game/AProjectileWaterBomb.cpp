// Unit 0x7F175460-0x7F175D88 (was game/Unk7F175460.cpp):
// AProjectileWaterBomb (include/game/AProjectileWaterBomb.h).

#include <new>
// The original's .rodata has TTextureFactory's strings after "bad_alloc",
// before this unit's floats and vtable.
#include "toshi/TTextureFactory.h"
#include "game/AProjectileWaterBomb.h"
#include "game/ACalamitous.h"
#include "game/ANTCharEntity.h"
#include "game/ASoundManager.h"
#include "game/TUnk7F063540.h"
#include "game/TUnk801958E8.h"
#include "game/TUnk80195D60.h"

// Pooled names (a TPString8Initialiser table fills them in).
extern TPString8 lbl_80197070;
extern TPString8 lbl_80197074;
extern const TUINT32 lbl_80198068;
extern const TFLOAT lbl_801984C8;

TDEFINE_CLASS(AProjectileWaterBomb, AProjectile, 0x10000, 16);

AProjectileWaterBomb::AProjectileWaterBomb()
    : AProjectile(0x1E), m_pUnk44(TNULL), m_pUnk50(TNULL),
      m_oUnk54(this, 0xF4A023FF, 3.0f)
{
    m_pUnk48[1] = m_pUnk48[0] = TNULL;
    m_fUnk64 = 0.0f;
}

AProjectileWaterBomb::~AProjectileWaterBomb() {}

// Set a particle's angles (m_vUnk40) or its 0x30 vector, unless its flags
// say otherwise: bit 0 takes z only, bit 2 keeps the old values. The zeros
// are parameters (loaded once, before the flag test), and ProDG emits the
// three stores in reverse order (z, y, x).
static inline void SetRotation(AParticle *a_pParticle, TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ)
{
    TUINT32 uiFlags = a_pParticle->m_uiUnk68;
    if (uiFlags & 0x1) {
        a_pParticle->m_vUnk40.z = a_fZ;
    } else if (!(uiFlags & 0x4)) {
        a_pParticle->m_vUnk40.x = a_fX;
        a_pParticle->m_vUnk40.y = a_fY;
        a_pParticle->m_vUnk40.z = a_fZ;
    }
}

static inline void SetUnk30(AParticle *a_pParticle, TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ)
{
    TUINT32 uiFlags = a_pParticle->m_uiUnk68;
    if (uiFlags & 0x1) {
        a_pParticle->m_vUnk30.z = a_fZ;
    } else if (!(uiFlags & 0x4)) {
        a_pParticle->m_vUnk30.x = a_fX;
        a_pParticle->m_vUnk30.y = a_fY;
        a_pParticle->m_vUnk30.z = a_fZ;
    }
}

void AProjectileWaterBomb::Unk05(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    m_fUnk64 = 0.0f;
    m_vUnk10 = a_rUnk10;
    m_vUnk20 = a_rUnk20;
    m_iUnk30 = 1;
    Unk7F16C540();

    m_pUnk44 = (AParticleSystemGeneric *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80197070, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
    if (m_pUnk44) {
        AParticleEmitter *pObj = ((AParticleSystemGeneric *)m_pUnk44)->GetEmitter(lbl_80197070);
        for (TINT i = 0; i <= 1; i++) {
            m_pUnk48[i] = pObj->Unk7F233D80();
            if (m_pUnk48[i] == TNULL)
                continue;

            m_pUnk48[i]->m_vUnk10 = a_rUnk10;
            SetRotation(m_pUnk48[i], 0.0f, 0.0f, (TFLOAT)i * lbl_801984C8);
        }
    }

    if (m_pUnk48[0])
        SetUnk30(m_pUnk48[0], 0.0f, 0.0f, lbl_801984C8);
    if (m_pUnk48[1])
        SetUnk30(m_pUnk48[1], 0.0f, 0.0f, -lbl_801984C8);

    m_oUnk54.Unk7F1E1740();
    m_pUnk50 = (AParticleSystemGeneric *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80197074, m_vUnk10, TVector4::VEC_NEGY, TTRUE);
}

void AProjectileWaterBomb::Unk06()
{
    if (m_iUnk30 == 0)
        return;

    m_oUnk54.Unk7F1E187C();
    for (TINT i = 0; i <= 1; i++) {
        if (m_pUnk48[i]) {
            m_pUnk48[i]->Reset();
            m_pUnk48[i] = TNULL;
        }
    }
    if (m_pUnk44) {
        m_pUnk44->Unk7F22CF78();
        m_pUnk44 = TNULL;
    }
    if (m_pUnk50) {
        m_pUnk50->Unk7F22CF48(0, 1);
        m_pUnk50 = TNULL;
    }
    TUnk80195D60::ms_pSingleton->Unk7F1E1590(m_vUnk10, TVector4::VEC_NEGY, 0, 2.0f);
    AProjectile::Unk06();
}

void AProjectileWaterBomb::Unk07()
{
    Unk06();
}

// The shadow is showing (it holds a particle).
static inline TBOOL HasParticle(const TUnk7F1E16F0 &a_rShadow)
{
    return a_rShadow.m_pUnk8 != TNULL;
}

void AProjectileWaterBomb::Unk03(TFLOAT a_fDeltaTime)
{
    if (m_iUnk30 == 0)
        return;

    m_fUnk64 += a_fDeltaTime;
    if (m_fUnk64 > 5.0f) {
        Unk06();
        return;
    }

    m_vUnk20.y += a_fDeltaTime * 13.0f;
    TVector4 vStart = m_vUnk10;
    TVector4 vDirection = m_vUnk20;
    vDirection.Normalise();
    AProjectile::Unk03(a_fDeltaTime);

    if (m_pUnk48[0])
        m_pUnk48[0]->m_vUnk10 = m_vUnk10;
    if (m_pUnk48[1])
        m_pUnk48[1]->m_vUnk10 = m_vUnk10;
    if (m_pUnk50)
        m_pUnk50->m_vPosition = m_vUnk10;

    TFLOAT fDistance = TVector4::Distance(vStart, m_vUnk10);
    TUnk7F063540Hits oHits;
    oHits.m_iCount = 0;
    TUnk7F0649Hit *pHit = oHits.m_aHits;
    for (TINT i = 0; i < 0x100; i++) {
        pHit->m_iUnk0 = 0;
        pHit->m_iUnk4 = -1;
        pHit->m_iUnk8 = -1;
        pHit->m_fUnkC = -1.0f;
        pHit->m_iUnk10 = 0;
        pHit++;
    }

    TUnk7F063540WaterBombResult *pResult = (TUnk7F063540WaterBombResult *)TUnk801958E8::ms_pSingleton->Unk7F063540(
        vStart, vDirection, fDistance, &oHits, m_pUnk40->m_pUnk20, TNULL, 0, -0x93, lbl_80198068);
    if (pResult != TNULL && !pResult->m_pUnk34->IsA(&ACalamitous::ms_oClass)) {
        TVector4 vSound = vStart + vDirection * fDistance;
        ASoundManager::ms_pSingleton->Unk7F03CE84(0x10A, *(const TVector3 *)&vSound, -1.0f);

        if (pResult->m_pUnk34->IsA(&ANTCharEntity::ms_oClass)) {
            TObject &rObject = *pResult->m_pUnk34;
            ANTCharEntity &rEntity = static_cast<ANTCharEntity &>(rObject);
            if (rEntity.Unk7F0803B8() == TNULL) {
                rEntity.Unk7F084650(m_pUnk40 ? static_cast<TObject *>(m_pUnk40) : TNULL, 0x63, &vSound);
            }
        }
        Unk06();
        return;
    }

    if (HasParticle(m_oUnk54) == TTRUE)
        m_oUnk54.Unk7F1E18F0();
}

TFLOAT AProjectileWaterBomb::UnkStripped1() { return -1.0f; }
TFLOAT AProjectileWaterBomb::UnkStripped2() { return 0.0f; }
