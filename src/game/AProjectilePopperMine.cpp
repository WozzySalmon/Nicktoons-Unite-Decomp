// Unit 0x7F1875A8-0x7F1891C8 (was game/Unk7F1875A8.cpp):
// AProjectilePopperMine (include/game/AProjectilePopperMine.h).

#include <new>
// The original's .rodata has TTextureFactory's strings after "bad_alloc",
// before this unit's floats and vtable.
#include "toshi/TTextureFactory.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "game/AProjectilePopperMine.h"
#include "game/ANTCharEntity.h"
#include "game/APlayerEntity.h"
#include "game/ARandom.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AShield.h"
#include "game/AShieldPopper.h"
#include "game/AModelManager.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionHitView.h"
#include "game/AEntityHash.h"
#include "game/TUnk80195B70.h"
#include "game/AExplosionManager.h"

// Pooled names (a TPString8Initialiser table fills them in).
extern TPString8 lbl_80196F44;
extern TPString8 lbl_801971BC;
extern TPString8 lbl_801971C0;
extern TPString8 lbl_801971C4;

extern const TFLOAT lbl_801984D0 __asm__("lbl_801984D0");

// Degrees to radians. An inline, because the original multiplies the two
// constants at run time (each function has its own copy of pi / 180 in its
// .rodata: lbl_8008C324, lbl_8008C418).
static inline TFLOAT DegToRad(TFLOAT a_fDegrees)
{
    return a_fDegrees * 0.01745329424738884f;
}

TDEFINE_CLASS(AProjectilePopperMine, AProjectile, 0x10000, 16);

AProjectilePopperMine::AProjectilePopperMine()
    : AProjectile(0xF), m_fUnk60(0.0f), m_iUnk5C(0),
      m_oUnk6C(this, 0xFD8D4BFF, 3.0f)
{
    m_pUnk7C = 0;
}

AProjectilePopperMine::~AProjectilePopperMine()
{
    if (m_pUnk4C) {
        AModelInstance *pModel = m_pUnk4C.Get();
        m_pUnk4C = TNULL;
        lbl_801958A0->DestroyInstance(pModel);
    }
    if (m_pUnk50) {
        AModelInstance *pModel = m_pUnk50.Get();
        m_pUnk50 = TNULL;
        lbl_801958A0->DestroyInstance(pModel);
    }
    if (m_pUnk54) {
        AModelInstance *pModel = m_pUnk54.Get();
        m_pUnk54 = TNULL;
        lbl_801958A0->DestroyInstance(pModel);
    }
}

void AProjectilePopperMine::OnLifeTimeEnd()
{
    if (m_iUnk5C == 3) {
        HitCharactersNearby();
        return;
    }
    Finish();
}

TFLOAT AProjectilePopperMine::GetShadowHeight()
{
    return m_fUnk68;
}

