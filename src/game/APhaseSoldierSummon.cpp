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

extern TPString8 lbl_8019701C __asm__("lbl_8019701C");
extern TPString8 lbl_80196E60 __asm__("lbl_80196E60");
extern TPString8 lbl_80196F40 __asm__("lbl_80196F40");
extern TPString8 lbl_80197154 __asm__("lbl_80197154");
extern TPString8 lbl_80197158 __asm__("lbl_80197158");
extern T2GlobalAllocator lbl_80197624;

TDEFINE_CLASS_NORUNTIME(APhaseSoldierSummon, ANTWorldEntityAnimated, 0x10000, 1);

APhaseSoldierSummon::APhaseSoldierSummon(ANTWorldEntity *a_pOwner)
    : ANTWorldEntityAnimated(lbl_8019701C), m_iUnk150(0), m_fUnk154(0.0f), m_pUnk158(a_pOwner),
      m_oUnk170(AGameplayData::ms_pSingleton->m_pUnk34->m_fUnk180, TVector4(1.0f, 0.0f, 0.804f, 1.0f), 0.0f),
      m_pUnk1E0(TNULL), m_pUnk1E4(TNULL), m_pUnk1E8(TNULL)
{
    SetMatrix(TMatrix44::IDENTITY);
    TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
    oModel->SetBlendModeByClass();
    oModel->SetFXMaterialFlag(1);
    CreateAnimations();
    m_refUnk15C = AModelManager::ms_pSingleton->CreateInstance(TString8("fx_phasesoldierchargeglow", TNULL));
    m_refUnk15C->SetMatrix(TMatrix44::IDENTITY);
    m_refUnk15C->m_uiUnk14 |= 0x10;
    m_refUnk15C->SetBlendModeAlpha();
    m_refUnk15C->SetFXMaterialFlag(1);
    SetVisible(0);
    SetInHash(0);
}

