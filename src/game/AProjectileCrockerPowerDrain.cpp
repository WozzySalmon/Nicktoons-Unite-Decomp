// Unit 0x7F16E12C-0x7F16F954 (was game/Unk7F16E12C.cpp):
// AProjectileCrockerPowerDrain (include/game/AProjectileCrockerPowerDrain.h).

#include <new>
// The original's .rodata has TRenderName.h's message and TTextureFactory's
// names after "bad_alloc", before this unit's floats and strings.
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TMath.h"
#include "game/AProjectileCrockerPowerDrain.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/ACalamitous.h"
#include "game/AEntityHash.h"
#include "game/AGndMotorComponent.h"
#include "game/AMotorComponent.h"
#include "game/ANTWorldEntity.h"
#include "game/AParticle.h"
#include "game/AParticleEmitter.h"
#include "game/AParticleSystemGeneric.h"
#include "game/APlayerEntity.h"
#include "game/AModelManager.h"
#include "game/ACollisionManager2.h"
#include "game/AGameplayData.h"
#include "toshi/TString8.h"

// Pooled effect names (a TPString8Initialiser table fills them in).
extern TPString8 g_strCrockerbazookatrail;
extern TPString8 g_strCrockerexplodeDustring;
extern TPString8 g_strCrockerexplodeGround;
extern TPString8 g_strCrockerimplodeRing;
extern TPString8 g_strCrockerimplodeSphere;
extern TPString8 g_strFlare;

extern TINT lbl_80198068 __asm__("lbl_80198068");
extern const TFLOAT lbl_801984C8;
extern const TFLOAT lbl_801984D0;
TFLOAT Unk7F312390(TFLOAT a_fValue) __asm__("fn_7F312390");
// AModelInstance's GetModelPosition with its output: the translation of the
// model's world transform (AModelInstance.h declares it with no argument for
// AProjectileAirBlastVortex, and both can't share the label in the class).
void GetModelPosition(AModelInstance *a_pModel, TVector4 &a_rOut) __asm__("GetModelPosition__FP14AModelInstanceR8TVector4");

TDEFINE_CLASS(AProjectileCrockerPowerDrain, AProjectile, 0x10000, 16);

AProjectileCrockerPowerDrain::AProjectileCrockerPowerDrain()
    : AProjectile(0x1D), m_iState(0), m_pOwner(TNULL), m_pHitPlayer(TNULL), m_pHitEffect(TNULL), m_pTrail(TNULL),
      m_pGlow(TNULL), m_iStarBone(-1), m_fTime(0.0f),
      m_oBurst(g_strCrockerexplodeDustring, AGameplayData::ms_pSingleton->m_pEffects->m_iDustRingCount,
               AGameplayData::ms_pSingleton->m_pEffects->m_fDustRingDelay)
{
    for (TINT i = 0; i < 2; i++) {
        m_aRings[i] = TNULL;
        m_afRingTimes[i] = 1.5f;
        m_afRingScales[i] = 0.01f;
    }
}

AProjectileCrockerPowerDrain::~AProjectileCrockerPowerDrain() {}

