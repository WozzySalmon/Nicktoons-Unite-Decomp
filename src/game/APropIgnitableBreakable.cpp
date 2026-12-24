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
#include "game/TUnk7F021524.h"
#include "game/AModelManager.h"
#include "game/AEntityParams.h"
#include "game/ATriggerUtil.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/ASoundManager.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "toshi/TStringManager.h"
#include "toshi/TMatrix44.h"

extern TPString8 lbl_80196F90 __asm__("lbl_80196F90");
extern TPString8 lbl_80197230 __asm__("lbl_80197230");
extern AModelManager *lbl_801958A0 __asm__("lbl_801958A0");

TDEFINE_CLASS(APropIgnitableBreakable, APropBreakable, 0x10000, 16);

APropIgnitableBreakable::APropIgnitableBreakable()
    : m_fUnk2A0(0.0f), m_fUnk2A4(5.0f), m_iUnk2A8(0), m_iUnk2AC(0),
      m_strUnk2B0(lbl_80196F90), m_strUnk2B4(lbl_80197230), m_fUnk2BC(0.3f), m_pUnk2C0(TNULL),
      m_pUnk2C4(TNULL), m_iUnk2CC(-1), m_bUnk2D8(0), m_iSoundHandle(-1), m_iUnk2E0(1), m_iUnk2E4(0)
{
    m_fUnk254 = m_vEntityHalfSize.y;
    m_fUnk250 = m_vEntityHalfSize.x;
    m_fUnk184 = 0.0f;
    m_iUnk204 = 1;
    m_vUnk170 = TVector4::VEC_ZERO;
}

APropIgnitableBreakable::~APropIgnitableBreakable()
{
    AModelInstance *pModel = m_pUnk2C8.Get();
    if (pModel) {
        m_pUnk2C8 = (AModelInstance *)TNULL;
        lbl_801958A0->DestroyInstance(pModel);
    }
    SetFireSound(0);
}

