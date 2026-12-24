// Unit 0x7F1DB0E0-0x7F1DB2C4: APulsingTwinEffect, the pulsing particle effect (include/game/AShadowManager.h).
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

APulsingTwinEffect::APulsingTwinEffect(const TPString8 &a_rName, TFLOAT a_fMin, TFLOAT a_fMax, TFLOAT a_fPeriod)
    : ATwinEffect(a_fMin, a_fMax, a_rName)
{
    m_fPeriod = a_fPeriod * 0.5f;
    m_fPhase = a_fPeriod * 0.25f;
}

void APulsingTwinEffect::Init(const TVector4 &a_rPosition, const TVector4 &a_rDirection)
{
    ATwinEffect::Init(a_rPosition, a_rDirection, 0);
    m_fPhase = m_fPeriod * 0.5f;
}

void APulsingTwinEffect::Update(TFLOAT a_fDeltaTime)
{
    m_fPhase += a_fDeltaTime;
    while (2.0f * m_fPeriod <= m_fPhase) {
        m_fPhase -= 2.0f * m_fPeriod;
    }
    TFLOAT fScale;
    if (m_fPeriod >= m_fPhase)
        fScale = (m_fMax - m_fMin) * (m_fPhase / m_fPeriod) + m_fMin;
    else
        fScale = (m_fMax - m_fMin) * (1.0f - (m_fPhase / m_fPeriod - 1.0f)) + m_fMin;
    m_pParticle->m_fUnk5C = fScale;
}
