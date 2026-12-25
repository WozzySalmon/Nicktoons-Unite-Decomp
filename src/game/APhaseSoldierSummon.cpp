// Unit 0x7F1E715C-0x7F1E7DC8: APhaseSoldierSummon
// (include/game/APhaseSoldierSummon.h).

#include <new>
#include "toshi/TRenderName.h"
#include "game/APhaseSoldierSummon.h"
#include "game/AAnimatableObject.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AModelInstance.h"
#include "game/AModelManager.h"
#include "game/AEnemy.h"
#include "game/ANamedAnimationSet.h"
#include "game/ATimmyWeapon.h"
#include "game/AParticle.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AGameplayData.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TMatrix44.h"
#include "toshi/TString8.h"
#include "toshi/TTextureFactory.h"

extern TPString8 g_strFxPhasesoldiercharge __asm__("g_strFxPhasesoldiercharge");
extern TPString8 g_strAnimLoop __asm__("g_strAnimLoop");
extern TPString8 g_strDropglowMegahealth __asm__("g_strDropglowMegahealth");
extern TPString8 g_strPhaseSoldierSummon __asm__("g_strPhaseSoldierSummon");
extern TPString8 g_strPhaseSoldierSummonChargeup __asm__("g_strPhaseSoldierSummonChargeup");
extern T2GlobalAllocator g_oGlobalAllocator;

TDEFINE_CLASS_NORUNTIME(APhaseSoldierSummon, ANTWorldEntityAnimated, 0x10000, 1);

APhaseSoldierSummon::APhaseSoldierSummon(ANTWorldEntity *a_pOwner)
    : ANTWorldEntityAnimated(g_strFxPhasesoldiercharge), m_iPhase(0), m_fTime(0.0f), m_pSoldier(a_pOwner),
      m_oGroundParticle(AGameplayData::ms_pSingleton->m_pEffects->m_fPhaseRingSize, TVector4(1.0f, 0.0f, 0.804f, 1.0f), 0.0f),
      m_pEffect1(TNULL), m_pEffect2(TNULL), m_pEffect3(TNULL)
{
    SetMatrix(TMatrix44::IDENTITY);
    TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
    oModel->SetBlendModeByClass();
    oModel->SetFXMaterialFlag(1);
    CreateAnimations();
    m_pModel = AModelManager::ms_pSingleton->CreateInstance(TString8("fx_phasesoldierchargeglow", TNULL));
    m_pModel->SetMatrix(TMatrix44::IDENTITY);
    m_pModel->m_iFlags |= 0x10;
    m_pModel->SetBlendModeAlpha();
    m_pModel->SetFXMaterialFlag(1);
    SetVisible(0);
    SetInHash(0);
}