void APropIgnitableBreakable::Tick(TFLOAT a_fDeltaTime)
{
    TFLOAT fDistSq = TVector4::DistanceSq(ACameraManager::ms_pSingleton->GetUnk4()->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION), m_vTranslation);
    TINT iNear = fDistSq <= 400.0f;
    if (iNear == 0) {
        SetFireSound(0);
    } else if (m_iUnk2A8 == 1) {
        SetFireSound(1);
    }
    UpdateFirePosition();
    switch (m_iUnk2A8) {
    case 1: {
        TINT iType = m_iUnk2AC;
        if (iType != 0) {
        if (iType >= 0) {
        if (iType <= 2) {
            TINT iExpired = m_fUnk2A0 <= 0.0f;
            if (iExpired == 0) {
                m_fUnk2A0 -= a_fDeltaTime;
            } else {
                m_fUnk2A0 = 0.0f;
                if (iType != 1) {
                    if (iType == 2) {
                        Break();
                        m_iUnk2A8 = 0;
                        Extinguish();
                    }
                } else {
                    m_iUnk2A8 = 0;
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
    if (m_pUnk2C8)
        m_pUnk2C8->UpdateBillboard();
}

void APropIgnitableBreakable::ProcessParams(AEntityParams *a_pProperties)
{
    TPString8 oIgniteType;
    a_pProperties->GetString(oIgniteType, "IgniteType");
    m_iUnk2AC = GetIgniteType(oIgniteType.GetString());

    const char *szState;
    a_pProperties->GetString(szState, "IgniteState");
    m_iUnk2A8 = GetIgniteState(szState);
    a_pProperties->GetFloat(m_fUnk2A4, "IgniteTime");
    a_pProperties->GetIntAsBool(m_iUnk2E0, "TriggerOnce");

    // The fire type's default goes to the smoke type (0x2B4) in the
    // original too; the smoke type then overwrites it.
    if (a_pProperties->GetString(m_strUnk2B0, "FireType") == 0)
        m_strUnk2B4 = lbl_80196F90;
    if (a_pProperties->GetString(m_strUnk2B4, "SmokeType") == 0)
        m_strUnk2B4 = lbl_80197230;
    if (a_pProperties->GetString(m_strUnk2B8, "SmokeOffType") == 0)
        m_strUnk2B8 = m_strUnk2B4;
    if (a_pProperties->GetFloat(m_fUnk2BC, "SmokeOffset") == 0)
        m_fUnk2BC = 0.3f;

    TFLOAT fGlowSize;
    TFLOAT fGlowOffset;
    if (a_pProperties->GetFloat(fGlowSize, "GlowSize") == 0)
        fGlowSize = 0.5f;
    if (a_pProperties->GetFloat(fGlowOffset, "GlowOffset") == 0)
        fGlowOffset = 0.5f;

    TPString8 oModelName;
    if (a_pProperties->GetString(oModelName, "GlowModel") == 1 && ((const TString8 *)oModelName)->Length() > 0) {
        m_pUnk2C8 = lbl_801958A0->CreateInstance(*(const TString8 *)oModelName);
        m_pUnk2C8->SetMatrix(TMatrix44::IDENTITY);
        m_pUnk2C8->SetVisible(0);
        m_pUnk2C8->SetBlendModeAlpha();
        m_pUnk2C8->m_iFlags |= 0x10;
        m_pUnk2C8->SetBoundingSphere(TVector4(0.0f, 0.0f, 0.0f, fGlowSize * 0.5f + fGlowOffset));
        m_pUnk2C8->SetUnk20(TVector4(fGlowSize, fGlowOffset, fGlowSize, 1.0f));
    }
    APropBreakable::ProcessParams(a_pProperties);
    a_pProperties->GetString(m_strUnk2D0, "AnimationOnIgnite");
    a_pProperties->GetString(m_strUnk2D4, "AnimationOnPutOut");

    TRef<AModelInstance> oRef(((TUnk7F021524 *)m_pAnimD0)->m_oRef3C);
    m_iUnk2CC = oRef->FindBone(TString8("flame", 0));
}

void APropIgnitableBreakable::HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    switch (a_iUnk) {
    case 6:
    case 7:
        if (m_iUnk2A8 == 1)
            break;
        if (m_iUnk2E0 != 0 && (m_iUnk2E0 != 1 || m_iUnk2E4 != 0))
            break;
        Ignite();
        m_iUnk2E4 = 1;
        break;
    case 0x22: {
        TINT iState = m_iUnk2A8;
        if (iState != 1)
            break;
        if (m_iUnk2E0 != 0 && (m_iUnk2E0 != 1 || m_iUnk2E4 != 0))
            break;
        Extinguish();
        m_iUnk2E4 = iState;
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
    m_iUnk2A8 = 1;
    m_fUnk2A0 = m_fUnk2A4;
    SetFireSound(1);
    TriggerIfTarget();
    PlayStateAnimationNamed(&m_strUnk2D0);
}

void APropIgnitableBreakable::Extinguish()
{
    StopFire();
    StopFlameEffect();
    StartFlameEffect(1);
    m_iUnk2A8 = 0;
    m_fUnk2A0 = 0.0f;
    TriggerIfTarget();
    SetFireSound(0);
    PlayStateAnimationNamed(&m_strUnk2D4);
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
        if (m_pUnk2C0)
            StopFire();
        if (m_pUnk2C4)
            StopFlameEffect();
    } else if (m_iUnk2A8 == 1) {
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
    if (m_pUnk2C0)
        return;
    TVector4 vPos;
    TMatrix44 m;
    if (m_iUnk2CC != -1) {
        m = TMatrix44::IDENTITY;
        {
            TRef<AModelInstance> oRef(m_pAnimD0->GetModelRef());
            oRef->GetBoneMatrix(m_iUnk2CC, m);
        }
        m.GetTranslation(vPos);
    } else {
        vPos = m_vTranslation;
        vPos.y -= GetHalfSize()->y;
    }
    if (m_pUnk2C8) {
        m_pUnk2C8->SetPosition(vPos);
        m_pUnk2C8->SetVisible(1);
    }
    m_pUnk2C0 = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(m_strUnk2B0, vPos, TVector4::VEC_NEGY, 1);
}

void APropIgnitableBreakable::UpdateFirePosition()
{
    if (m_iUnk2CC == -1 || (m_pUnk2C0 == TNULL && m_pUnk2C4 == TNULL))
        return;
    TVector4 vPos;
    TMatrix44 m;
    m = TMatrix44::IDENTITY;
    {
        TRef<AModelInstance> oRef(m_pAnimD0->GetModelRef());
        oRef->GetBoneMatrix(m_iUnk2CC, m);
    }
    m.GetTranslation(vPos);
    if (m_pUnk2C8)
        m_pUnk2C8->SetPosition(vPos);
    if (m_pUnk2C0)
        m_pUnk2C0->m_vPosition = vPos;
    if (m_pUnk2C4) {
        if (m_iUnk2A8 == 1)
            vPos.y -= m_fUnk2BC;
        m_pUnk2C4->m_vPosition = vPos;
    }
}

void APropIgnitableBreakable::StopFire()
{
    if (m_pUnk2C0) {
        m_pUnk2C0->StopEmitting(0, 1);
        m_pUnk2C0 = TNULL;
    }
    if (m_pUnk2C8)
        m_pUnk2C8->SetVisible(0);
}

void APropIgnitableBreakable::StartFlameEffect(TBOOL a_bUnk)
{
    TVector4 vPos;
    TINT iBone;
    {
        TRef<AModelInstance> oRef(m_pAnimD0->GetModelRef());
        iBone = oRef->FindBone(TString8("flame", 0));
    }
    if (iBone != -1) {
        TMatrix44 m;
        m = TMatrix44::IDENTITY;
        {
            TRef<AModelInstance> oRef(m_pAnimD0->GetModelRef());
            oRef->GetBoneMatrix(iBone, m);
        }
        m.GetTranslation(vPos);
    } else {
        vPos = m_vTranslation;
        vPos.y -= GetHalfSize()->y;
    }
    if (a_bUnk != 0) {
        m_pUnk2C4 = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(m_strUnk2B8, vPos, TVector4::VEC_NEGY, 1);
    } else {
        vPos.y -= m_fUnk2BC;
        m_pUnk2C4 = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(m_strUnk2B4, vPos, TVector4::VEC_NEGY, 1);
    }
}

void APropIgnitableBreakable::StopFlameEffect()
{
    if (m_pUnk2C4) {
        m_pUnk2C4->StopEmitting(0, 1);
        m_pUnk2C4 = TNULL;
    }
}

void APropIgnitableBreakable::PlayStateAnimationNamed(TPString8 *a_pName)
{
    if (m_bUnk2D8)
        return;
    const TString8 *pName = &a_pName->GetString8();
    if (pName->m_iStrLen > 0) {
        m_bUnk2D8 = 1;
        ((AAnimatableObject *)m_pAnimD0)->KillAllAnimations();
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
    if (m_iUnk2E0 == 0 || (m_iUnk2E0 == 1 && m_iUnk2E4 == 0)) {
        if (m_iUnk2A8 != 1)
            Ignite();
        else
            Extinguish();
        m_iUnk2E4 = 1;
    }
}

// The original emits this after the static initialiser: it is inline.
inline TBOOL APropIgnitableBreakable::IsAttackableProp()
{
    return m_iUnk2A8 != 1;
}
