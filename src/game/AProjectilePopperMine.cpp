// Unit 0x7F1875A8-0x7F1891C8 (was game/AProjectilePopperMine.cpp):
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
#include "game/AParticleManager.h"
#include "game/AShield.h"
#include "game/AShieldPopper.h"
#include "game/AModelManager.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionObject.h"
#include "game/AEntityHash.h"
#include "game/APopperData.h"
#include "game/AExplosionManager.h"

// Pooled names (a TPString8Initialiser table fills them in).
extern TPString8 g_strDustPuff;
extern TPString8 g_strPopperMineExplodeDark;
extern TPString8 g_strPopperMineExplodeLight;
extern TPString8 g_strPopperMineShockwave;

extern const TFLOAT g_fTwoPi;

// Degrees to radians. An inline, because the original multiplies the two
// constants at run time (each function has its own copy of pi / 180 in its
// .rodata: lbl_8008C324, lbl_8008C418).
static inline TFLOAT DegToRad(TFLOAT a_fDegrees)
{
    return a_fDegrees * 0.01745329424738884f;
}

TDEFINE_CLASS(AProjectilePopperMine, AProjectile, 0x10000, 16);

AProjectilePopperMine::AProjectilePopperMine()
    : AProjectile(0xF), m_fMineTime(0.0f), m_iMineState(0),
      m_oShadow(this, 0xFD8D4BFF, 3.0f)
{
    m_pMineOwner = 0;
}