void AProjectilePopperMine::Update(TFLOAT a_fDeltaTime)
{
    if (m_iUnk30 == 0)
        return;

    if (m_iUnk5C != 4)
        CheckTargetsNear();
    if (m_iUnk30 == 0)
        return;

    switch (m_iUnk5C) {
    case 0:
        break;
    case 1: {
        if (m_iUnk58 == 1)
            m_vUnk20.y += a_fDeltaTime * TUnk80195B70::ms_pSingleton->m_pUnk0->m_fUnk20;
        else
            m_vUnk20.y += a_fDeltaTime * 17.0f;

        TVector4 vStart(m_vUnk10);
        TVector4 vDirection(m_vUnk20);
        vDirection.Normalise();
        AProjectile::Update(a_fDeltaTime);

        if (m_pUnk4C) {
            TMatrix44 oMatrix;
            m_pUnk4C->GetMatrix(oMatrix);
            oMatrix.SetTranslation(m_vUnk10);
            oMatrix.LookAtDirection(vDirection, TVector4::VEC_NEGY);
            oMatrix.RotateX2(DegToRad(-90.0f));
            m_pUnk4C->SetMatrix(oMatrix);
        }
        if (m_pUnk54)
            m_pUnk54->SetPosition(m_vUnk10);

        TFLOAT fDistance = TVector4::Distance(vStart, m_vUnk10) + 0.1f;
        TINT iMask = static_cast<ANTCharEntity *>(m_pUnk7C)->m_iPossessed ? 0xC1 : -0x93;

        ACollisionHitList oHits;

        TVector4 vNormal;
        TVector4 vBox(0.2f, 0.2f, 0.2f, 1.0f);
        TINT iOut;
        ACollisionObject *pHit = (ACollisionObject *)ACollisionManager2::ms_pSingleton->CollideSweptAABB(
            vStart, vBox, vDirection, &fDistance, &vNormal, 0.0f, &iOut,
            m_pUnk7C->m_pCollision, TNULL, 0, iMask, 0x27);
        if (pHit) {
            TFLOAT fHeight = m_vUnk20.y + 0.25f;
            if (pHit->m_pOwner->IsA(&AShield::ms_oClass) &&
                !pHit->m_pOwner->IsA(&AShieldPopper::ms_oClass)) {
                HitCharactersNearby();
            } else {
                TVector4 vHit;
                TVector4 vHitNormal;
                if (ACollisionManager2::ms_pSingleton->CollideRayUp(fHeight, m_pUnk7C->m_pCollision, &vStart, &vHit,
                                                             &vHitNormal)) {
                    TMatrix44 oMatrix = TMatrix44::IDENTITY;
                    if (TMath::Abs(TVector4::DotProduct3(vHitNormal, TVector4::VEC_POSZ)) < 0.9f) {
                        oMatrix.LookAtDirection(vHitNormal, TVector4::VEC_POSZ);
                        TVector4 vForward = oMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
                        oMatrix.AsBasisVector4(BASISVECTOR_FORWARD) = oMatrix.AsBasisVector4(BASISVECTOR_UP);
                        vForward.Negate3(vForward);
                        oMatrix.SetBasisVector4(BASISVECTOR_UP, vForward);
                    }
                    m_vUnk10 = vHit;
                    vHit.y += -0.09f;
                    oMatrix.SetTranslation(vHit);
                    if (m_pUnk4C)
                        m_pUnk4C->SetMatrix(oMatrix);
                    if (m_pUnk54)
                        m_pUnk54->SetPosition(vHit);
                    if (m_pUnk50)
                        m_pUnk50->SetMatrix(oMatrix);
                    m_vUnk20.Set(0.0f, 0.0f, 0.0f, 1.0f);
                    ResetLifeTime();
                    m_fUnk60 = 0.0f;
                    m_iUnk5C = 2;
                } else {
                    TFLOAT fDot = 2.0f * TVector4::DotProduct3(m_vUnk20, vNormal);
                    TVector4 vReflect(vNormal);
                    vReflect *= fDot;
                    m_vUnk20 -= vReflect;
                    m_vUnk20 *= 0.5f;
                    m_vUnk20.y = 3.0f;
                    m_vUnk10 += m_vUnk20 * a_fDeltaTime * 3.0f;
                }
            }
        }
        break;
    }
    case 2: {
        ResetLifeTime();
        m_fUnk60 += a_fDeltaTime;
        TFLOAT fScale = 1.0f;
        if (m_fUnk60 <= 0.1f) {
            TFLOAT fT = m_fUnk60 / 0.1f;
            fScale = fT * 0.75f + 0.5f;
        } else if (m_fUnk60 <= 0.2f) {
            TFLOAT fT = (m_fUnk60 - 0.1f) / 0.1f;
            fScale = fT * -0.25f + 1.25f;
            SetModelUnk20(m_pUnk4C, fScale);
        } else {
            if (m_pUnk54) {
                m_pUnk54->SetOpacity(0.0f);
                m_pUnk54->SetVisible(1);
            }
            if (m_pUnk50) {
                SetModelUnk20(m_pUnk50, 0.01f);
                m_pUnk50->SetOpacity(1.0f);
                m_pUnk50->SetVisible(1);
            }
            m_iUnk5C = 3;
            m_fUnk60 = 0.0f;
            m_fUnk64 = 0.0f;
        }
        if (m_pUnk4C)
            SetModelUnk20(m_pUnk4C, fScale);
        break;
    }
    case 3: {
        ResetLifeTime();
        m_fUnk60 += a_fDeltaTime;
        m_fUnk64 += a_fDeltaTime;
        if (m_pUnk50) {
            if (m_fUnk64 > 1.0f) {
                m_fUnk64 = 0.0f;
                SetModelUnk20(m_pUnk50, 0.01f);
                m_pUnk50->SetOpacity(1.0f);
                m_pUnk50->SetVisible(1);
            } else {
                TFLOAT fSize = m_fUnk64 * 3.0f;
                SetModelUnk20(m_pUnk50, fSize);
                TFLOAT fAlpha = 1.0f - m_fUnk64;
                if (fAlpha <= 0.0f)
                    m_pUnk50->SetVisible(0);
                else
                    m_pUnk50->SetOpacity(fAlpha);
            }
        }
        TFLOAT fLimit = TUnk80195B70::ms_pSingleton->m_pUnk0->m_fUnk4;
        if (m_fUnk60 >= fLimit) {
            StartFalling();
        } else {
            TFLOAT fLeft = fLimit - m_fUnk60;
            if (fLeft <= 3.0f) {
                TFLOAT fElapsed = 3.0f - fLeft;
                TFLOAT fRatio = fElapsed * 0.33333334f;
                TFLOAT fSin, fCos;
                TMath::SinCos(lbl_801984D0 * (fRatio * 3.0f + 3.0f) * fElapsed, fSin, fCos);
                fSin = (fSin + 1.0f) * 0.5f;
                TFLOAT fMin = fRatio * 0.3f + 0.2f;
                TFLOAT fMax = fRatio * 0.39999998f + 0.6f;
                if (m_pUnk54) {
                    m_pUnk54->SetOpacity(fSin * (fMax - fMin) + fMin);
                    TFLOAT fGlow = fSin * 0.5f + 1.0f;
                    SetModelUnk20(m_pUnk54, fGlow);
                }
                m_fUnk68 = fSin * 0.5f + 1.0f;
            }
        }
        break;
    }
    case 4:
        m_fUnk60 += a_fDeltaTime;
        if (m_fUnk60 >= 0.3f) {
            HitCharactersNearby();
        } else {
            AProjectile::Update(a_fDeltaTime);
            m_vUnk20.y -= a_fDeltaTime * -30.0f;
            if (m_pUnk54)
                m_pUnk54->SetPosition(m_vUnk10);
            if (m_pUnk4C)
                m_pUnk4C->SetPosition(m_vUnk10);
        }
        break;
    }
    m_oUnk6C.UpdateAt(TVector4::VEC_NEGY, 3.0f);
}

