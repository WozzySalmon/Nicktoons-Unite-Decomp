// Unit 0x7F1E715C-0x7F1E7DC8: APhaseSoldierSummon
// (include/game/APhaseSoldierSummon.h).

#include <new>
#include "game/APhaseSoldierSummon.h"
#include "game/AAnimatableObject.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AModelInstance.h"
#include "game/TUnk7F05EF50.h"
#include "game/AEnemy.h"
#include "game/ANamedAnimationSet.h"
#include "game/ATimmyWeapon.h"
#include "game/AParticle.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/ACameraCollisionEdge.h"
#include "game/TUnk8019599C.h"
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
      m_oUnk170(TVector4(1.0f, 0.0f, 0.804f, 1.0f), TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk180, 0.0f),
      m_pUnk1E0(TNULL), m_pUnk1E4(TNULL), m_pUnk1E8(TNULL)
{
    Unk7F083FF4(TMatrix44::IDENTITY);
    TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
    oModel->Unk7F05CBEC();
    oModel->Unk7F05CD80(1);
    Unk7F1E75A8();
    m_refUnk15C = TUnk7F05EF50::ms_pSingleton->Unk7F05F25C(TString8("fx_phasesoldierchargeglow", TNULL));
    m_refUnk15C->Unk7F05BBDC(TMatrix44::IDENTITY);
    m_refUnk15C->m_uiUnk14 |= 0x10;
    m_refUnk15C->Unk7F05C808();
    m_refUnk15C->Unk7F05CD80(1);
    Unk7F08461C(0);
    Unk7F0823C4(0);
}

APhaseSoldierSummon::~APhaseSoldierSummon()
{
    AModelInstance *pModel = m_refUnk15C.Get();
    m_refUnk15C = TNULL;
    TUnk7F05EF50::ms_pSingleton->Unk7F05F410(pModel);
    {
        TRef<ANamedAnimationSet> oSet(m_pAnimD0->m_oUnk18.m_pNamedAnimationSet);
        oSet->Unk7F023B6C(m_pUnk160);
    }
    if (m_pUnk160)
        m_pUnk160->~TUnk7F022F6C();
    m_refUnk15C = TNULL;
    this->ANTWorldEntityAnimated::~ANTWorldEntityAnimated();
}

void APhaseSoldierSummon::Unk7F1E75A8()
{
    ANamedAnimationSet *pSet;
    {
        TRef<ANamedAnimationSet> oSet(m_pAnimD0->m_oUnk18.m_pNamedAnimationSet);
        if (oSet)
            oSet->Unk7F023B6C(m_pUnk160);
        pSet = oSet.Get();
    }
    m_pUnk160 = new TUnk7F022F6C(&lbl_80197624);
    TUnk7F023748 oVec;
    oVec.Initialise();
    oVec.m_iUnk10 = 1;
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        m_pUnk160->Unk7F02322C(&lbl_80196E60, oModel->Unk7F05BBAC(), oVec);
    }
    pSet->Unk7F023B34(m_pUnk160);
}

void APhaseSoldierSummon::Unk81()
{
    m_pAnimD0->PlayAnimation(lbl_80196E60);
    if (m_iUnk150 == 0) {
        m_iUnk150 = 1;
        m_fUnk154 = TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk184;
        Unk7F1E7BB8(0.0f);
        Unk7F08461C(1);
        m_pUnk1E4 = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80197154, TVector4::VEC_ZERO, TVector4::VEC_NEGY, 1);
        m_pUnk1E0 = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196F40, TVector4::VEC_ZERO, TVector4::VEC_NEGY, 1);
        if (m_pUnk1E0) {
            AParticleEmitter *pEffect = ((AParticleSystemGeneric *)m_pUnk1E0)->Unk7F22CE88(lbl_80196F40);
            m_oUnk170.Unk7F1E8F50(pEffect->Unk7F233D80());
        }
        Unk7F084118(m_pUnk158->m_vRotation);
    }
    m_pUnk1E8 = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80197158, m_vTranslation,
                                                          TVector4::VEC_NEGY, 1);
}

