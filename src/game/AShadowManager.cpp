// Unit 0x7F1D9410-0x7F1D9754: AShadowManager, the list of AEntityShadow effects (include/game/AShadowManager.h).
// Split from the old game/AShadowManager.cpp, which held this file and its
// neighbours: each had its own "bad_alloc" in .rodata.
#include <new>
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

// Defined after Clear, where the original has it.
template <>
void T2DynamicVector<AEntityShadow>::PushBack(const AEntityShadow &a_rEntry);

AShadowManager::AShadowManager()
    : m_oList(&g_oGlobalAllocator, 0x200, 0x200)
{
    Clear();
}

void AShadowManager::AddShadow(void *a_pOwner, TFLOAT a_fUnk)
{
    T2DynamicVector<AEntityShadow> *pList = &m_oList;
    AEntityShadow oElement(a_pOwner, a_fUnk);
    pList->PushBack(oElement);
}

void AShadowManager::Update()
{
    T2DynamicVector<AEntityShadow>::Iterator it = m_oList.Begin();
    while (it != m_oList.End()) {
        it.Get()->Update();
        ++it;
    }
}

void AShadowManager::Clear()
{
    m_oList.Clear();
    AEntityShadow::ClearSharedModel();
}

// The list's Clear is chosen in game/ABob.cpp's object (0x7F08FDEC); its
// destructor and vtable are this unit's.
template <>
void T2DynamicVector<AEntityShadow>::PushBack(const AEntityShadow &a_rEntry)
{
    Grow(1, sizeof(AEntityShadow));
    AEntityShadow *pEntry = (AEntityShadow *)(m_iNumElements * sizeof(AEntityShadow) + (TUINT)m_poElements);
    if (pEntry != TNULL)
        new (pEntry) AEntityShadow(a_rEntry);
    m_iNumElements++;
}

template T2DynamicVector<AEntityShadow>::Iterator T2DynamicVector<AEntityShadow>::Begin();

template T2DynamicVector<AEntityShadow>::Iterator T2DynamicVector<AEntityShadow>::End();

// Inline, so GCC writes it (and the class's vtable) at the end of the unit,
// after the template instances, as in the original.
inline AShadowManager::~AShadowManager()
{
}
