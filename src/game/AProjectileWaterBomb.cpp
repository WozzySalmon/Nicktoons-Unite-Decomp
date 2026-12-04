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
        AParticleEmitter *pObj = ((AParticleSystemGeneric *)m_pUnk44)->Unk7F22CE88(lbl_80197070);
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

void AProjectileWaterBomb::Unk03(TFLOAT a_fDeltaTime)
{
    if (m_iUnk30 == 0)
        return;

    m_fUnk64 = m_fUnk64 + a_fDeltaTime;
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
        m_pUnk50->m_vUnk20 = m_vUnk10;

    TFLOAT fDistance = TVector4::Distance(vStart, m_vUnk10);
    TUnk7F0649Hit aItems[256];
    for (TINT i = 0; i < 256; i++) {
        aItems[i].m_iUnk0 = 0;
        aItems[i].m_iUnk4 = -1;
        aItems[i].m_iUnk8 = -1;
        aItems[i].m_fUnkC = -1.0f;
        aItems[i].m_iUnk10 = 0;
    }

    TUnk7F068444 *pRayHit = TUnk801958E8::ms_pSingleton->Unk7F063540(
        vStart, vDirection, fDistance, aItems,
        m_pUnk40->m_pUnk20, TNULL, 0, -0x93, lbl_80198068);
    if (pRayHit == 0) {
        if (m_oUnk54.m_pUnk8)
            m_oUnk54.Unk7F1E18F0();
        return;
    }

    TUnk7F063540WaterBombResult *pResult = (TUnk7F063540WaterBombResult *)pRayHit;
    TObject *pObject = pResult->m_pUnk34;
    if (pObject->GetClass()->IsA(&ACalamitous::ms_oClass)) {
        Unk06();
        return;
    }

    TVector4 vScaled;
    vScaled.Multiply(vDirection, fDistance);
    TVector4 vSound = vScaled + vStart;
    ASoundManager::ms_pSingleton->Unk7F03CE84(
        0x10A, *(const TVector3 *)&vSound, -1.0f);

    ANTCharEntity *pEntity = &static_cast<ANTCharEntity &>(static_cast<ANTWorldEntity &>(*pObject));
    if (pEntity->Unk7F07DB8C()) {
        TObject *pOther = m_pUnk40 ? static_cast<TObject *>(m_pUnk40) : TNULL;
        pEntity->Unk7F084650(pOther, 0x63, &vSound);
    }
    Unk06();
}

TFLOAT AProjectileWaterBomb::UnkStripped1() { return -1.0f; }
TFLOAT AProjectileWaterBomb::UnkStripped2() { return 0.0f; }
