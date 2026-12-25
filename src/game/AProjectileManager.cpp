#include <new>
#include "toshi/TRenderName.h"
#include "game/AProjectileManager.h"
#include "game/AProjectileAirBlast.h"
#include "game/AProjectileAirBlastGrenade.h"
#include "game/AProjectileAirBlastVortex.h"
#include "game/AProjectileCleft.h"
#include "game/AProjectileCrockerPowerDrain.h"
#include "game/AProjectileCrockerSeekerMissile.h"
#include "game/AProjectileCrockerSpawnGrunt.h"
#include "game/AProjectileCrockerToyBlast.h"
#include "game/AProjectileDebris.h"
#include "game/AProjectileDoodleBob.h"
#include "game/AProjectileDoomsdayLaser.h"
#include "game/AProjectileDrip.h"
#include "game/AProjectileFlare.h"
#include "game/AProjectileFlareFalling.h"
#include "game/AProjectileFleabotBomb.h"
#include "game/AProjectileFleabotBossBomb.h"
#include "game/AProjectileFreezeRay.h"
#include "game/AProjectileFreezeRayCharged.h"
#include "game/AProjectileGhostFist.h"
#include "game/AProjectileGhostRageVortex.h"
#include "game/AProjectileGhostWail.h"
#include "game/AProjectileGruntBomb.h"
#include "game/AProjectilePlanktonPulseGrenade.h"
#include "game/AProjectilePocketPoofer.h"
#include "game/AProjectilePopperMine.h"
#include "game/AProjectileRemedy.h"
#include "game/AProjectileVlad.h"
#include "game/AProjectileVladFastAttackMissile.h"
#include "game/AProjectileWaterBomb.h"
#include "game/AProjectileWaterCannon.h"
#include "game/AProjectileWaterSpray.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TMemory.h"

extern T2GlobalAllocator g_oGlobalAllocator;

// Stand-in for code the original's linker removed: its -1.0f stays in the
// unit's .rodata, after TRenderName.h's two strings.
static TFLOAT UnkStrippedMinusOne() TSTRIPPED;

AProjectileManager::AProjectileManager(const TINT *a_piCounts)
    : m_oFinished(&g_oGlobalAllocator, 32, 32)
{
    for (TINT i = 0; i < NUM_TYPES; i++)
        AddProjectiles(i, a_piCounts[i]);
}

AProjectileManager::~AProjectileManager()
{
    AProjectile *pProjectile;
    T2DList<AProjectile>::Iterator it = m_oActive.Begin();
    T2DList<AProjectile>::Iterator itEnd = m_oActive.End();
    while (it != itEnd) {
        pProjectile = it;
        ++it;
        pProjectile->Finish();
    }
    while (!m_oFinished.IsEmpty()) {
        pProjectile = m_oFinished.Back();
        pProjectile->Remove();
        m_aFree[pProjectile->m_iPool].PushBack(pProjectile);
        m_oFinished.PopBack();
    }
    for (TINT i = 0; i < NUM_TYPES; i++)
        m_aFree[i].DeleteAll();
}