void AProjectilePopperMine::UpdateBillboards()
{
    if (m_iUnk5C == 3 && m_pUnk54)
        m_pUnk54->UpdateBillboard();
}

void AProjectilePopperMine::Finish()
{
    AProjectileShadow *pEmitter = &m_oUnk6C;
    TBOOL bUnk = TTRUE;
    if (pEmitter->m_pUnk8 == 0)
        bUnk = TFALSE;
    if (bUnk)
        pEmitter->Stop();

    AParticleManager::ms_pSingleton->StartEffect(lbl_801971C4, m_vUnk10, TVector4::VEC_NEGY, TTRUE);

    AExplosionManager *pExplosions = AExplosionManager::ms_pSingleton;
    pExplosions->StartExplosion(
        m_vUnk10, lbl_801971C0, lbl_801971BC, TString8("fx_ddaytrooperexplosion"),
        TString8("fx_ddaytrooperexplosionadd"), -1,
        TVector4(0.992156982421875f, 0.5568600296974182f, 0.2980389893054962f, 1.0f), 1, 0.35f);

    if (m_pUnk4C) {
        AModelInstance *pModel = m_pUnk4C.Get();
        m_pUnk4C = TNULL;
        lbl_801958A0->DestroyInstance(pModel);
    }
    if (m_pUnk50) {
        AModelInstance *pModel = m_pUnk50.Get();
        m_pUnk50 = TNULL;
        lbl_801958A0->DestroyInstance(pModel);
    }
    if (m_pUnk54) {
        AModelInstance *pModel = m_pUnk54.Get();
        m_pUnk54 = TNULL;
        lbl_801958A0->DestroyInstance(pModel);
    }

    m_iUnk5C = 0;
    AProjectile::Finish();
}

void AProjectilePopperMine::CheckTargetsNear()
{
    TFLOAT fRange = m_iUnk58 == 0 ? TUnk80195B70::ms_pSingleton->m_pUnk0->m_fUnk8
                                  : TUnk80195B70::ms_pSingleton->m_pUnk0->m_fUnkC;
    TUINT32 uiCount;
    AEntityHashResult *apFound = AEntityHash::ms_pSingleton->FindInRadius(&m_vUnk10, fRange, &uiCount, TNULL, 0, 500, 0);
    for (TUINT32 i = 0; i < uiCount; i++) {
        if (apFound[i].m_pEntity != m_pUnk7C &&
            apFound[i].m_pEntity->IsA(&ANTCharEntity::ms_oClass)) {
            ANTCharEntity *pChar = static_cast<ANTCharEntity *>(apFound[i].m_pEntity);
            TObject &rObject = *pChar;
            // The two cases have their own copies of the same body (jump2
            // merges them); the extra uses decide the register order of
            // this, rObject, apFound and the loop's offset.
            if (static_cast<ANTCharEntity *>(m_pUnk7C)->m_iPossessed == 0 &&
                ((pChar->IsHostile() && pChar->m_iPossessed != 0) ||
                 rObject.IsA(&APlayerEntity::ms_oClass))) {
                if (!apFound[i].m_pEntity->IsDead()) {
                    if ((TUINT32)(m_iUnk5C - 2) <= 1U) {
                        StartFalling();
                        return;
                    }
                    HitCharactersNearby();
                    return;
                }
            } else if (static_cast<ANTCharEntity *>(m_pUnk7C)->m_iPossessed != 0 && pChar->IsHostile() &&
                       pChar->m_iPossessed == 0) {
                if (!apFound[i].m_pEntity->IsDead()) {
                    if ((TUINT32)(m_iUnk5C - 2) <= 1U) {
                        StartFalling();
                        return;
                    }
                    HitCharactersNearby();
                    return;
                }
            }
        }
    }
}

