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
extern TINT lbl_80198068;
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
        AParticleEmitter *pEffect = ((AParticleSystemGeneric *)m_pUnk44)->Unk7F22CE88(lbl_80197070);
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

void AProjectileGruntBomb::Unk03(TFLOAT a_fDeltaTime)
{
    if (m_iUnk30 == 0)
        return;

    if (m_iUnk50 != 0) {
        m_fUnk58 += a_fDeltaTime;
        if (!(m_fUnk58 <= 1.0f))
            m_fUnk58 = 1.0f;

        TMatrix44 oMatrix;
        {
            TRef<AModelInstance> oModel(m_pUnk40->m_pAnimD0->GetModelInstance());
            oModel->Unk7F05C25C(m_iUnk54, oMatrix);
        }
        m_vUnk10 = oMatrix.AsBasisVector4(BASISVECTOR_RIGHT);

        for (TINT i = 0; i < 2; ++i) {
            AParticle *pParticle = m_apUnk48[i];
            if (pParticle) {
                pParticle->m_vUnk10 = m_vUnk10;
                pParticle->m_fUnk5C = m_fUnk58;
            }
        }
        Unk7F186B90(a_fDeltaTime);
        Unk7F16C540();
    } else {
        m_vUnk20.y += a_fDeltaTime * 13.0f;
        TVector4 vDirection(m_vUnk20);
        vDirection.Normalise();
        AProjectile::Unk03(a_fDeltaTime);

        if (m_apUnk48[0])
            m_apUnk48[0]->m_vUnk10 = m_vUnk10;
        if (m_apUnk48[1])
            m_apUnk48[1]->m_vUnk10 = m_vUnk10;
        if (m_pUnk5C)
            m_pUnk5C->m_vUnk20 = m_vUnk10;

        TFLOAT fDistance = TVector4::Distance(m_vUnk10, vDirection);

        TINT iHitType;
        TINT iEffectType;
        if (m_pUnk40->m_iUnk2B4 != 0) {
            iHitType = 0xC1;
            iEffectType = 0x2C;
        } else {
            iHitType = -0x93;
            iEffectType = 0x3B;
        }

        TUnk7F0649List oList;
        TUnk7F0649Hit aHits[256];
        oList.m_pUnk0 = TNULL;
        for (TINT i = 0; i < 256; ++i) {
            aHits[i].m_iUnk0 = 0;
            aHits[i].m_iUnk4 = -1;
            aHits[i].m_iUnk8 = -1;
            aHits[i].m_fUnkC = -1.0f;
            aHits[i].m_iUnk10 = 0;
        }

        // As in AProjectileCrockerSpawnGrunt and AProjectileWaterBomb, the
        // trace hands back a result pointer through a TINT handle.
        TUnk7F068444 *pRayHit = TUnk801958E8::ms_pSingleton->Unk7F063540(
            m_vUnk10, vDirection, fDistance, aHits, m_pUnk40->m_pUnk20, TNULL, 0, iHitType,
            lbl_80198068);
        TUnk7F063540Result *pResult = (TUnk7F063540Result *)pRayHit;
        if (pResult != TNULL) {
            TVector4 vScaled;
            vScaled.Multiply(vDirection, fDistance);
            TVector4 vImpact = m_vUnk10 + vScaled;
            ASoundManager::ms_pSingleton->Unk7F03CE84(0x10A, vImpact.AsVector3(), -1.0f);

            TObject *pVictim = static_cast<TObject *>(pResult);
            if (pVictim->GetClass()->IsA(&ANTCharEntity::ms_oClass)) {
                ANTCharEntity &oVictimEntity = static_cast<ANTCharEntity &>(*pVictim);
                if (oVictimEntity.Unk7F0803B8() == TNULL) {
                    oVictimEntity.Unk7F084650(static_cast<TObject *>(m_pUnk40), 0x3B,
                                              &vImpact);
                }
            } else if (pVictim->GetClass()->IsA(&AShield::ms_oClass)) {
                ANTWorldEntity &oVictimEntity = static_cast<ANTWorldEntity &>(*pVictim);
                oVictimEntity.Unk7F084650(static_cast<TObject *>(m_pUnk40), 0x3B, &vImpact);
            }

            TVector4 vAway;
            vAway.Set(-vDirection.x, -vDirection.y, -vDirection.z, vDirection.w);
            TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196F68, vImpact, vAway, TTRUE);

            TUnk7F0649Iterator oCur;
            TUnk7F0649Iterator oEnd;
            oCur.m_iUnk0 = 0;
            oCur.m_pUnk4 = TNULL;
            Unk7F0649E0(&oCur, &oList);
            oEnd = oCur;

            for (;;) {
                Unk7F0649F4(&oCur, &oList);
                if (oEnd.m_iUnk0 == oCur.m_iUnk0 && oEnd.m_pUnk4 == oCur.m_pUnk4)
                    break;

                TUnk7F0649Hit *pHits = &oCur.m_pUnk4->m_oHit;
                TUnk7F0649Hit *pHit = &pHits[oCur.m_iUnk0];
                TObject *pOther = (TObject *)pHit->m_iUnk10;
                if (pOther == TNULL ||
                    pOther->GetClass()->IsA(&APropPlatform::ms_oClass)) {
                    TUnk80195D50::ms_pSingleton->Unk7F1E0B30(m_pUnk40, iEffectType, &vImpact, 0,
                                              1.0f, 16.0f, -90.0f, 0.35f);
                    break;
                }
                ++oEnd.m_iUnk0;
            }
            Unk07();
        }
    }

    if (m_oUnk60.m_pUnk8 != TNULL)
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
