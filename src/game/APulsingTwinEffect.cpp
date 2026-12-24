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
    m_pParticle->m_fSize = fScale;
}
