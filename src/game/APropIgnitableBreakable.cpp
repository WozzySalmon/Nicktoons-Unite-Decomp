// Unit 0x7F1304F4-0x7F131DDC (will be game/APropIgnitableBreakable.cpp):
// APropIgnitableBreakable (include/game/APropIgnitableBreakable.h).

#include <new>
// Nothing here uses them, but the original's .rodata has TRenderName.h's
// "[ERROR]" message and TTextureFactory.h's two HAL names after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/APropIgnitableBreakable.h"
#include "game/AApplication.h"
#include "game/AFreeCamera.h"
#include "game/AAnimatableObject.h"
#include "game/AAnimatableObjectView.h"
#include "game/AModelManager.h"
#include "game/AEntityParams.h"
#include "game/ATriggerUtil.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/ASoundManager.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "toshi/TStringManager.h"
#include "toshi/TMatrix44.h"

extern TPString8 g_strFireTorch __asm__("g_strFireTorch");
extern TPString8 g_strSmokeTorch __asm__("g_strSmokeTorch");
extern AModelManager *g_pModelManager __asm__("g_pModelManager");

TDEFINE_CLASS(APropIgnitableBreakable, APropBreakable, 0x10000, 16);

APropIgnitableBreakable::APropIgnitableBreakable()
    : m_fFireTime(0.0f), m_fIgniteTime(5.0f), m_iIgnited(0), m_iIgniteType(0),
      m_strFireType(g_strFireTorch), m_strSmokeType(g_strSmokeTorch), m_fSmokeOffset(0.3f), m_pFireEffect(TNULL),
      m_pSmokeEffect(TNULL), m_iFlameBone(-1), m_bAnimationPlayed(0), m_iSoundHandle(-1), m_iTriggerOnce(1), m_iHasTriggered(0)
{
    m_fMaxThrowSpeed = m_vEntityHalfSize.y;
    m_fMinThrowSpeed = m_vEntityHalfSize.x;
    m_fObjectWeight = 0.0f;
    m_iOnGround = 1;
    m_vPropVelocity = TVector4::VEC_ZERO;
}

APropIgnitableBreakable::~APropIgnitableBreakable()
{
    AModelInstance *pModel = m_pGlowModel.Get();
    if (pModel) {
        m_pGlowModel = (AModelInstance *)TNULL;
        g_pModelManager->DestroyInstance(pModel);
    }
    SetFireSound(0);
}

void APropIgnitableBreakable::Tick(TFLOAT a_fDeltaTime)
{
    TFLOAT fDistSq = TVector4::DistanceSq(ACameraManager::ms_pSingleton->GetCurrentCamera()->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION), m_vTranslation);
    TINT iNear = fDistSq <= 400.0f;
    if (iNear == 0) {
        SetFireSound(0);
    } else if (m_iIgnited == 1) {
        SetFireSound(1);
    }
    UpdateFirePosition();
    switch (m_iIgnited) {
    case 1: {
        TINT iType = m_iIgniteType;
        if (iType != 0) {
        if (iType >= 0) {
        if (iType <= 2) {
            TINT iExpired = m_fFireTime <= 0.0f;
            if (iExpired == 0) {
                m_fFireTime -= a_fDeltaTime;
            } else {
                m_fFireTime = 0.0f;
                if (iType != 1) {
                    if (iType == 2) {
                        Break();
                        m_iIgnited = 0;
                        Extinguish();
                    }
                } else {
                    m_iIgnited = 0;
                    Extinguish();
                }
            }
        }
        }
        }
        break;
    }
    case 0:
        break;
    }
    APropBreakable::Tick(a_fDeltaTime);
}

void APropIgnitableBreakable::PreRenderUpdate()
{
    if (m_pGlowModel)
        m_pGlowModel->UpdateBillboard();
}