APhaseSoldierSummon::~APhaseSoldierSummon()
{
    if (m_pModel) {
        AModelInstance *pModel = m_pModel.Get();
        m_pModel = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
    {
        TRef<ANamedAnimationSet> oSet(m_pAnimatable->m_oAnimations.m_pNamedAnimationSet);
        oSet->RemoveAnimation(m_pSummonAnimation);
    }
    if (m_pSummonAnimation)
        delete m_pSummonAnimation;
}

void APhaseSoldierSummon::CreateAnimations()
{
    ANamedAnimationSet *pSet = m_pAnimatable->m_oAnimations.GetNamedAnimationSet();
    m_pSummonAnimation = new ANamedAnimation(&g_oGlobalAllocator);
    ANamedAnimationSettings oVec;
    oVec.m_iUnk10 = 1;
    m_pSummonAnimation->Create(&g_strAnimLoop, m_pAnimatable->GetModelRef()->GetSkeleton(), oVec);
    pSet->AddAnimation(m_pSummonAnimation);
}

void APhaseSoldierSummon::StartSummon()
{
    m_pAnimatable->PlayAnimation(g_strAnimLoop);
    if (m_iPhase == 0) {
        m_iPhase = 1;
        m_fTime = AGameplayData::ms_pSingleton->m_pEffects->m_fPhaseStartTime;
        SetEffectOpacity(0.0f);
        SetVisible(1);
        m_pEffect2 = AParticleManager::ms_pSingleton->StartEffect(g_strPhaseSoldierSummon, TVector4::VEC_ZERO, TVector4::VEC_NEGY, 1);
        m_pEffect1 = AParticleManager::ms_pSingleton->StartEffect(g_strDropglowMegahealth, TVector4::VEC_ZERO, TVector4::VEC_NEGY, 1);
        if (m_pEffect1) {
            AParticle *pParticle = ((AParticleSystemGeneric *)m_pEffect1)->GetEmitter(g_strDropglowMegahealth)->EmitOne();
            m_oGroundParticle.SetParticle(pParticle);
        }
        SetPosition(m_pSoldier->m_vTranslation);
    }
    m_pEffect3 = AParticleManager::ms_pSingleton->StartEffect(g_strPhaseSoldierSummonChargeup, m_vTranslation,
                                                          TVector4::VEC_NEGY, 1);
}

void APhaseSoldierSummon::StopSummon()
{
    if (m_iPhase == 2) {
        m_fTime = AGameplayData::ms_pSingleton->m_pEffects->m_fPhaseEndTime;
    } else if (m_iPhase == 1) {
        AEffectTuning *pInner = AGameplayData::ms_pSingleton->m_pEffects;
        m_fTime = pInner->m_fPhaseEndTime * (1.0f - m_fTime / pInner->m_fPhaseStartTime);
    }
    if (m_iPhase != 3 && m_pEffect3) {
        ((AParticleSystemGeneric *)m_pEffect3)->StopEmitting(0, 1);
        m_pEffect3 = TNULL;
    }
    m_iPhase = 3;
}

void APhaseSoldierSummon::Stop()
{
    m_iPhase = 0;
    SetVisible(0);
    m_pAnimatable->KillAllAnimations();
    m_oGroundParticle.ReleaseParticle();
    if (m_pEffect1) {
        ((AParticleSystemGeneric *)m_pEffect1)->Kill();
        m_pEffect1 = TNULL;
    }
    if (m_pEffect2) {
        ((AParticleSystemGeneric *)m_pEffect2)->StopEmitting(0, 1);
        m_pEffect2 = TNULL;
    }
}

void APhaseSoldierSummon::Tick(TFLOAT a_fDeltaTime)
{
    switch (m_iPhase) {
    case 1: {
        TFLOAT fTime = m_fTime - a_fDeltaTime;
        m_fTime = fTime;
        if (fTime <= 0.0f) {
            m_iPhase = 2;
            SetEffectOpacity(1.0f);
        } else {
            SetEffectOpacity(1.0f - fTime / AGameplayData::ms_pSingleton->m_pEffects->m_fPhaseStartTime);
        }
        break;
    }
    case 3: {
        TFLOAT fTime = m_fTime - a_fDeltaTime;
        m_fTime = fTime;
        if (fTime <= 0.0f) {
            Stop();
        } else {
            SetEffectOpacity(fTime / AGameplayData::ms_pSingleton->m_pEffects->m_fPhaseEndTime);
        }
        break;
    }
    }
    ANTWorldEntityAnimated::Tick(a_fDeltaTime);
    m_oGroundParticle.Spin(a_fDeltaTime);
}

void APhaseSoldierSummon::SetPosition(const TVector4 &a_rcPosition)
{
    ANTWorldEntityAnimated::SetPosition(a_rcPosition);
    m_pModel->SetPosition(a_rcPosition);
    if (m_pEffect2)
        ((AParticle *)m_pEffect2)->m_vVelocity = a_rcPosition;
    if (m_pEffect3)
        ((AParticle *)m_pEffect3)->m_vVelocity = a_rcPosition;
    m_oGroundParticle.PlaceOnFloor(a_rcPosition);
}

void APhaseSoldierSummon::PreRenderUpdate()
{
    ANTWorldEntityAnimated::PreRenderUpdate();
    m_pModel->UpdateBillboard();
}

void APhaseSoldierSummon::SetVisible(TINT a_iUnk)
{
    ANTWorldEntityAnimated::SetVisible(a_iUnk);
    m_pModel->SetVisible(a_iUnk);
}

void APhaseSoldierSummon::SetEffectOpacity(TFLOAT a_fUnk)
{
    {
        TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
        oModel->SetOpacity(a_fUnk);
    }
    m_pModel->SetOpacity(a_fUnk);
    m_oGroundParticle.SetAlpha(a_fUnk);
}