void AProjectileCrockerPowerDrain::FireFrom(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    m_vPosition = a_rUnk10;
    m_vVelocity = a_rUnk20;
    m_iActive = 1;
    ResetLifeTime();
    m_vSteerDirection = m_vVelocity;

    TVector4 oDirection(a_rUnk20);
    oDirection.Normalise();
    m_pTrail = AParticleManager::ms_pSingleton->StartEffect(g_strCrockerbazookatrail, m_vPosition, oDirection, TFALSE);
    m_pHitEffect = AParticleManager::ms_pSingleton->StartEffect(g_strFlare, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
    if (m_pHitEffect) {
        m_pGlow = m_pHitEffect->GetEmitter(g_strFlare)->EmitOne();
        if (m_pGlow) {
            m_pGlow->m_fSize = 0.0f;
            m_pGlow->m_vPosition = m_vPosition;
        }
    } else {
        m_pGlow = TNULL;
    }

    TMatrix44 oMatrix = TMatrix44::IDENTITY;
    const TVector4 &rDirection = oDirection;
    const TVector4 &rDown = TVector4::VEC_NEGY;
    if (TMath::Abs(rDirection.DotProduct3(rDown)) > 0.9f)
        oMatrix.LookAtDirection(rDirection, TVector4::VEC_POSX);
    else
        oMatrix.LookAtDirection(rDirection, rDown);

    m_oModel = AModelManager::ms_pSingleton->CreateInstance(TString8("crocker_missile", 0));
    m_oModel->SetVisible(0);
    m_oModel->SetPosition(a_rUnk10);
    m_oModel->SetMatrix(oMatrix);
    m_iStarBone = m_oModel->GetBone(TString8("ch_locator_star", 0));
    m_fTime = 0.0f;
    m_iState = 1;
    for (TINT i = 0; i < 2; i++) {
        m_aRings[i] = AModelManager::ms_pSingleton->CreateInstance(TString8("fx_spawnring", 0));
        m_aRings[i]->SetVisible(0);
        m_aRings[i]->SetBlendModeByClass();
        m_aRings[i]->SetMatrix(TMatrix44::IDENTITY);
        m_afRingScales[i] = 2.0f;
        m_afRingTimes[i] = 1.5f;
        // (The original reads the first ring's scale for both.)
        m_aRings[i]->m_vScale.Set(m_afRingScales[0], m_afRingScales[0], m_afRingScales[0], 1.0f);
    }
}

void AProjectileCrockerPowerDrain::Update(TFLOAT a_fDeltaTime)
{
    m_fTime += a_fDeltaTime;
    switch (m_iState) {
    case 0:
        break;
    case 1: {
        m_oModel->SetVisible(1);
        TMatrix44 oStar = TMatrix44::IDENTITY;
        m_oModel->GetBoneMatrix(m_iStarBone, oStar);
        if (m_pTrail)
            m_pTrail->m_vPosition = oStar.GetTranslation();
        if (m_pGlow) {
            m_pGlow->m_vPosition = oStar.GetTranslation();
            m_pGlow->m_fSize = Unk7F312390(m_fTime * lbl_801984D0 * 5.0f) * 0.15f + 0.85f;
        }

        TVector4 oPrevious(m_vPosition);
        TVector4 oDirection(m_vVelocity);
        oDirection.Normalise();
        SteerVelocity(a_fDeltaTime);
        AProjectile::Update(a_fDeltaTime);

        TFLOAT fDistance = TVector4::Distance(oPrevious, m_vPosition);
        ACollisionHitList oHits;

        ACollisionObject *pHit = ACollisionManager2::ms_pSingleton->CollideRay(
            oPrevious, oDirection, fDistance, &oHits, m_pOwner->m_pCollision, TNULL, 0, -0x294, lbl_80198068);
        if (m_fTime > 3.0f || (pHit && !pHit->m_pOwner->IsA(&ACalamitous::ms_oClass))) {
            if (pHit && pHit->m_pOwner->IsA(&APlayerEntity::ms_oClass)) {
                TObject &rObject = *pHit->m_pOwner;
                m_pHitPlayer = &static_cast<APlayerEntity &>(rObject);
            }
            m_fTime = 0.0f;
            StopEffects();
            m_oModel->SetVisible(0);

            TVector4 oPosition = TVector4::VEC_ZERO;
            if (m_pHitPlayer) {
                TFLOAT fHeight = 3.0f;
                if (ACollisionManager2::ms_pSingleton->CollideRay(m_vPosition, TVector4::VEC_POSY, fHeight, &oHits,
                                                             m_pOwner->m_pCollision, TNULL, 1, -0xB1, 0x27))
                    oPosition = m_vPosition + TVector4::VEC_POSY * fHeight;
                else
                    oPosition = m_vPosition + oDirection * fDistance;
            } else {
                oPosition = m_vPosition + oDirection * fDistance;
            }
            oPosition.y += -0.02f;

            for (TINT i = 0; i < 2; i++) {
                m_aRings[i]->SetPosition(oPosition);
                m_aRings[i]->SetVisible(1);
            }

            m_pHitEffect = AParticleManager::ms_pSingleton->StartEffect(g_strCrockerexplodeGround, oPosition, TVector4::VEC_NEGY, TTRUE);
            if (m_pHitEffect) {
                AParticleEmitter *pEmitter = m_pHitEffect->GetEmitter(g_strCrockerexplodeGround);
                m_oHitMatrix = TMatrix44::IDENTITY;
                m_oHitMatrix.RotateX(lbl_801984C8 * 0.5f);
                m_oHitMatrix.SetTranslation(oPosition);
                AParticle *pParticle = pEmitter->EmitOne();
                if (pParticle) {
                    pParticle->m_vPosition = m_vPosition;
                    pParticle->m_pMatrix = &m_oHitMatrix;
                }
            }

            oPosition.y += -0.25f;
            AParticleManager::ms_pSingleton->StartEffect(g_strCrockerimplodeSphere, oPosition, TVector4::VEC_NEGY, TTRUE);
            AParticleManager::ms_pSingleton->StartEffect(g_strCrockerimplodeRing, oPosition, TVector4::VEC_NEGY, TTRUE);

            TMatrix44 oBurst = TMatrix44::IDENTITY;
            oBurst.RotateX(lbl_801984C8 * 0.5f);
            oBurst.SetTranslation(oPosition);
            m_oBurst.StartDelayed(oBurst);
            HitPlayersNearby();
            m_iState = 2;
        }
        if (m_oModel)
            m_oModel->SetPosition(m_vPosition);
        break;
    }
    case 2:
        UpdateRing(a_fDeltaTime, 0);
        if (m_fTime > 0.5f) {
            m_iState = 3;
            TVector4 oPosition;
            GetModelPosition(m_aRings[0], oPosition);
            oPosition.y += -0.25f;
            AParticleManager::ms_pSingleton->StartEffect(g_strCrockerimplodeRing, oPosition, TVector4::VEC_NEGY, TTRUE);
            UpdateRing(a_fDeltaTime, 1);
        }
        m_oBurst.Update(a_fDeltaTime);
        break;
    case 3: {
        AParticleBurst *pBurst = &m_oBurst;
        UpdateRing(a_fDeltaTime, 0);
        UpdateRing(a_fDeltaTime, 1);
        pBurst->Update(a_fDeltaTime);
        if (pBurst->m_fTimeLeft == -1.0f && m_afRingTimes[0] == 0.0f && m_afRingTimes[1] == 0.0f)
            Finish();
        break;
    }
    }
}

void AProjectileCrockerPowerDrain::Finish()
{
    AModelInstance *pModel = m_oModel.Get();
    if (pModel) {
        m_oModel = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
    for (TINT i = 0; i < 2; i++) {
        if (m_aRings[i]) {
            AModelInstance *pRing = m_aRings[i];
            m_aRings[i] = TNULL;
            AModelManager::ms_pSingleton->DestroyInstance(pRing);
        }
    }
    StopEffects();
    m_pHitPlayer = TNULL;
    m_iState = 0;
    AProjectile::Finish();
}

void AProjectileCrockerPowerDrain::OnLifeTimeEnd()
{
    m_oBurst.Cancel();
    Finish();
}

void AProjectileCrockerPowerDrain::StopEffects()
{
    if (m_pTrail) {
        m_pTrail->StopEmitting(0, 1);
        m_pTrail = TNULL;
    }
    if (m_pGlow) {
        m_pGlow->Reset();
        m_pGlow->m_pMatrix = TNULL;
        m_pGlow = TNULL;
    }
    if (m_pHitEffect) {
        m_pHitEffect->Kill();
        m_pHitEffect = TNULL;
    }
}

void AProjectileCrockerPowerDrain::UpdateRing(TFLOAT a_fDeltaTime, TINT a_iIndex)
{
    m_afRingScales[a_iIndex] += a_fDeltaTime * 1.5f;
    SetModelUnk20(m_aRings[a_iIndex], m_afRingScales[a_iIndex]);
    m_afRingTimes[a_iIndex] -= a_fDeltaTime;
    if (m_afRingTimes[a_iIndex] < 0.0f)
        m_afRingTimes[a_iIndex] = 0.0f;
    TFLOAT fAlpha = m_afRingTimes[a_iIndex] * (1.0f / 1.5f);
    if (fAlpha > 0.66f)
        m_aRings[a_iIndex]->SetOpacity(1.0f);
    else
        m_aRings[a_iIndex]->SetOpacity(fAlpha * (1.0f / 0.66f));
}

void AProjectileCrockerPowerDrain::HitPlayersNearby()
{
    TUINT32 uiCount;
    AEntityHashResult *apFound =
        AEntityHash::ms_pSingleton->FindInRadius(&m_vPosition, 3.0f, &uiCount, TNULL, 0, 500, 0);
    for (TUINT32 i = 0; i < uiCount; i++) {
        if (apFound[i].m_pEntity->IsA(&APlayerEntity::ms_oClass)) {
            ANTWorldEntity *pEntity = apFound[i].m_pEntity;
            AMotorComponent *pMotor = (AMotorComponent *)pEntity->m_oComponents.m_pMotor;
            if (pMotor->IsA(&AGndMotorComponent::ms_oClass) && pMotor->IsOnGround())
                pEntity->HandleMessage(static_cast<TObject *>(m_pOwner), 0x5B, &m_vPosition);
        }
    }
}

void AProjectileCrockerPowerDrain::SteerVelocity(TFLOAT a_fDeltaTime)
{
    TMatrix44 oMatrix;
    m_oModel->GetMatrix(oMatrix);
    TVector4 &rRight = oMatrix.AsBasisVector4(BASISVECTOR_RIGHT);
    TVector4 &rUp = oMatrix.AsBasisVector4(BASISVECTOR_UP);
    TVector4 &rForward = oMatrix.AsBasisVector4(BASISVECTOR_FORWARD);

    TFLOAT fRight = rRight.DotProduct3(m_vSteerDirection);
    TFLOAT fSign = TMath::Sign(fRight);
    TFLOAT fSpeed = fSign * 4.0f;
    fRight -= m_fTime * fSpeed;
    if (fRight * fSign < 0.0f)
        fRight = 0.0f;

    TFLOAT fUp = rUp.DotProduct3(m_vSteerDirection);
    fSign = TMath::Sign(fUp);
    fSpeed = fSign * 4.0f;
    fUp -= m_fTime * fSpeed;
    if (fUp * fSign < 0.0f)
        fUp = 0.0f;

    TFLOAT fForward = rForward.DotProduct3(m_vSteerDirection);
    TFLOAT fT = m_fTime + 0.3f;
    fForward += TMath::Abs(fT * fT * fT) * 10.0f;
    if (fForward > 20.0f)
        fForward = 20.0f;
    if (fForward > 3.0f && m_pTrail)
        m_pTrail->Start();

    m_vVelocity = rForward * fForward + rRight * fRight + rUp * fUp;
}

void AProjectileCrockerPowerDrain::SetVelocity(const TVector4 &a_rVelocity)
{
    m_vVelocity = a_rVelocity;
    m_vSteerDirection = a_rVelocity;
}

TFLOAT AProjectileCrockerPowerDrain::UnkStripped()
{
    return -1.0f;
}