void APropIgnitableBreakable::ProcessParams(AEntityParams *a_pProperties)
{
    TPString8 oIgniteType;
    a_pProperties->GetString(oIgniteType, "IgniteType");
    m_iIgniteType = GetIgniteType(oIgniteType.GetString());

    const char *szState;
    a_pProperties->GetString(szState, "IgniteState");
    m_iIgnited = GetIgniteState(szState);
    a_pProperties->GetFloat(m_fIgniteTime, "IgniteTime");
    a_pProperties->GetIntAsBool(m_iTriggerOnce, "TriggerOnce");

    // The fire type's default goes to the smoke type (0x2B4) in the
    // original too; the smoke type then overwrites it.
    if (a_pProperties->GetString(m_strFireType, "FireType") == 0)
        m_strSmokeType = g_strFireTorch;
    if (a_pProperties->GetString(m_strSmokeType, "SmokeType") == 0)
        m_strSmokeType = g_strSmokeTorch;
    if (a_pProperties->GetString(m_strSmokeOffType, "SmokeOffType") == 0)
        m_strSmokeOffType = m_strSmokeType;
    if (a_pProperties->GetFloat(m_fSmokeOffset, "SmokeOffset") == 0)
        m_fSmokeOffset = 0.3f;

    TFLOAT fGlowSize;
    TFLOAT fGlowOffset;
    if (a_pProperties->GetFloat(fGlowSize, "GlowSize") == 0)
        fGlowSize = 0.5f;
    if (a_pProperties->GetFloat(fGlowOffset, "GlowOffset") == 0)
        fGlowOffset = 0.5f;

    TPString8 oModelName;
    if (a_pProperties->GetString(oModelName, "GlowModel") == 1 && ((const TString8 *)oModelName)->Length() > 0) {
        m_pGlowModel = g_pModelManager->CreateInstance(*(const TString8 *)oModelName);
        m_pGlowModel->SetMatrix(TMatrix44::IDENTITY);
        m_pGlowModel->SetVisible(0);
        m_pGlowModel->SetBlendModeAlpha();
        m_pGlowModel->m_iFlags |= 0x10;
        m_pGlowModel->SetBoundingSphere(TVector4(0.0f, 0.0f, 0.0f, fGlowSize * 0.5f + fGlowOffset));
        m_pGlowModel->SetScale(TVector4(fGlowSize, fGlowOffset, fGlowSize, 1.0f));
    }
    APropBreakable::ProcessParams(a_pProperties);
    a_pProperties->GetString(m_strAnimationOnIgnite, "AnimationOnIgnite");
    a_pProperties->GetString(m_strAnimationOnPutOut, "AnimationOnPutOut");

    TRef<AModelInstance> oRef(((AAnimatableObjectView *)m_pAnimatable)->m_refModel);
    m_iFlameBone = oRef->FindBone(TString8("flame", 0));
}

void APropIgnitableBreakable::HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    switch (a_iUnk) {
    case 6:
    case 7:
        if (m_iIgnited == 1)
            break;
        if (m_iTriggerOnce != 0 && (m_iTriggerOnce != 1 || m_iHasTriggered != 0))
            break;
        Ignite();
        m_iHasTriggered = 1;
        break;
    case 0x22: {
        TINT iState = m_iIgnited;
        if (iState != 1)
            break;
        if (m_iTriggerOnce != 0 && (m_iTriggerOnce != 1 || m_iHasTriggered != 0))
            break;
        Extinguish();
        m_iHasTriggered = iState;
        break;
    }
    }
}

void APropIgnitableBreakable::Break()
{
    APropBreakable::Break();
    SetFireSound(0);
}

void APropIgnitableBreakable::Ignite()
{
    StartFire();
    StopFlameEffect();
    StartFlameEffect(0);
    m_iIgnited = 1;
    m_fFireTime = m_fIgniteTime;
    SetFireSound(1);
    TriggerIfTarget();
    PlayStateAnimationNamed(&m_strAnimationOnIgnite);
}

void APropIgnitableBreakable::Extinguish()
{
    StopFire();
    StopFlameEffect();
    StartFlameEffect(1);
    m_iIgnited = 0;
    m_fFireTime = 0.0f;
    TriggerIfTarget();
    SetFireSound(0);
    PlayStateAnimationNamed(&m_strAnimationOnPutOut);
}

// The two lookup tables used by GetIgniteType and GetIgniteState.
static const TCHAR *s_aAPropIgnitableBreakableIgniteTypes[] = {
    "LIGHTABLE_FOREVER", "LIGHTABLE_NO_DESTROY", "LIGHTABLE_DESTROY"
};
static const TCHAR *s_aAPropIgnitableBreakableIgniteStates[] = {
    "NOT_IGNITED", "IGNITED"
};

void APropIgnitableBreakable::OnVisibilityChanged(TBOOL a_bOn)
{
    ANTWorldEntity::OnVisibilityChanged(a_bOn);
    if (a_bOn == 0) {
        if (m_pFireEffect)
            StopFire();
        if (m_pSmokeEffect)
            StopFlameEffect();
    } else if (m_iIgnited == 1) {
        StartFlameEffect(0);
        StartFire();
    } else {
        StartFlameEffect(1);
    }
}

void APropIgnitableBreakable::TriggerIfTarget()
{
    if (GetFirstTarget())
        TriggerAllTargets(this);
}

TINT APropIgnitableBreakable::GetIgniteType(const char *a_pName)
{
    for (TINT i = 0; i < 3; i++) {
        if (TStringManager::String8CompareNoCase(s_aAPropIgnitableBreakableIgniteTypes[i], a_pName, -1) == 0)
            return i;
    }
    return 4;
}

TINT APropIgnitableBreakable::GetIgniteState(const char *a_pName)
{
    const TCHAR **pNames = s_aAPropIgnitableBreakableIgniteStates;
    for (TINT i = 0; i < 2; i++) {
        if (TStringManager::String8CompareNoCase(pNames[i], a_pName, -1) == 0)
            return i;
    }
    return 3;
}

