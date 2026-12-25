// Unit 0x7F1F700C-END: AWalkerShield.
#include <new>
#include "toshi/TRenderName.h"
#include "game/AWalkerShield.h"
#include "game/AAnimatableObject.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/ARandom.h"
#include "game/ASoundManager.h"
#include "game/AKeyframedPair.h"
#include "game/AToshiAnimationRef.h"
#include "toshi/TStringManager.h"

extern TPString8 g_strAnimLoop __asm__("g_strAnimLoop");

extern TPString8 g_strFxWalkershield __asm__("g_strFxWalkershield");

// .sdata2 float 0.5 (followed by 1.0, 1.65 and 0.33 that no code reads).
extern const TFLOAT g_fWalkerRipplePeriod __asm__("g_fWalkerRipplePeriod");

TDEFINE_CLASS_NORUNTIME(AWalkerShield, ANTWorldEntityAnimated, 0x10000, 1);

// ---------------------------------------------------------------------------
// AWalkerShield.

AWalkerShield::AWalkerShield()
    : ANTWorldEntityAnimated(g_strFxWalkershield), m_iShieldState(0), m_oModel15C(TNULL),
      m_oValue160(0.33f, 0.0f), m_oModel178(TNULL), m_iSound1B0(-1)
{
    m_pAnimatable->GetModelRef()->SetBlendModeAlpha();
    BuildAnimation();
    m_pAnimatable->PlayAnimation(g_strAnimLoop)->SetSpeed(2.0f);

    m_oModel15C = g_pModelManager->CreateInstance(TString8("fx_walkershieldadd", TNULL));
    m_oModel15C->SetBlendModeByClass();
    m_oModel15C->SetUVWrap(0, 0);

    m_oModel178 = g_pModelManager->CreateInstance(TString8("fx_walkershieldglow", TNULL));
    m_oModel178->SetBlendModeAlpha();

    for (TINT i = 0; i < 3; i++) {
        TString8 oName;
        oName.Format("dummy0%d", i + 1);
        m_aiIndices1A0[i] = m_pAnimatable->GetModelRef()->GetBone(oName.m_pBuffer);
        m_aObjects17C[i].Set(i, g_fWalkerRipplePeriod * (TFLOAT)i * (1.0f / 3.0f));
    }
    SetVisible(0);
}

AWalkerShield::~AWalkerShield()
{
    if (m_oModel178) {
        AModelInstance *pModel = m_oModel178.Get();
        m_oModel178 = TNULL;
        g_pModelManager->DestroyInstance(pModel);
    }
    if (m_oModel15C) {
        AModelInstance *pModel = m_oModel15C.Get();
        m_oModel15C = TNULL;
        g_pModelManager->DestroyInstance(pModel);
    }
    {
        TRef<ANamedAnimationSet> oSet(m_pAnimatable->m_oAnimations.m_pNamedAnimationSet);
        oSet->RemoveAnimation(m_pAnimation154);
    }
    if (m_pAnimation154)
        delete m_pAnimation154;
}

void AWalkerShield::BuildAnimation()
{
    ANamedAnimationSet *pSet = m_pAnimatable->m_oAnimations.GetNamedAnimationSet();
    m_pAnimation154 = new ANamedAnimation(&g_oGlobalAllocator);
    ANamedAnimationSettings oVec;
    oVec.m_iUnk10 = 1;
    m_pAnimation154->Create(&g_strAnimLoop, m_pAnimatable->GetModelRef()->GetSkeleton(), oVec);
    pSet->AddAnimation(m_pAnimation154);
}

void AWalkerShield::SetVisible(TINT a_iUnk)
{
    ANTWorldEntityAnimated::SetVisible(a_iUnk);
    m_oModel15C->SetVisible(a_iUnk);
    m_oModel178->SetVisible(a_iUnk);
    for (TINT i = 0; i < 3; i++)
        m_aObjects17C[i].SetVisible(a_iUnk);
}

void AWalkerShield::SetMatrix(const TMatrix44 &a_rcTransform)
{
    ANTWorldEntityAnimated::SetMatrix(a_rcTransform);
    m_oModel15C->SetMatrix(a_rcTransform);
    m_oModel178->SetMatrix(a_rcTransform);
    for (TINT i = 0; i < 3; i++) {
        TMatrix44 oMatrix;
        m_pAnimatable->GetModelRef()->GetBoneMatrix(m_aiIndices1A0[i], oMatrix);
        m_aObjects17C[i].SetMatrix(oMatrix);
    }
}