void APhaseSoldierSummon::Unk82()
{
    TUnk8019599CInner *pInner = TUnk8019599C::ms_pSingleton->m_pUnk34;
    if (m_iUnk150 == 2) {
        m_fUnk154 = pInner->m_fUnk188;
    } else if (m_iUnk150 == 1) {
        m_fUnk154 = pInner->m_fUnk188 * (1.0f - m_fUnk154 / pInner->m_fUnk184);
    }
    if (m_iUnk150 != 3 && m_pUnk1E8) {
        ((AParticleSystemGeneric *)m_pUnk1E8)->Unk7F22CF48(0, 1);
        m_pUnk1E8 = TNULL;
    }
    m_iUnk150 = 3;
}

void APhaseSoldierSummon::Unk7F1E7910()
{
    m_iUnk150 = 0;
    Unk7F08461C(0);
    m_pAnimD0->Unk7F0210AC();
    m_oUnk170.Unk7F1E8FDC();
    if (m_pUnk1E0) {
        ((AParticleSystemGeneric *)m_pUnk1E0)->Unk7F22CF78();
        m_pUnk1E0 = TNULL;
    }
    if (m_pUnk1E4) {
        ((AParticleSystemGeneric *)m_pUnk1E4)->Unk7F22CF48(0, 1);
        m_pUnk1E4 = TNULL;
    }
}

void APhaseSoldierSummon::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    TUnk8019599CInner *pInner = TUnk8019599C::ms_pSingleton->m_pUnk34;
    switch (m_iUnk150) {
    case 1: {
        TFLOAT fTime = m_fUnk154 - a_fDeltaTime;
        m_fUnk154 = fTime;
        if (!(fTime > 0.0f)) {
            m_iUnk150 = 2;
            Unk7F1E7BB8(1.0f);
        } else {
            Unk7F1E7BB8(1.0f - fTime / pInner->m_fUnk184);
        }
        break;
    }
    case 3: {
        TFLOAT fTime = m_fUnk154 - a_fDeltaTime;
        m_fUnk154 = fTime;
        if (!(fTime > 0.0f)) {
            Unk7F1E7910();
        } else {
            Unk7F1E7BB8(fTime / pInner->m_fUnk188);
        }
        break;
    }
    }
    ANTWorldEntityAnimated::Unk7F082B5C(a_fDeltaTime);
    m_oUnk170.Unk7F1E9014(a_fDeltaTime);
}

void APhaseSoldierSummon::Unk7F084118(const TVector4 &a_rcPosition)
{
    ANTWorldEntityAnimated::Unk7F084118(a_rcPosition);
    m_refUnk15C->Unk7F05BEC0(a_rcPosition);
    if (m_pUnk1E4)
        ((AParticle *)m_pUnk1E4)->m_vUnk20 = a_rcPosition;
    if (m_pUnk1E8)
        ((AParticle *)m_pUnk1E8)->m_vUnk20 = a_rcPosition;
    m_oUnk170.Unk7F1E90B8(a_rcPosition);
}

void APhaseSoldierSummon::Unk7F083C50()
{
    ANTWorldEntityAnimated::Unk7F083C50();
    m_refUnk15C->Unk7F05D8B4();
}

void APhaseSoldierSummon::Unk7F08461C(TINT a_iUnk)
{
    ANTWorldEntityAnimated::Unk7F08461C(a_iUnk);
    m_refUnk15C->Unk7F05C010(a_iUnk);
}

void APhaseSoldierSummon::Unk7F1E7BB8(TFLOAT a_fUnk)
{
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        oModel->Unk7F05C5A0(a_fUnk);
    }
    m_refUnk15C->Unk7F05C5A0(a_fUnk);
    m_oUnk170.Unk7F1E9388(a_fUnk);
}