AProjectilePopperMine::~AProjectilePopperMine()
{
    if (m_pBody) {
        AModelInstance *pModel = m_pBody.Get();
        m_pBody = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
    if (m_pPulse) {
        AModelInstance *pModel = m_pPulse.Get();
        m_pPulse = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
    if (m_pGlow) {
        AModelInstance *pModel = m_pGlow.Get();
        m_pGlow = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
}

void AProjectilePopperMine::OnLifeTimeEnd()
{
    if (m_iMineState == 3) {
        HitCharactersNearby();
        return;
    }
    Finish();
}

TFLOAT AProjectilePopperMine::GetShadowHeight()
{
    return m_fGlowSize;
}

void AProjectilePopperMine::Update(TFLOAT a_fDeltaTime)
{
    if (m_iActive == 0)
        return;

    if (m_iMineState != 4)
        CheckTargetsNear();
    if (m_iActive == 0)
        return;

    switch (m_iMineState) {
    case 0:
        break;
    case 1: {
        if (m_iDropped == 1)
            m_vVelocity.y += a_fDeltaTime * APopperData::ms_pSingleton->m_pTuning->m_fMineGravity;
        else
            m_vVelocity.y += a_fDeltaTime * 17.0f;

        TVector4 vStart(m_vPosition);
        TVector4 vDirection(m_vVelocity);
        vDirection.Normalise();
        AProjectile::Update(a_fDeltaTime);

        if (m_pBody) {
            TMatrix44 oMatrix;
            m_pBody->GetMatrix(oMatrix);
            oMatrix.SetTranslation(m_vPosition);
            oMatrix.LookAtDirection(vDirection, TVector4::VEC_NEGY);
            oMatrix.RotateX2(DegToRad(-90.0f));
            m_pBody->SetMatrix(oMatrix);
        }
        if (m_pGlow)
            m_pGlow->SetPosition(m_vPosition);

        TFLOAT fDistance = TVector4::Distance(vStart, m_vPosition) + 0.1f;
        TINT iMask = static_cast<ANTCharEntity *>(m_pMineOwner)->m_iPossessed ? 0xC1 : -0x93;

        ACollisionHitList oHits;

        TVector4 vNormal;
        TVector4 vBox(0.2f, 0.2f, 0.2f, 1.0f);
        TINT iOut;
        ACollisionObject *pHit = ACollisionManager2::ms_pSingleton->CollideSweptAABB(
            vStart, vBox, vDirection, &fDistance, &vNormal, 0.0f, &iOut,
            m_pMineOwner->m_pCollision, TNULL, 0, iMask, 0x27);
        if (pHit) {
            TFLOAT fHeight = m_vVelocity.y + 0.25f;
            if (pHit->m_pOwner->IsA(&AShield::ms_oClass) &&
                !pHit->m_pOwner->IsA(&AShieldPopper::ms_oClass)) {
                HitCharactersNearby();
            } else {
                TVector4 vHit;
                TVector4 vHitNormal;
                if (ACollisionManager2::ms_pSingleton->CollideRayUp(fHeight, m_pMineOwner->m_pCollision, &vStart, &vHit,
                                                             &vHitNormal)) {
                    TMatrix44 oMatrix = TMatrix44::IDENTITY;
                    if (TMath::Abs(TVector4::DotProduct3(vHitNormal, TVector4::VEC_POSZ)) < 0.9f) {
                        oMatrix.LookAtDirection(vHitNormal, TVector4::VEC_POSZ);
                        TVector4 vForward = oMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
                        oMatrix.AsBasisVector4(BASISVECTOR_FORWARD) = oMatrix.AsBasisVector4(BASISVECTOR_UP);
                        vForward.Negate3(vForward);
                        oMatrix.SetBasisVector4(BASISVECTOR_UP, vForward);
                    }
                    m_vPosition = vHit;
                    vHit.y += -0.09f;
                    oMatrix.SetTranslation(vHit);
                    if (m_pBody)
                        m_pBody->SetMatrix(oMatrix);
                    if (m_pGlow)
                        m_pGlow->SetPosition(vHit);
                    if (m_pPulse)
                        m_pPulse->SetMatrix(oMatrix);
                    m_vVelocity.Set(0.0f, 0.0f, 0.0f, 1.0f);
                    ResetLifeTime();
                    m_fMineTime = 0.0f;
                    m_iMineState = 2;
                } else {
                    TFLOAT fDot = 2.0f * TVector4::DotProduct3(m_vVelocity, vNormal);
                    TVector4 vReflect(vNormal);
                    vReflect *= fDot;
                    m_vVelocity -= vReflect;
                    m_vVelocity *= 0.5f;
                    m_vVelocity.y = 3.0f;
                    m_vPosition += m_vVelocity * a_fDeltaTime * 3.0f;
                }
            }
        }
        break;
    }
    case 2: {
        ResetLifeTime();
        m_fMineTime += a_fDeltaTime;
        TFLOAT fScale = 1.0f;
        if (m_fMineTime <= 0.1f) {
            TFLOAT fT = m_fMineTime / 0.1f;
            fScale = fT * 0.75f + 0.5f;
        } else if (m_fMineTime <= 0.2f) {
            TFLOAT fT = (m_fMineTime - 0.1f) / 0.1f;
            fScale = fT * -0.25f + 1.25f;
            SetModelUnk20(m_pBody, fScale);
        } else {
            if (m_pGlow) {
                m_pGlow->SetOpacity(0.0f);
                m_pGlow->SetVisible(1);
            }
            if (m_pPulse) {
                SetModelUnk20(m_pPulse, 0.01f);
                m_pPulse->SetOpacity(1.0f);
                m_pPulse->SetVisible(1);
            }
            m_iMineState = 3;
            m_fMineTime = 0.0f;
            m_fPulseTime = 0.0f;
        }
        if (m_pBody)
            SetModelUnk20(m_pBody, fScale);
        break;
    }
    case 3: {
        ResetLifeTime();
        m_fMineTime += a_fDeltaTime;
        m_fPulseTime += a_fDeltaTime;
        if (m_pPulse) {
            if (m_fPulseTime > 1.0f) {
                m_fPulseTime = 0.0f;
                SetModelUnk20(m_pPulse, 0.01f);
                m_pPulse->SetOpacity(1.0f);
                m_pPulse->SetVisible(1);
            } else {
                TFLOAT fSize = m_fPulseTime * 3.0f;
                SetModelUnk20(m_pPulse, fSize);
                TFLOAT fAlpha = 1.0f - m_fPulseTime;
                if (fAlpha <= 0.0f)
                    m_pPulse->SetVisible(0);
                else
                    m_pPulse->SetOpacity(fAlpha);
            }
        }
        TFLOAT fLimit = APopperData::ms_pSingleton->m_pTuning->m_fUnk4;
        if (m_fMineTime >= fLimit) {
            StartFalling();
        } else {
            TFLOAT fLeft = fLimit - m_fMineTime;
            if (fLeft <= 3.0f) {
                TFLOAT fElapsed = 3.0f - fLeft;
                TFLOAT fRatio = fElapsed * 0.33333334f;
                TFLOAT fSin, fCos;
                TMath::SinCos(g_fTwoPi * (fRatio * 3.0f + 3.0f) * fElapsed, fSin, fCos);
                fSin = (fSin + 1.0f) * 0.5f;
                TFLOAT fMin = fRatio * 0.3f + 0.2f;
                TFLOAT fMax = fRatio * 0.39999998f + 0.6f;
                if (m_pGlow) {
                    m_pGlow->SetOpacity(fSin * (fMax - fMin) + fMin);
                    TFLOAT fGlow = fSin * 0.5f + 1.0f;
                    SetModelUnk20(m_pGlow, fGlow);
                }
                m_fGlowSize = fSin * 0.5f + 1.0f;
            }
        }
        break;
    }
    case 4:
        m_fMineTime += a_fDeltaTime;
        if (m_fMineTime >= 0.3f) {
            HitCharactersNearby();
        } else {
            AProjectile::Update(a_fDeltaTime);
            m_vVelocity.y -= a_fDeltaTime * -30.0f;
            if (m_pGlow)
                m_pGlow->SetPosition(m_vPosition);
            if (m_pBody)
                m_pBody->SetPosition(m_vPosition);
        }
        break;
    }
    m_oShadow.UpdateAt(TVector4::VEC_NEGY, 3.0f);
}

void AProjectilePopperMine::UpdateBillboards()
{
    if (m_iMineState == 3 && m_pGlow)
        m_pGlow->UpdateBillboard();
}

void AProjectilePopperMine::Finish()
{
    AProjectileShadow *pEmitter = &m_oShadow;
    TBOOL bUnk = TTRUE;
    if (pEmitter->m_pParticle == 0)
        bUnk = TFALSE;
    if (bUnk)
        pEmitter->Stop();

    AParticleManager::ms_pSingleton->StartEffect(g_strPopperMineShockwave, m_vPosition, TVector4::VEC_NEGY, TTRUE);

    AExplosionManager *pExplosions = AExplosionManager::ms_pSingleton;
    pExplosions->StartExplosion(
        m_vPosition, g_strPopperMineExplodeLight, g_strPopperMineExplodeDark, TString8("fx_ddaytrooperexplosion"),
        TString8("fx_ddaytrooperexplosionadd"), -1,
        TVector4(0.992156982421875f, 0.5568600296974182f, 0.2980389893054962f, 1.0f), 1, 0.35f);

    if (m_pBody) {
        AModelInstance *pModel = m_pBody.Get();
        m_pBody = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
    if (m_pPulse) {
        AModelInstance *pModel = m_pPulse.Get();
        m_pPulse = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
    if (m_pGlow) {
        AModelInstance *pModel = m_pGlow.Get();
        m_pGlow = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }

    m_iMineState = 0;
    AProjectile::Finish();
}

void AProjectilePopperMine::CheckTargetsNear()
{
    TFLOAT fRange = m_iDropped == 0 ? APopperData::ms_pSingleton->m_pTuning->m_fUnk8
                                  : APopperData::ms_pSingleton->m_pTuning->m_fDroppedMineRange;
    TUINT32 uiCount;
    AEntityHashResult *apFound = AEntityHash::ms_pSingleton->FindInRadius(&m_vPosition, fRange, &uiCount, TNULL, 0, 500, 0);
    for (TUINT32 i = 0; i < uiCount; i++) {
        if (apFound[i].m_pEntity != m_pMineOwner &&
            apFound[i].m_pEntity->IsA(&ANTCharEntity::ms_oClass)) {
            ANTCharEntity *pChar = static_cast<ANTCharEntity *>(apFound[i].m_pEntity);
            TObject &rObject = *pChar;
            // The two cases have their own copies of the same body (jump2
            // merges them); the extra uses decide the register order of
            // this, rObject, apFound and the loop's offset.
            if (static_cast<ANTCharEntity *>(m_pMineOwner)->m_iPossessed == 0 &&
                ((pChar->IsHostile() && pChar->m_iPossessed != 0) ||
                 rObject.IsA(&APlayerEntity::ms_oClass))) {
                if (!apFound[i].m_pEntity->IsDead()) {
                    if ((TUINT32)(m_iMineState - 2) <= 1U) {
                        StartFalling();
                        return;
                    }
                    HitCharactersNearby();
                    return;
                }
            } else if (static_cast<ANTCharEntity *>(m_pMineOwner)->m_iPossessed != 0 && pChar->IsHostile() &&
                       pChar->m_iPossessed == 0) {
                if (!apFound[i].m_pEntity->IsDead()) {
                    if ((TUINT32)(m_iMineState - 2) <= 1U) {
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
    TINT iType = static_cast<ANTCharEntity *>(m_pMineOwner)->m_iPossessed ? 0x33 : 0x4F;
    TVector4 v(m_vPosition);
    TUINT32 uiCount;
    AEntityHashResult *apFound = AEntityHash::ms_pSingleton->FindInRadius(&m_vPosition, APopperData::ms_pSingleton->m_pTuning->m_fMineRadius,
            &uiCount, 0, 0, 500, 0);

    for (TUINT32 i = 0; i < uiCount; i++) {
        if (apFound[i].m_pEntity->IsA(&ANTCharEntity::ms_oClass)) {
            ANTCharEntity *p = static_cast<ANTCharEntity *>(apFound[i].m_pEntity);
            if (!p->IsDead() && !p->GetPhasedOut())
                p->HandleMessage(m_pMineOwner ? static_cast<TObject *>(m_pMineOwner) : TNULL, iType, &v);
        } else if (apFound[i].m_pEntity->IsA(&AShield::ms_oClass)) {
            const TVector4 &rPosition = m_vPosition;
            TVector4 vPosition(rPosition);
            apFound[i].m_pEntity->HandleMessage(
                m_pMineOwner ? static_cast<TObject *>(m_pMineOwner) : TNULL, iType, &vPosition);
        }
    }
    Finish();
}

void AProjectilePopperMine::StartFalling()
{
    if (m_pPulse)
        m_pPulse->SetVisible(0);
    m_fMineTime = 0.0f;
    m_oShadow.Stop();
    m_iMineState = 4;

    TVector4 vVelocity = TVector4::VEC_NEGY * 8.0f;
    m_vVelocity = vVelocity;
    AParticleManager::ms_pSingleton->StartEffect(
        g_strDustPuff, m_vPosition, TVector4::VEC_NEGY, TTRUE);
}

void AProjectilePopperMine::FireFrom(const TVector4 &a_rcPosition, const TVector4 &a_rcVelocity)
{
    if (!m_pBody) {
        m_pBody = AModelManager::ms_pSingleton->CreateInstance(TString8("planktonpoppermine"));
        SetModelUnk20(m_pBody, 0.5f);
        m_pBody->SetVisible(1);
    }
    if (!m_pPulse) {
        m_pPulse = AModelManager::ms_pSingleton->CreateInstance(TString8("planktonpopperminepulse"));
        m_pPulse->SetBlendModeAlpha();
        m_pPulse->SetVisible(0);
    }
    if (!m_pGlow) {
        m_pGlow = AModelManager::ms_pSingleton->CreateInstance(TString8("planktonpoppermineglow"));
        m_pGlow->SetBlendModeAlpha();
        m_pGlow->m_iFlags |= 0x10;
        m_pGlow->SetVisible(0);
    }

    m_fSpread = ARandom::ms_pSingleton->m_oRandom.GetFloatMinMax(DegToRad(5.0f), DegToRad(30.0f));
    m_fSpinSpeedX = ARandom::ms_pSingleton->m_oRandom.GetFloatMinMax(DegToRad(5.0f), DegToRad(30.0f));
    m_fSpinSpeedY = ARandom::ms_pSingleton->m_oRandom.GetFloatMinMax(DegToRad(5.0f), DegToRad(30.0f));

    m_vPosition = a_rcPosition;
    m_vVelocity = a_rcVelocity;
    m_iActive = 1;
    ResetLifeTime();
    m_iMineState = 1;
    m_fGlowSize = 1.0f;
    m_oShadow.Start();
}

// A -1.0f follows Unk05's constants in the original .rodata but no code
// reads it: a constant of a function the original linker removed. This
// stand-in gives it; the function itself is unknown.
TFLOAT AProjectilePopperMine::UnkStripped1() { return -1.0f; }

// Inline: written out after the static initialisation, as in the original.
inline void AProjectilePopperMine::SetMineOwner(ANTWorldEntity *a_pOwner)
{
    m_pMineOwner = a_pOwner;
}
