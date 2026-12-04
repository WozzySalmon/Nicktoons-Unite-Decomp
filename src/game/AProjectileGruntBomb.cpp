// Unit 0x7F185EE4-0x7F186D10 (was game/Unk7F185EE4.cpp): AProjectileGruntBomb
// (include/game/AProjectileGruntBomb.h).

#include <new>
// The original's .rodata has TTextureFactory's strings after "bad_alloc",
// before this unit's floats and vtable.
#include "toshi/TTextureFactory.h"
#include "toshi/TRef.h"
#include "game/AAnimatableObject.h"
#include "game/APlayerEntity.h"
#include "game/ANTCharEntity.h"
#include "game/AShield.h"
#include "game/APropPlatform.h"
#include "game/ASoundManager.h"
#include "game/AProjectileGruntBomb.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/TUnk801958E8.h"
#include "game/TUnk7F063540.h"
#include "game/AWeaponShrinkGunTargets.h"

// Pooled names filled in by a TPString8Initialiser table.
extern TPString8 lbl_80196F68;
extern TPString8 lbl_80197070;
extern TPString8 lbl_80197074;
extern const TUINT32 lbl_80198068;
extern const TFLOAT lbl_801984C8;

TDEFINE_CLASS(AProjectileGruntBomb, AProjectile, 0x10000, 16);

AProjectileGruntBomb::AProjectileGruntBomb()
    : AProjectile(0), m_pUnk40(TNULL), m_pUnk44(TNULL), m_iUnk50(0), m_iUnk54(-1),
      m_fUnk58(-1.0f), m_pUnk5C(TNULL), m_oUnk60(this, 0xF4A023FF, 3.0f)
{
    m_iUnk70 = -1;
    m_iUnk74 = 0;
    m_fUnk78 = 0.0f;
    m_apUnk48[0] = TNULL;
    m_apUnk48[1] = TNULL;
}

AProjectileGruntBomb::~AProjectileGruntBomb()
{
}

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

void AProjectileGruntBomb::Unk05(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    m_vUnk10 = a_rUnk10;
    m_vUnk20 = a_rUnk20;
    m_iUnk30 = 1;
    Unk7F16C540();

    m_fUnk58 = 0.0f;
    m_pUnk44 = static_cast<AParticleSystemGeneric *>(TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80197070, TVector4::VEC_ZERO,
                                                        TVector4::VEC_NEGY, TTRUE));
    if (m_pUnk44) {
        AParticleEmitter *pEffect = ((AParticleSystemGeneric *)m_pUnk44)->GetEmitter(lbl_80197070);
        for (TINT i = 0; i <= 1; i++) {
            m_apUnk48[i] = pEffect->Unk7F233D80();
            if (m_apUnk48[i] == TNULL)
                continue;

            m_apUnk48[i]->m_vUnk10 = a_rUnk10;
            m_apUnk48[i]->m_fUnk5C = m_fUnk58;
            SetRotation(m_apUnk48[i], 0.0f, 0.0f, (TFLOAT)i * lbl_801984C8);
        }
    }

    if (m_apUnk48[0])
        SetUnk30(m_apUnk48[0], 0.0f, 0.0f, lbl_801984C8);
    if (m_apUnk48[1])
        SetUnk30(m_apUnk48[1], 0.0f, 0.0f, -lbl_801984C8);

    m_oUnk60.Unk7F1E1740();
    Unk7F186ADC(TTRUE);
}

void AProjectileGruntBomb::Unk7F186298(const TVector4 &a_rUnk20)
{
    m_vUnk20 = a_rUnk20;
    m_iUnk50 = 0;
    m_pUnk5C = static_cast<AParticleSystemGeneric *>(TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80197074, m_vUnk10,
                                                        TVector4::VEC_NEGY, TTRUE));
    Unk7F186ADC(TFALSE);
}

void AProjectileGruntBomb::Unk07()
{
    Unk06();
}

void AProjectileGruntBomb::Unk06()
{
    Unk7F186ADC(TFALSE);
    if (m_iUnk30 == 0)
        return;

    m_oUnk60.Unk7F1E187C();
    for (TINT i = 0; i < 2; ++i) {
        if (m_apUnk48[i]) {
            m_apUnk48[i]->Reset();
            m_apUnk48[i] = TNULL;
        }
    }
    if (m_pUnk44) {
        m_pUnk44->Unk7F22CF78();
        m_pUnk44 = TNULL;
    }
    if (m_pUnk5C) {
        m_pUnk5C->Unk7F22CF48(0, 1);
        m_pUnk5C = TNULL;
    }
    AProjectile::Unk06();
    m_pUnk40 = TNULL;
    m_iUnk54 = -1;
    m_iUnk50 = 0;
}

// The shadow is showing (it holds a particle).
static inline TBOOL HasParticle(const TUnk7F1E16F0 &a_rShadow)
{
    return a_rShadow.m_pUnk8 != TNULL;
}