// The pool of each type; the cases are in the original's order.
void AProjectileManager::AddProjectiles(TINT a_iType, TINT a_iCount)
{
    switch (a_iType) {
    case 0:
        for (TINT i = 0; i < a_iCount; i++)
            m_aFree[a_iType].PushBack(new AProjectileGruntBomb());
        break;
    case 2:
        for (TINT i = 0; i < a_iCount; i++)
            m_aFree[a_iType].PushBack(new AProjectileWaterSpray());
        break;
    case 3:
        for (TINT i = 0; i < a_iCount; i++)
            m_aFree[a_iType].PushBack(new AProjectileDrip());
        break;
    case 4:
        for (TINT i = 0; i < a_iCount; i++)
            m_aFree[a_iType].PushBack(new AProjectileDoomsdayLaser(4, 0x3F, 0x30));
        break;
    case 5:
        for (TINT i = 0; i < a_iCount; i++)
            m_aFree[a_iType].PushBack(new AProjectileDoomsdayLaser(5, 0x4C, 0x4D));
        break;
    case 6:
        for (TINT i = 0; i < a_iCount; i++)
            m_aFree[a_iType].PushBack(new AProjectilePocketPoofer());
        break;
    case 8:
        for (TINT i = 0; i < a_iCount; i++)
            m_aFree[a_iType].PushBack(new AProjectileAirBlast());
        break;
    case 9:
        for (TINT i = 0; i < a_iCount; i++)
            m_aFree[a_iType].PushBack(new AProjectileAirBlastGrenade());
        break;
    case 10:
        for (TINT i = 0; i < a_iCount; i++)
            m_aFree[a_iType].PushBack(new AProjectileAirBlastVortex());
        break;
    case 7:
        for (TINT i = 0; i < a_iCount; i++)
            m_aFree[a_iType].PushBack(new AProjectileDebris());
        break;
    case 11:
        for (TINT i = 0; i < a_iCount; i++)
            m_aFree[a_iType].PushBack(new AProjectileFlare());
        break;
    case 12:
        for (TINT i = 0; i < a_iCount; i++)
            m_aFree[a_iType].PushBack(new AProjectileFlareFalling());
        break;
    case 13:
        for (TINT i = 0; i < a_iCount; i++)
            m_aFree[a_iType].PushBack(new AProjectileGhostFist());
        break;
    case 14:
        for (TINT i = 0; i < a_iCount; i++)
            m_aFree[a_iType].PushBack(new AProjectileGhostWail());
        break;
    case 15:
        for (TINT i = 0; i < a_iCount; i++)
            m_aFree[a_iType].PushBack(new AProjectilePopperMine());
        break;
    case 16:
        for (TINT i = 0; i < a_iCount; i++)
            m_aFree[a_iType].PushBack(new AProjectileFreezeRay());
        break;
    case 17:
        for (TINT i = 0; i < a_iCount; i++)
            m_aFree[a_iType].PushBack(new AProjectileFreezeRayCharged());
        break;
    case 18:
        for (TINT i = 0; i < a_iCount; i++)
            m_aFree[a_iType].PushBack(new AProjectileDoodleBob());
        break;
    case 19:
        for (TINT i = 0; i < a_iCount; i++)
            m_aFree[a_iType].PushBack(new AProjectileVlad());
        break;
    case 20:
        for (TINT i = 0; i < a_iCount; i++)
            m_aFree[a_iType].PushBack(new AProjectileVladFastAttackMissile());
        break;
    case 21:
        for (TINT i = 0; i < a_iCount; i++)
            m_aFree[a_iType].PushBack(new AProjectileWaterCannon());
        break;
    case 22:
        for (TINT i = 0; i < a_iCount; i++)
            m_aFree[a_iType].PushBack(new AProjectileCleft());
        break;
    case 23:
        for (TINT i = 0; i < a_iCount; i++)
            m_aFree[a_iType].PushBack(new AProjectileGhostRageVortex());
        break;
    case 24:
        for (TINT i = 0; i < a_iCount; i++)
            m_aFree[a_iType].PushBack(new AProjectileFleabotBomb());
        break;
    case 25:
        for (TINT i = 0; i < a_iCount; i++)
            m_aFree[a_iType].PushBack(new AProjectileFleabotBossBomb());
        break;
    case 29:
        for (TINT i = 0; i < a_iCount; i++)
            m_aFree[a_iType].PushBack(new AProjectileCrockerPowerDrain());
        break;
    case 26:
        for (TINT i = 0; i < a_iCount; i++)
            m_aFree[a_iType].PushBack(new AProjectileCrockerSeekerMissile());
        break;
    case 28:
        for (TINT i = 0; i < a_iCount; i++)
            m_aFree[a_iType].PushBack(new AProjectileCrockerToyBlast());
        break;
    case 27:
        for (TINT i = 0; i < a_iCount; i++)
            m_aFree[a_iType].PushBack(new AProjectileCrockerSpawnGrunt());
        break;
    case 1:
        for (TINT i = 0; i < a_iCount; i++)
            m_aFree[a_iType].PushBack(new AProjectileRemedy());
        break;
    case 30:
        for (TINT i = 0; i < a_iCount; i++)
            m_aFree[a_iType].PushBack(new AProjectileWaterBomb());
        break;
    case 31:
        for (TINT i = 0; i < a_iCount; i++)
            m_aFree[a_iType].PushBack(new AProjectilePlanktonPulseGrenade());
        break;
    }
}

void AProjectileManager::Update(TFLOAT a_fDeltaTime)
{
    while (!m_oFinished.IsEmpty()) {
        AProjectile *pProjectile = m_oFinished.Back();
        pProjectile->Remove();
        m_aFree[pProjectile->m_iPool].PushBack(pProjectile);
        m_oFinished.PopBack();
    }
    T2DList<AProjectile>::Iterator it = m_oActive.Begin();
    T2DList<AProjectile>::Iterator itEnd = m_oActive.End();
    for (; it != itEnd; ++it) {
        if (it->m_iActive) {
            it->Update(a_fDeltaTime);
            it->UpdateLifeTime(a_fDeltaTime);
        }
    }
}

void AProjectileManager::UpdateBillboards()
{
    T2DList<AProjectile>::Iterator it = m_oActive.Begin();
    T2DList<AProjectile>::Iterator itEnd = m_oActive.End();
    for (; it != itEnd; ++it) {
        if (it->m_iActive)
            it->UpdateBillboards();
    }
}

AProjectileShotView *AProjectileManager::Fire(TINT a_iType, const TVector4 &a_rPos, const TVector4 &a_rDirection)
{
    T2DList<AProjectile> *pList = &m_aFree[a_iType];
    AProjectile *pProjectile = TNULL;
    if (!pList->IsEmpty()) {
        pProjectile = pList->PopBack();
        m_oActive.PushBack(pProjectile);
        pProjectile->FireFrom(a_rPos, a_rDirection);
    }
    // The callers' view of the projectile's subclasses' fields.
    return (AProjectileShotView *)pProjectile;
}

void AProjectileManager::Finish(AProjectile *a_pProjectile)
{
    m_oFinished.PushBack(a_pProjectile);
}

TFLOAT UnkStrippedMinusOne() { return -1.0f; }