void AProjectilePopperMine::HitCharactersNearby()
{
    TINT iType = static_cast<ANTCharEntity *>(m_pUnk7C)->m_iPossessed ? 0x33 : 0x4F;
    TVector4 v(m_vUnk10);
    TUINT32 uiCount;
    AEntityHashResult *apFound = AEntityHash::ms_pSingleton->FindInRadius(&m_vUnk10, TUnk80195B70::ms_pSingleton->m_pUnk0->m_fUnk10,
            &uiCount, 0, 0, 500, 0);

    for (TUINT32 i = 0; i < uiCount; i++) {
        if (apFound[i].m_pEntity->IsA(&ANTCharEntity::ms_oClass)) {
            ANTCharEntity *p = static_cast<ANTCharEntity *>(apFound[i].m_pEntity);
            if (!p->IsDead() && !p->GetPhasedOut())
                p->HandleMessage(m_pUnk7C ? static_cast<TObject *>(m_pUnk7C) : TNULL, iType, &v);
        } else if (apFound[i].m_pEntity->IsA(&AShield::ms_oClass)) {
            const TVector4 &rPosition = m_vUnk10;
            TVector4 vPosition(rPosition);
            apFound[i].m_pEntity->HandleMessage(
                m_pUnk7C ? static_cast<TObject *>(m_pUnk7C) : TNULL, iType, &vPosition);
        }
    }
    Finish();
}

void AProjectilePopperMine::StartFalling()
{
    if (m_pUnk50)
        m_pUnk50->SetVisible(0);
    m_fUnk60 = 0.0f;
    m_oUnk6C.Stop();
    m_iUnk5C = 4;

    TVector4 vVelocity = TVector4::VEC_NEGY * 8.0f;
    m_vUnk20 = vVelocity;
    AParticleManager::ms_pSingleton->StartEffect(
        lbl_80196F44, m_vUnk10, TVector4::VEC_NEGY, TTRUE);
}

void AProjectilePopperMine::FireFrom(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    if (!m_pUnk4C) {
        m_pUnk4C = lbl_801958A0->CreateInstance(TString8("planktonpoppermine"));
        SetModelUnk20(m_pUnk4C, 0.5f);
        m_pUnk4C->SetVisible(1);
    }
    if (!m_pUnk50) {
        m_pUnk50 = lbl_801958A0->CreateInstance(TString8("planktonpopperminepulse"));
        m_pUnk50->SetBlendModeAlpha();
        m_pUnk50->SetVisible(0);
    }
    if (!m_pUnk54) {
        m_pUnk54 = lbl_801958A0->CreateInstance(TString8("planktonpoppermineglow"));
        m_pUnk54->SetBlendModeAlpha();
        m_pUnk54->m_iFlags |= 0x10;
        m_pUnk54->SetVisible(0);
    }

    m_fUnk40 = ARandom::ms_pSingleton->m_oRandom.GetFloatMinMax(DegToRad(5.0f), DegToRad(30.0f));
    m_fUnk44 = ARandom::ms_pSingleton->m_oRandom.GetFloatMinMax(DegToRad(5.0f), DegToRad(30.0f));
    m_fUnk48 = ARandom::ms_pSingleton->m_oRandom.GetFloatMinMax(DegToRad(5.0f), DegToRad(30.0f));

    m_vUnk10 = a_rUnk10;
    m_vUnk20 = a_rUnk20;
    m_iUnk30 = 1;
    ResetLifeTime();
    m_iUnk5C = 1;
    m_fUnk68 = 1.0f;
    m_oUnk6C.Start();
}

// A -1.0f follows Unk05's constants in the original .rodata but no code
// reads it: a constant of a function the original linker removed. This
// stand-in gives it; the function itself is unknown.
TFLOAT AProjectilePopperMine::UnkStripped1() { return -1.0f; }

// Inline: written out after the static initialisation, as in the original.
inline void AProjectilePopperMine::SetMineOwner(ANTWorldEntity *a_pOwner)
{
    m_pUnk7C = a_pOwner;
}