APhaseSoldierSummon::~APhaseSoldierSummon()
{
    if (m_refUnk15C) {
        AModelInstance *pModel = m_refUnk15C.Get();
        m_refUnk15C = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
    {
        TRef<ANamedAnimationSet> oSet(m_pAnimD0->m_oUnk18.m_pNamedAnimationSet);
        oSet->RemoveAnimation(m_pUnk160);
    }
    if (m_pUnk160)
        delete m_pUnk160;
}

void APhaseSoldierSummon::CreateAnimations()
{
    ANamedAnimationSet *pSet = m_pAnimD0->m_oUnk18.GetNamedAnimationSet();
    m_pUnk160 = new ANamedAnimation(&lbl_80197624);
    ANamedAnimationSettings oVec;
    oVec.m_iUnk10 = 1;
    m_pUnk160->Create(&lbl_80196E60, m_pAnimD0->GetModelRef()->GetSkeleton(), oVec);
    pSet->AddAnimation(m_pUnk160);
}

void APhaseSoldierSummon::StartSummon()
{
    m_pAnimD0->PlayAnimation(lbl_80196E60);
    if (m_iUnk150 == 0) {
        m_iUnk150 = 1;
        m_fUnk154 = AGameplayData::ms_pSingleton->m_pUnk34->m_fUnk184;
        SetEffectOpacity(0.0f);
        SetVisible(1);
        m_pUnk1E4 = AParticleManager::ms_pSingleton->StartEffect(lbl_80197154, TVector4::VEC_ZERO, TVector4::VEC_NEGY, 1);
        m_pUnk1E0 = AParticleManager::ms_pSingleton->StartEffect(lbl_80196F40, TVector4::VEC_ZERO, TVector4::VEC_NEGY, 1);
        if (m_pUnk1E0) {
            AParticle *pParticle = ((AParticleSystemGeneric *)m_pUnk1E0)->GetEmitter(lbl_80196F40)->EmitOne();
            m_oUnk170.SetParticle(pParticle);
        }
        SetPosition(m_pUnk158->m_vTranslation);
    }
    m_pUnk1E8 = AParticleManager::ms_pSingleton->StartEffect(lbl_80197158, m_vTranslation,
                                                          TVector4::VEC_NEGY, 1);
}

void APhaseSoldierSummon::StopSummon()
{
    if (m_iUnk150 == 2) {
        m_fUnk154 = AGameplayData::ms_pSingleton->m_pUnk34->m_fUnk188;
    } else if (m_iUnk150 == 1) {
        APlayerData *pInner = AGameplayData::ms_pSingleton->m_pUnk34;
        m_fUnk154 = pInner->m_fUnk188 * (1.0f - m_fUnk154 / pInner->m_fUnk184);
    }
    if (m_iUnk150 != 3 && m_pUnk1E8) {
        ((AParticleSystemGeneric *)m_pUnk1E8)->StopEmitting(0, 1);
        m_pUnk1E8 = TNULL;
    }
    m_iUnk150 = 3;
}

void APhaseSoldierSummon::Stop()
{
    m_iUnk150 = 0;
    SetVisible(0);
    m_pAnimD0->KillAllAnimations();
    m_oUnk170.ReleaseParticle();
    if (m_pUnk1E0) {
        ((AParticleSystemGeneric *)m_pUnk1E0)->Kill();
        m_pUnk1E0 = TNULL;
    }
    if (m_pUnk1E4) {
        ((AParticleSystemGeneric *)m_pUnk1E4)->StopEmitting(0, 1);
        m_pUnk1E4 = TNULL;
    }
}

void APhaseSoldierSummon::Tick(TFLOAT a_fDeltaTime)
{
    switch (m_iUnk150) {
    case 1: {
        TFLOAT fTime = m_fUnk154 - a_fDeltaTime;
        m_fUnk154 = fTime;
        if (fTime <= 0.0f) {
            m_iUnk150 = 2;
            SetEffectOpacity(1.0f);
        } else {
            SetEffectOpacity(1.0f - fTime / AGameplayData::ms_pSingleton->m_pUnk34->m_fUnk184);
        }
        break;
    }
    case 3: {
        TFLOAT fTime = m_fUnk154 - a_fDeltaTime;
        m_fUnk154 = fTime;
        if (fTime <= 0.0f) {
            Stop();
        } else {
            SetEffectOpacity(fTime / AGameplayData::ms_pSingleton->m_pUnk34->m_fUnk188);
        }
        break;
    }
    }
    ANTWorldEntityAnimated::Tick(a_fDeltaTime);
    m_oUnk170.Spin(a_fDeltaTime);
}

void APhaseSoldierSummon::SetPosition(const TVector4 &a_rcPosition)
{
    ANTWorldEntityAnimated::SetPosition(a_rcPosition);
    m_refUnk15C->SetPosition(a_rcPosition);
    if (m_pUnk1E4)
        ((AParticle *)m_pUnk1E4)->m_vUnk20 = a_rcPosition;
    if (m_pUnk1E8)
        ((AParticle *)m_pUnk1E8)->m_vUnk20 = a_rcPosition;
    m_oUnk170.PlaceOnFloor(a_rcPosition);
}

void APhaseSoldierSummon::PreRenderUpdate()
{
    ANTWorldEntityAnimated::PreRenderUpdate();
    m_refUnk15C->UpdateBillboard();
}

void APhaseSoldierSummon::SetVisible(TINT a_iUnk)
{
    ANTWorldEntityAnimated::SetVisible(a_iUnk);
    m_refUnk15C->SetVisible(a_iUnk);
}

void APhaseSoldierSummon::SetEffectOpacity(TFLOAT a_fUnk)
{
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        oModel->SetOpacity(a_fUnk);
    }
    m_refUnk15C->SetOpacity(a_fUnk);
    m_oUnk170.SetAlpha(a_fUnk);
}

