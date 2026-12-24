// Unit 0x7F1DAB10-0x7F1DB0E0: ATwinEffect, the base of the 0x24-byte particle effects (include/game/AShadowManager.h).
// Split from the old game/AShadowManager.cpp, which held this file and its
// neighbours: each had its own "bad_alloc" in .rodata.
#include <new>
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

extern T2GlobalAllocator lbl_80197624;
extern TPString8 lbl_80196FAC __asm__("lbl_80196FAC");
extern TPString8 lbl_80196FB0 __asm__("lbl_80196FB0");
extern TPString8 lbl_80196FB4 __asm__("lbl_80196FB4");
extern TPString8 lbl_80196FB8 __asm__("lbl_80196FB8");
extern TPString8 lbl_80196FBC __asm__("lbl_80196FBC");
extern AGameplayData *lbl_8019599C __asm__("lbl_8019599C");
extern const TFLOAT lbl_8009AC5C;
extern TPString8 lbl_80197118 __asm__("lbl_80197118");
extern TPString8 lbl_80197184 __asm__("lbl_80197184");
extern TPString8 lbl_80197188 __asm__("lbl_80197188");
extern TPString8 lbl_8019718C __asm__("lbl_8019718C");
extern TPString8 lbl_80197190 __asm__("lbl_80197190");
extern TPString8 lbl_801971F4 __asm__("lbl_801971F4");
extern AModelManager *lbl_801958A0 __asm__("lbl_801958A0");
void SetMaterialFlag8(AModelInstance *a_pModel) __asm__("SetMaterialFlag8__14AModelInstance");
extern const TFLOAT lbl_801984D0;
extern const TFLOAT lbl_801984C8;
TFLOAT Unk7F311380(TFLOAT a_fValue) __asm__("fn_7F311380");
extern const TFLOAT lbl_801984CC;

static inline TUINT32 MakeColour(TINT a_iR, TINT a_iG, TINT a_iB, TINT a_iA)
{
    return (a_iR << 24) | (a_iG << 16) | (a_iB << 8) | a_iA;
}

ATwinEffect::ATwinEffect(TFLOAT a_fMin, TFLOAT a_fMax, const TPString8 &a_rName)
    : m_fMin(a_fMin)
    , m_fMax(a_fMax)
    , m_pParticle(TNULL)
    , m_pSystem(TNULL)
    , m_pSystem2(TNULL)
    , m_oName1(a_rName)
    , m_oName2(lbl_80197118)
{
}

ATwinEffect::ATwinEffect()
    : m_pParticle(TNULL)
    , m_pSystem(TNULL)
    , m_pSystem2(TNULL)
{
}

void ATwinEffect::Set(const TPString8 &a_rName1, TFLOAT a_fMin, TFLOAT a_fMax)
{
    Set(a_rName1, lbl_80197118, a_fMin, a_fMax);
}

void ATwinEffect::Set(const TPString8 &a_rName1, const TPString8 &a_rName2, TFLOAT a_fMin, TFLOAT a_fMax)
{
    m_fMin = a_fMin;
    m_fMax = a_fMax;
    m_oName1 = a_rName1;
    m_oName2 = a_rName2;
}

void ATwinEffect::SetPosition(const TVector4 &a_rPosition)
{
    if (m_pParticle != TNULL)
        m_pParticle->m_vPosition = a_rPosition;
    if (m_pSystem2 != TNULL)
        m_pSystem2->m_vPosition = a_rPosition;
}

void ATwinEffect::SetDirection(const TVector4 &a_rDirection)
{
    if (m_pSystem2 != TNULL)
        m_pSystem2->m_vDirection = a_rDirection;
}

void ATwinEffect::Init(const TVector4 &a_rPosition, const TVector4 &a_rDirection, TINT a_iMode)
{
    m_pSystem = AParticleManager::ms_pSingleton->StartEffect(m_oName1, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
    if (m_pSystem != TNULL) {
        AParticleEmitter *pEmitter = m_pSystem->GetEmitter(m_oName1);
        if (a_iMode == 1) {
            AParticleEmitterType *pType = pEmitter->m_pData->m_pType;
            m_fMin = pType->m_afSize[0];
            m_fMax = pType->m_afSize[1];
        }
        m_pParticle = pEmitter->EmitOne();
        if (m_pParticle != TNULL) {
            m_pParticle->m_vPosition = a_rPosition;
            TRandom *pRandom = &ARandom::ms_pSingleton->m_oRandom;
            TFLOAT fMin = m_fMin;
            TFLOAT fMax = m_fMax;
            m_pParticle->m_fSize = pRandom->GetFloatMinMax(fMin, fMax);
        }
    }
    m_pSystem2 = AParticleManager::ms_pSingleton->StartEffect(m_oName2, a_rPosition, a_rDirection, TTRUE);
    m_iFlip = 0;
}

void ATwinEffect::Stop()
{
    if (m_pSystem != TNULL) {
        if (m_pParticle != TNULL) {
            m_pParticle->Reset();
            m_pParticle = TNULL;
        }
        m_pSystem->Kill();
        m_pSystem = TNULL;
    }
    if (m_pSystem2 != TNULL) {
        m_pSystem2->StopEmitting(0, 1);
        m_pSystem2 = TNULL;
    }
}

void ATwinEffect::Update(TFLOAT a_fDeltaTime)
{
    if (m_iFlip != 0 && m_pParticle != TNULL) {
        TFLOAT fMin = m_fMin;
        TRandom *pRandom = &ARandom::ms_pSingleton->m_oRandom;
        TFLOAT fMax = m_fMax;
        m_pParticle->m_fSize = pRandom->GetFloatMinMax(fMin, fMax);
    }
    m_iFlip ^= 1;
}

// Stand-in: the 0.0f and -1.0f in the original's .rodata, after Update's
// constants and before the vtable, belong to a function the original linker
// removed.
TSTRIPPED TFLOAT TUnk7F1DAB10UnkStripped(TBOOL a_bUnk)
{
    return a_bUnk ? 0.0f : -1.0f;
}