void AWalkerShield::SetPosition(const TVector4 &a_rcPosition)
{
    ANTWorldEntityAnimated::SetPosition(a_rcPosition);
    m_oModel15C->SetPosition(a_rcPosition);
    m_oModel178->SetPosition(a_rcPosition);
    for (TINT i = 0; i < 3; i++) {
        TMatrix44 oMatrix;
        m_pAnimatable->GetModelRef()->GetBoneMatrix(m_aiIndices1A0[i], oMatrix);
        m_aObjects17C[i].SetPosition(oMatrix.GetTranslation());
    }
}

void AWalkerShield::RaiseShield()
{
    if (m_iShieldState == 0) {
        m_iShieldState = 1;
        m_fScaleDuration = 1.0f;
        m_fScaleTime = 0.0f;
        m_fRippleTime = 0.0f;
        m_oValue160.Reset();
        m_iSound1B0 = ASoundManager::ms_pSingleton->PlayCue3D(0x33, m_vTranslation.AsVector3(), -1.0f);
    }
}

void AWalkerShield::LowerShield()
{
    if (((TUINT)(m_iShieldState - 1) <= 1U) && m_iSound1B0 != -1) {
        ASoundManager::ms_pSingleton->StopCue(m_iSound1B0);
        m_iSound1B0 = -1;
    }
    if (m_iShieldState == 2) {
        m_iShieldState = 3;
        m_fScaleDuration = 0.33f;
    } else if (m_iShieldState == 1) {
        m_iShieldState = 3;
        m_fScaleDuration = (1.0f - m_fScaleDuration) * 0.33f;
    }
}

void AWalkerShield::Tick(TFLOAT a_fDelta)
{
    if (m_iShieldState == 0)
        return;

    ANTWorldEntityAnimated::Tick(a_fDelta);
    TFLOAT fStrength = 1.0f;
    if (m_iShieldState == 1) {
        if (m_fScaleDuration == 1.0f)
            SetVisible(1);
        TFLOAT fTime = m_fScaleDuration - a_fDelta;
        m_fScaleDuration = fTime;
        if (fTime <= 0.0f) {
            m_iShieldState = 2;
        } else {
            fStrength = 1.0f - fTime;
        }
    } else if (m_iShieldState == 3) {
        TFLOAT fTime = m_fScaleDuration - a_fDelta;
        m_fScaleDuration = fTime;
        if (fTime <= 0.0f) {
            m_iShieldState = 0;
            SetVisible(0);
            return;
        }
        fStrength = fTime * 3.030303f;
    }

    m_pAnimatable->GetModelRef()->SetOpacity(fStrength);
    m_oModel178->SetOpacity(fStrength);

    m_fRippleTime += a_fDelta;
    if (g_fWalkerRipplePeriod <= m_fRippleTime) {
        TFLOAT fValue = m_fRippleTime;
        do {
            fValue -= g_fWalkerRipplePeriod;
        } while (g_fWalkerRipplePeriod <= fValue);
        m_fRippleTime = fValue;
    }
    for (TINT i = 0; i < 3; i++)
        m_aObjects17C[i].UpdateRipple(m_fRippleTime, fStrength);

    m_fScaleTime += a_fDelta;
    if (m_fScaleTime >= 1.0f) {
        TFLOAT fValue = m_fScaleTime;
        do {
            fValue -= 1.0f;
        } while (fValue >= 1.0f);
        m_fScaleTime = fValue;
    }

    TFLOAT fHalf = 0.5f;
    TFLOAT fScale;
    if (fHalf > m_fScaleTime)
        fScale = (m_fScaleTime / fHalf) * fHalf + fHalf;
    else
        fScale = (1.0f - (m_fScaleTime / fHalf - 1.0f)) * fHalf + fHalf;

    m_oModel15C->SetOpacity(fStrength * fScale);
    m_oValue160.Update(a_fDelta);
    m_oModel15C->SetFXMeshValues(m_oValue160.m_fValue1, 0, m_oValue160.GetValue2(), 0);
}
