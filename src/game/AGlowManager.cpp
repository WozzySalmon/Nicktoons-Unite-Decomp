// Unit 0x7F1D9754-0x7F1D9EBC: AGlowManager, the glow and ring manager (lbl_80195D48) (include/game/AShadowManager.h).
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

extern T2GlobalAllocator g_oGlobalAllocator;
extern TPString8 g_strFlashPickupCommon __asm__("g_strFlashPickupCommon");
extern TPString8 g_strFlashPickupHealth __asm__("g_strFlashPickupHealth");
extern TPString8 g_strFlashPickupMisc __asm__("g_strFlashPickupMisc");
extern TPString8 g_strFlashPickupPower __asm__("g_strFlashPickupPower");
extern TPString8 g_strFlashPickupToken __asm__("g_strFlashPickupToken");
extern AGameplayData *g_pGameplayData __asm__("g_pGameplayData");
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

AGlowManager::AGlowManager()
    : m_pEmitter(TNULL)
{
    for (TINT i = 4; i > 0; i--)
        m_apEmitters[i - 1] = TNULL;
}

void AGlowManager::StartGlow(TINT a_iKey)
{
    APhaseGlow *pGlow = FindGlow(a_iKey);
    if (pGlow == TNULL) {
        pGlow = FindFreeGlow();
        if (pGlow != TNULL)
            pGlow->Start(a_iKey);
    } else {
        pGlow->Restart();
    }
}

void AGlowManager::StartStunRing(TINT a_iKey)
{
    StartRing(a_iKey, 2, 0);
}

void AGlowManager::StartRing(TINT a_iKey, TINT a_iRow, TINT a_bUnk)
{
    ARingEffect *pRing = FindRing(a_iKey, a_iRow);
    if (pRing == TNULL) {
        pRing = FindFreeRing(a_iRow);
        if (pRing != TNULL) {
            if (m_apEmitters[a_iRow] == TNULL) {
                TPString8 aNames[4] = {g_strFlashPickupPower, g_strFlashPickupHealth, g_strFlashPickupToken, g_strFlashPickupMisc};
                AParticleSystemGeneric *pSystem = AParticleManager::ms_pSingleton->StartEffect(
                    aNames[a_iRow], TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
                if (pSystem != TNULL)
                    m_apEmitters[a_iRow] = pSystem->GetEmitter(aNames[a_iRow]);
            }
            if (m_pEmitter == TNULL) {
                AParticleSystemGeneric *pSystem = AParticleManager::ms_pSingleton->StartEffect(
                    g_strFlashPickupCommon, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
                if (pSystem != TNULL)
                    m_pEmitter = pSystem->GetEmitter(g_strFlashPickupCommon);
            }
            if (m_apEmitters[a_iRow] != TNULL && m_pEmitter != TNULL) {
                AParticle *pUnk1;
                AParticle *pUnk2;
                AParticle *pUnk3;
                pUnk1 = m_pEmitter->EmitOne();
                pUnk2 = m_apEmitters[a_iRow]->EmitOne();
                pUnk3 = m_apEmitters[a_iRow]->EmitOne();
                if (pUnk1 == TNULL || pUnk2 == TNULL || pUnk3 == TNULL) {
                    if (pUnk1 != TNULL)
                        pUnk1->Reset();
                    if (pUnk2 != TNULL)
                        pUnk2->Reset();
                    if (pUnk3 != TNULL)
                        pUnk3->Reset();
                } else {
                    pRing->Start(a_iKey, pUnk1, pUnk2, pUnk3,
                                       a_bUnk != 0 ? g_pGameplayData->m_pEffects->m_fGlowRingScale : 1.0f);
                }
            }
        }
    } else {
        pRing->Restart();
    }
}

void AGlowManager::Update(TFLOAT a_fDeltaTime)
{
    for (TINT i = 0; i < 6; i++)
        m_aGlows[i].Update(a_fDeltaTime);
    for (TINT i = 0; i < 4; i++) {
        TBOOL bActive = TFALSE;
        for (TINT j = 0; j < 4; j++) {
            if (m_aRings[i][j].Update(a_fDeltaTime))
                bActive = TTRUE;
        }
        if (!bActive && m_apEmitters[i] != TNULL) {
            m_apEmitters[i]->m_pData->m_pSystem->Kill();
            m_apEmitters[i] = TNULL;
        }
    }
    if (m_pEmitter != TNULL) {
        TBOOL bInUse = TFALSE;
        for (TINT j = 0; j < 4; j++) {
            if (m_apEmitters[j] != TNULL) {
                bInUse = TTRUE;
                break;
            }
        }
        if (!bInUse) {
            m_pEmitter->m_pData->m_pSystem->Kill();
            m_pEmitter = TNULL;
        }
    }
}

void AGlowManager::UpdateBillboards()
{
    for (TINT i = 0; i < 6; i++)
        m_aGlows[i].UpdateBillboards();
    for (TINT i = 0; i < 4; i++) {
        for (TINT j = 0; j < 4; j++)
            m_aRings[i][j].FollowEntity();
    }
}

APhaseGlow *AGlowManager::FindFreeGlow()
{
    APhaseGlow *pGlow = m_aGlows;
    for (TINT i = 0; i < 6; i++, pGlow++) {
        if (pGlow->m_fTimer <= 0.0f)
            return pGlow;
    }
    return TNULL;
}

ARingEffect *AGlowManager::FindFreeRing(TINT a_iRow)
{
    for (TINT i = 0; i < 4; i++) {
        if (m_aRings[a_iRow][i].GetTimer() <= 0.0f)
            return &m_aRings[a_iRow][i];
    }
    return TNULL;
}

APhaseGlow *AGlowManager::FindGlow(TINT a_iKey)
{
    APhaseGlow *pGlow = m_aGlows;
    for (TINT i = 0; i < 6; i++, pGlow++) {
        if (pGlow->m_fTimer > 0.0f && a_iKey == pGlow->m_iKey)
            return pGlow;
    }
    return TNULL;
}

ARingEffect *AGlowManager::FindRing(TINT a_iKey, TINT a_iRow)
{
    for (TINT i = 0; i < 4; i++) {
        if (m_aRings[a_iRow][i].m_fTimer > 0.0f && a_iKey == m_aRings[a_iRow][i].m_iKey)
            return &m_aRings[a_iRow][i];
    }
    return TNULL;
}

AGlowManager::~AGlowManager() {}

// Stand-in for the constant of a function stripped from the retail build.
static TSTRIPPED TFLOAT Unk7F1D9754_StrippedMinusOne() { return -1.0f; }
