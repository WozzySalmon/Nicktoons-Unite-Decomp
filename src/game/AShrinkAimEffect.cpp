// Unit 0x7F1DDAA8-0x7F1DE9D0: AShrinkAimEffect, an aiming effect (include/game/AShadowManager.h).
// Split from the old game/AShadowManager.cpp, which held this file and its
// neighbours: each had its own "bad_alloc" in .rodata.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TPString8.h"
#include "game/AParticle.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AGameplayData.h"
#include "game/AModelManager.h"
#include "toshi/TMatrix44.h"
#include "toshi/TMath.h"
#include "game/ARandom.h"
#include "game/APlayerManager.h"
#include "game/ABossData.h"
#include "game/AShadowManager.h"
#include "game/AWalkerGrabBeam.h"
#include "game/ANTCharEntity.h"
#include "game/AWalker.h"
#include "game/AWalkerSchedule.h"
#include "game/AEnemy.h"
#include "game/APlayerEntity.h"
#include "game/AShield.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionHitView.h"

extern T2GlobalAllocator g_oGlobalAllocator;
extern TPString8 g_strFlashPickupCommon __asm__("g_strFlashPickupCommon");
extern TPString8 g_strFlashPickupHealth __asm__("g_strFlashPickupHealth");
extern TPString8 g_strFlashPickupMisc __asm__("g_strFlashPickupMisc");
extern TPString8 g_strFlashPickupPower __asm__("g_strFlashPickupPower");
extern TPString8 g_strFlashPickupToken __asm__("g_strFlashPickupToken");
extern AGameplayData *g_pGameplayData __asm__("g_pGameplayData");
extern const TFLOAT lbl_8009AC5C;
extern TPString8 g_strLaserExplosion __asm__("g_strLaserExplosion");
extern TPString8 g_strPlanktonLaserBubbles __asm__("g_strPlanktonLaserBubbles");
extern TPString8 g_strPlanktonLaserExplosion __asm__("g_strPlanktonLaserExplosion");
extern TPString8 g_strPlanktonLaserFlash __asm__("g_strPlanktonLaserFlash");
extern TPString8 g_strPlanktonLaserGround __asm__("g_strPlanktonLaserGround");
extern TPString8 g_strSelection __asm__("g_strSelection");
extern AModelManager *g_pModelManager __asm__("g_pModelManager");
void SetMaterialFlag8(AModelInstance *a_pModel) __asm__("SetMaterialFlag8__14AModelInstance");
extern const TFLOAT g_fTwoPi;
extern const TFLOAT g_fPi;
TFLOAT Unk7F311380(TFLOAT a_fValue) __asm__("fn_7F311380");
extern const TFLOAT g_fHalfPi;

static inline TUINT32 MakeColour(TINT a_iR, TINT a_iG, TINT a_iB, TINT a_iA)
{
    return (a_iR << 24) | (a_iG << 16) | (a_iB << 8) | a_iA;
}

AShrinkAimEffect::AShrinkAimEffect()
    : m_pTarget(TNULL)
{
    m_iPhase = 0;
    m_fPhaseTime = -1.0f;
}

void AShrinkAimEffect::Create(const TString8 &a_rName1, const TString8 &a_rName2, const TPString8 &a_rEffectName,
                                  TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3)
{
    m_oEffect.Set(a_rEffectName, a_f1, a_f2);
    m_fFadeDuration = a_f3;
    for (TINT i = 0; i < 3; i++) {
        m_aoModels[i][0] = g_pModelManager->CreateInstance(a_rName1);
        m_aoModels[i][1] = g_pModelManager->CreateInstance(a_rName2);
        for (TINT j = 0; j < 2; j++) {
            m_aoModels[i][j]->SetVisible(0);
            m_aoModels[i][j]->m_iFlags |= 0x10;
            m_aoModels[i][j]->SetBlendModeAlpha();
            m_aoModels[i][j]->SetUVWrap(0, 0);
            m_aoModels[i][j]->SetBoundingSphere(TVector4(0.0f, 0.0f, 0.0f, AGameplayData::ms_pSingleton->m_pWeapons->m_fShrinkRange));
        }
    }
}

AShrinkAimEffect::~AShrinkAimEffect()
{
    for (TINT i = 0; i < 3; i++) {
        for (TINT j = 0; j < 2; j++) {
            AModelInstance *pModel = m_aoModels[i][j];
            if (pModel != TNULL) {
                m_aoModels[i][j] = TNULL;
                g_pModelManager->DestroyInstance(pModel);
            }
        }
    }
}

void AShrinkAimEffect::Fire(const TVector4 &a_rPos, ANTWorldEntity *a_pTarget)
{
    m_pTarget = a_pTarget;
    m_fPhaseTime = 0.25f;
    m_iPhase = 1;
    TVector4 vTarget = a_pTarget->m_vTranslation;
    TFLOAT fHeight = a_rPos.y;
    TMath::Clip(fHeight, vTarget.y - (a_pTarget->GetHalfSize()->y * 2.0f), vTarget.y);
    m_vStart = a_rPos;
    vTarget.y = fHeight;
    TVector4 vDirection = vTarget - a_rPos;
    TFLOAT fLength = vDirection.Magnitude();
    m_iCount = TMath::FloorToInt(fLength * 0.33333334f);
    if (m_iCount == 0)
        m_iCount = 1;
    else if (m_iCount > 3)
        m_iCount = 3;
    vDirection.Multiply(1.0f / fLength);
    TMatrix44 mTransform = TMatrix44::IDENTITY;
    mTransform.LookAtDirection(vDirection, TVector4::VEC_NEGY);
    *(TVector4 *)&mTransform.m_f41 = a_rPos;
    for (TINT i = 0; i < m_iCount; i++) {
        TVector4 vScale(1.0f, 0.0001f, 1.0f, 1.0f);
        for (TINT j = 0; j < 2; j++) {
            m_aoModels[i][j]->SetScale(vScale);
            m_aoModels[i][j]->SetBillboardUp(vDirection);
            m_aoModels[i][j]->SetMatrix(mTransform);
            m_aoModels[i][j]->SetVisible(1);
            m_aoModels[i][j]->SetOpacity(0.0f);
        }
    }
}