void APropIgnitableBreakable::StartFire()
{
    if (m_pFireEffect)
        return;
    TVector4 vPos;
    TMatrix44 m;
    if (m_iFlameBone != -1) {
        m = TMatrix44::IDENTITY;
        {
            TRef<AModelInstance> oRef(m_pAnimatable->GetModelRef());
            oRef->GetBoneMatrix(m_iFlameBone, m);
        }
        m.GetTranslation(vPos);
    } else {
        vPos = m_vTranslation;
        vPos.y -= GetHalfSize()->y;
    }
    if (m_pGlowModel) {
        m_pGlowModel->SetPosition(vPos);
        m_pGlowModel->SetVisible(1);
    }
    m_pFireEffect = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(m_strFireType, vPos, TVector4::VEC_NEGY, 1);
}

void APropIgnitableBreakable::UpdateFirePosition()
{
    if (m_iFlameBone == -1 || (m_pFireEffect == TNULL && m_pSmokeEffect == TNULL))
        return;
    TVector4 vPos;
    TMatrix44 m;
    m = TMatrix44::IDENTITY;
    {
        TRef<AModelInstance> oRef(m_pAnimatable->GetModelRef());
        oRef->GetBoneMatrix(m_iFlameBone, m);
    }
    m.GetTranslation(vPos);
    if (m_pGlowModel)
        m_pGlowModel->SetPosition(vPos);
    if (m_pFireEffect)
        m_pFireEffect->m_vPosition = vPos;
    if (m_pSmokeEffect) {
        if (m_iIgnited == 1)
            vPos.y -= m_fSmokeOffset;
        m_pSmokeEffect->m_vPosition = vPos;
    }
}

void APropIgnitableBreakable::StopFire()
{
    if (m_pFireEffect) {
        m_pFireEffect->StopEmitting(0, 1);
        m_pFireEffect = TNULL;
    }
    if (m_pGlowModel)
        m_pGlowModel->SetVisible(0);
}

void APropIgnitableBreakable::StartFlameEffect(TBOOL a_bUnk)
{
    TVector4 vPos;
    TINT iBone;
    {
        TRef<AModelInstance> oRef(m_pAnimatable->GetModelRef());
        iBone = oRef->FindBone(TString8("flame", 0));
    }
    if (iBone != -1) {
        TMatrix44 m;
        m = TMatrix44::IDENTITY;
        {
            TRef<AModelInstance> oRef(m_pAnimatable->GetModelRef());
            oRef->GetBoneMatrix(iBone, m);
        }
        m.GetTranslation(vPos);
    } else {
        vPos = m_vTranslation;
        vPos.y -= GetHalfSize()->y;
    }
    if (a_bUnk != 0) {
        m_pSmokeEffect = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(m_strSmokeOffType, vPos, TVector4::VEC_NEGY, 1);
    } else {
        vPos.y -= m_fSmokeOffset;
        m_pSmokeEffect = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(m_strSmokeType, vPos, TVector4::VEC_NEGY, 1);
    }
}

void APropIgnitableBreakable::StopFlameEffect()
{
    if (m_pSmokeEffect) {
        m_pSmokeEffect->StopEmitting(0, 1);
        m_pSmokeEffect = TNULL;
    }
}

void APropIgnitableBreakable::PlayStateAnimationNamed(TPString8 *a_pName)
{
    if (m_bAnimationPlayed)
        return;
    const TString8 *pName = &a_pName->GetString8();
    if (pName->m_iStrLen > 0) {
        m_bAnimationPlayed = 1;
        ((AAnimatableObject *)m_pAnimatable)->KillAllAnimations();
        PlayNamedAnimation(*a_pName, 1.0f, 0);
    }
}

void APropIgnitableBreakable::SetFireSound(TBOOL a_bOn)
{
    if (a_bOn == 1) {
        if (m_iSoundHandle == -1)
            m_iSoundHandle = ASoundManager::ms_pSingleton->PlayCue3D(0xA4, m_vTranslation.AsVector3(), -1.0f);
    } else if (m_iSoundHandle != -1) {
        ASoundManager::ms_pSingleton->StopCue(m_iSoundHandle);
        m_iSoundHandle = -1;
    }
}

void APropIgnitableBreakable::OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    if (m_iTriggerOnce == 0 || (m_iTriggerOnce == 1 && m_iHasTriggered == 0)) {
        if (m_iIgnited != 1)
            Ignite();
        else
            Extinguish();
        m_iHasTriggered = 1;
    }
}

// The original emits this after the static initialiser: it is inline.
inline TBOOL APropIgnitableBreakable::IsAttackableProp()
{
    return m_iIgnited != 1;
}