void AProjectileGruntBomb::Unk03(TFLOAT a_fDeltaTime)
{
    if (m_iUnk30 == 0)
        return;

    if (m_iUnk50 != 0) {
        m_fUnk58 += a_fDeltaTime;
        if (!(m_fUnk58 <= 1.0f))
            m_fUnk58 = 1.0f;

        TMatrix44 oMatrix;
        m_pUnk40->m_pAnimD0->GetModelRef()->Unk7F05C25C(m_iUnk54, oMatrix);
        m_vUnk10 = oMatrix.GetTranslation();
        for (TINT i = 0; i <= 1; i++) {
            if (m_apUnk48[i]) {
                m_apUnk48[i]->m_vUnk10 = m_vUnk10;
                m_apUnk48[i]->m_fUnk5C = m_fUnk58;
            }
        }
        Unk7F186B90(a_fDeltaTime);
        Unk7F16C540();
    } else {
        m_vUnk20.y += a_fDeltaTime * 13.0f;
        TVector4 vStart = m_vUnk10;
        TVector4 vDirection = m_vUnk20;
        vDirection.Normalise();
        AProjectile::Unk03(a_fDeltaTime);

        if (m_apUnk48[0])
            m_apUnk48[0]->m_vUnk10 = m_vUnk10;
        if (m_apUnk48[1])
            m_apUnk48[1]->m_vUnk10 = m_vUnk10;
        if (m_pUnk5C)
            m_pUnk5C->m_vPosition = m_vUnk10;

        TFLOAT fDistance = TVector4::Distance(vStart, m_vUnk10);
        TINT iMask;
        TINT iCode;
        if (m_pUnk40->m_iUnk2B4 != 0) {
            iMask = 0xC1;
            iCode = 0x2C;
        } else {
            iMask = -0x93;
            iCode = 0x3B;
        }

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
            vStart, vDirection, fDistance, &oHits, m_pUnk40->m_pUnk20, TNULL, 0, iMask, lbl_80198068);
        if (pResult) {
            TVector4 vSound = vStart + vDirection * fDistance;
            ASoundManager::ms_pSingleton->Unk7F03CE84(0x10A, *(const TVector3 *)&vSound, -1.0f);

            if (pResult->m_pUnk34->IsA(&ANTCharEntity::ms_oClass)) {
                TObject &rObject = *pResult->m_pUnk34;
                ANTCharEntity &rEntity = static_cast<ANTCharEntity &>(rObject);
                if (rEntity.Unk7F0803B8() == TNULL)
                    rEntity.Unk7F084650(m_pUnk40 ? static_cast<TObject *>(m_pUnk40) : TNULL, 0x3B, &vSound);
            } else if (pResult->m_pUnk34->IsA(&AShield::ms_oClass)) {
                TObject &rObject = *pResult->m_pUnk34;
                ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(rObject);
                rEntity.Unk7F084650(m_pUnk40 ? static_cast<TObject *>(m_pUnk40) : TNULL, 0x3B, &vSound);
            }

            TVector4 vBack = vDirection;
            vBack.Set(-vBack.x, -vBack.y, -vBack.z, vBack.w);
            TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196F68, vSound, vBack, TTRUE);

            TUnk7F063540HitsIterator oIt(0, (TUnk7F063540Hits *)TNULL);
            oIt = oHits.Begin();
            while (oIt != oHits.End()) {
                TUnk7F0649Hit &rHit = oIt.m_pHits->m_aHits[oIt.m_iIndex];
                ANTWorldEntity *pEntity = (ANTWorldEntity *)rHit.m_iUnk10;
                if (pEntity == TNULL || pEntity->IsA(&APropPlatform::ms_oClass)) {
                    TUnk80195D50::ms_pSingleton->Unk7F1E0B30(m_pUnk40, iCode, &vSound, 0,
                                                             1.0f, 16.0f, -90.0f, 0.35f);
                    break;
                }
                ++oIt;
            }
            Unk06();
            return;
        }
    }

    if (HasParticle(m_oUnk60) == TTRUE)
        m_oUnk60.Unk7F1E18F0();
}

void AProjectileGruntBomb::Unk7F186ADC(TBOOL a_bStart)
{
    if (a_bStart == 1) {
        ASoundManager *pSound = ASoundManager::ms_pSingleton;
        if (m_iUnk70 == -1) {
            TINT iSound = pSound->Unk7F03CE84(0x10B, m_vUnk10.AsVector3(), -1.0f);
            m_iUnk74 = a_bStart;
            m_iUnk70 = iSound;
            pSound->Unk7F03D768(iSound, 1.0f);
            m_fUnk78 = pSound->Unk7F03D8EC(m_iUnk70);
        }
    } else if (m_iUnk70 != -1) {
        ASoundManager::ms_pSingleton->Unk7F03D078(m_iUnk70);
        m_iUnk70 = -1;
        m_iUnk74 = 0;
    }
}

void AProjectileGruntBomb::Unk7F186B90(TFLOAT a_fDeltaTime)
{
    if (m_iUnk74 == 1) {
        if (!(m_fUnk78 >= 3.0f)) {
            TFLOAT fRemaining = 3.0f - m_fUnk78;
            TFLOAT fVolume = (1.0f / fRemaining) * a_fDeltaTime * 2.5f + m_fUnk78;
            m_fUnk78 = fVolume;
            ASoundManager::ms_pSingleton->Unk7F03D768(m_iUnk70, fVolume);
            return;
        }
        m_iUnk74 = 0;
    }
}



TFLOAT AProjectileGruntBomb::StrippedNegOne() { return -1.0f; }