void AShrinkAimEffect::Update(const TVector4 &a_rPos, TFLOAT a_fDeltaTime)
{
    if (m_iPhase == 0)
        return;
    m_fPhaseTime -= a_fDeltaTime;
    switch (m_iPhase) {
    case 1:
        if (m_fPhaseTime <= 0.0f) {
            m_iPhase = 2;
            m_fPhaseTime = m_fFadeDuration;
            TVector4 vTarget = m_pTarget->m_vTranslation;
            TFLOAT fHeight = a_rPos.y;
            TMath::Clip(fHeight, vTarget.y - m_pTarget->GetHalfSize()->y * 2.0f, vTarget.y);
            vTarget.y = fHeight;
            TVector4 vDirection = vTarget - a_rPos;
            TFLOAT fLength = vDirection.Magnitude();
            vDirection.Multiply(1.0f / fLength);
            TVector4 vPosition;
            if (m_pTarget->m_pCollision->CollideRay(a_rPos, vDirection, fLength, 2) == 1) {
                vPosition = a_rPos + vDirection * fLength;
            } else {
                vPosition = vTarget;
            }
            vDirection.Set(-vDirection.x, -vDirection.y, -vDirection.z, vDirection.w);
            m_oEffect.Init(vPosition, vDirection, 0);
        }
        break;
    case 2:
        if (m_fPhaseTime <= 0.0f) {
            m_iPhase = 3;
            m_fPhaseTime = 0.25f;
            m_oEffect.Stop();
        }
        break;
    default:
        if (m_fPhaseTime <= 0.0f) {
            m_iPhase = 0;
            for (TINT i = 0; i < 3; i++) {
                m_aoModels[i][0]->SetVisible(0);
                m_aoModels[i][1]->SetVisible(0);
            }
            return;
        }
        break;
    }

    StretchModels(a_rPos, a_fDeltaTime);
    switch (m_iPhase) {
    case 1: {
        TFLOAT fFade = 1.0f - m_fPhaseTime * 4.0f;
        for (TINT i = 0; i < m_iCount; i++) {
            m_aoModels[i][0]->SetOpacity(fFade);
            m_aoModels[i][1]->SetOpacity(fFade);
        }
        break;
    }
    case 2:
        m_oEffect.Update(a_fDeltaTime);
        break;
    default: {
        TFLOAT fFade = m_fPhaseTime * 4.0f;
        for (TINT i = 0; i < m_iCount; i++) {
            m_aoModels[i][0]->SetOpacity(fFade);
            m_aoModels[i][1]->SetOpacity(fFade);
        }
        break;
    }
    }
}

// The two stretch weights (.sdata2: a file-level table; a function-local
// one would also leave its initialiser in .rodata).
static const TFLOAT s_afUnk7F1DDAA8Weights[2] = {0.5f, 1.0f};

void AShrinkAimEffect::StretchModels(const TVector4 &a_rPos, TFLOAT a_fDeltaTime)
{
    TVector4 vTarget = m_pTarget->m_vTranslation;
    TFLOAT fHeight = a_rPos.y;
    TMath::Clip(fHeight, vTarget.y - (m_pTarget->GetHalfSize()->y * 2.0f), vTarget.y);
    vTarget.y = fHeight;
    TVector4 vDirection = vTarget - a_rPos;
    TFLOAT fLength = vDirection.Magnitude();
    vDirection.Normalise();
    TFLOAT fStretch = fLength / (TFLOAT)m_iCount * 0.33333334f;
    for (TINT i = 0; i < 2; i++) {
        m_aoValues[i].Set(s_afUnk7F1DDAA8Weights[i] / fStretch, 0.0f);
        m_aoValues[i].Update(a_fDeltaTime);
    }
    for (TINT i = 0; i < m_iCount; i++) {
        TFLOAT fMin = 0.0001f;
        TVector4 vScale(1.0f, TMath::Max(fMin, fStretch), 1.0f, 1.0f);
        TVector4 vPosition;
        vPosition.Lerp4(a_rPos, vTarget, (TFLOAT)i / (TFLOAT)m_iCount);
        ALinearPair *pValue = m_aoValues;
        for (TINT j = 0; j < 2; j++) {
            m_aoModels[i][j]->SetScale(vScale);
            m_aoModels[i][j]->SetBillboardUp(vDirection);
            m_aoModels[i][j]->SetPosition(vPosition);
            m_aoModels[i][j]->SetFXMeshValues(pValue->m_fValue1, 0, pValue->m_fValue2, 0);
            pValue++;
        }
    }
}

void AShrinkAimEffect::UpdateBillboards()
{
    for (TINT i = 0; i < m_iCount; i++) {
        for (TINT j = 0; j < 2; j++)
            m_aoModels[i][j]->UpdateBillboard();
    }
}

// The original's last function constant, -1.0f, is read by no code: a
// constant of a function the linker removed (TSTRIPPED). This stand-in gives it.
static TSTRIPPED TFLOAT Unk7F1DDAA8_StrippedConstant()
{
    return -1.0f;
}
