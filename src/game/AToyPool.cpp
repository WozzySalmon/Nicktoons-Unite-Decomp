// Unit 0x7F0C877C-0x7F0C8FFC: the enemy class lookup helpers and the
// breakable-toy pool (AToyPool). A file of its own: the original has a
// separate "bad_alloc" block (0x8005E348) before ASyndicateGrunt's.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"
#include "game/ARandom.h"
#include "game/ANTEntityManager.h"
#include "game/APropBreakable.h"
#include "game/AToyPool.h"
#include "game/ASyndicateGrunt.h"
#include "game/ASyndicateGruntMelee.h"
#include "game/ASyndicateGruntBomber.h"
#include "game/ASyndicateGruntW.h"
#include "game/ASyndicateGruntUWMelee.h"
#include "game/ASyndicateGruntUWBomber.h"
#include "game/ADoomsdayTrooper.h"
#include "game/ADoomsdayTrooperUW.h"
#include "game/ADoomsdayTrooperShielded.h"
#include "game/ADoomsdayTrooperShieldedUW.h"
#include "game/AGhostPirate.h"
#include "game/AGiantClam.h"
#include "game/AWeaponShrinkGunTargets.h"
#include "game/APhaseSoldier.h"
#include "game/AGoddardISD.h"
#include "game/AGhostGuard.h"
#include "game/AGhostGeneric.h"
#include "game/AGhostRat.h"
#include "game/AVlad.h"
#include "game/AWalker.h"
#include "game/AJackFenton.h"
#include "game/AMiniFleabot.h"
#include "game/AFleabotBoss.h"
#include "game/APopper.h"
#include "game/APlankton.h"
#include "game/ACrocker.h"
#include "game/ACalamitous.h"

template <> AToyPool *TSingleton<AToyPool>::ms_pSingleton = TNULL;

TINT GetEnemyType(const TClass *a_pClass)
{
    if (a_pClass->operator==(ASyndicateGrunt::ms_oClass)) return 0;
    if (a_pClass->operator==(ASyndicateGruntMelee::ms_oClass)) return 1;
    if (a_pClass->operator==(ASyndicateGruntBomber::ms_oClass)) return 2;
    if (a_pClass->operator==(ASyndicateGruntW::ms_oClass)) return 3;
    if (a_pClass->operator==(ASyndicateGruntUWMelee::ms_oClass)) return 4;
    if (a_pClass->operator==(ASyndicateGruntUWBomber::ms_oClass)) return 5;
    if (a_pClass->operator==(ADoomsdayTrooper::ms_oClass)) return 6;
    if (a_pClass->operator==(ADoomsdayTrooperUW::ms_oClass)) return 7;
    if (a_pClass->operator==(ADoomsdayTrooperShielded::ms_oClass)) return 8;
    if (a_pClass->operator==(ADoomsdayTrooperShieldedUW::ms_oClass)) return 9;
    if (a_pClass->operator==(AGhostPirate::ms_oClass)) return 10;
    if (a_pClass->operator==(AGiantClam::ms_oClass)) return 11;
    if (a_pClass->operator==(AJellyFishHarvester::ms_oClass)) return 12;
    if (a_pClass->operator==(APhaseSoldier::ms_oClass)) return 13;
    if (a_pClass->operator==(AGoddardISD::ms_oClass)) return 14;
    if (a_pClass->operator==(AGhostGuard::ms_oClass)) return 15;
    if (a_pClass->operator==(AGhostGeneric::ms_oClass)) return 16;
    if (a_pClass->operator==(AVlad::ms_oClass)) return 17;
    if (a_pClass->operator==(AWalker::ms_oClass)) return 18;
    if (a_pClass->operator==(AGhostRat::ms_oClass)) return 19;
    if (a_pClass->operator==(AJackFenton::ms_oClass)) return 20;
    if (a_pClass->operator==(AMiniFleabot::ms_oClass)) return 21;
    if (a_pClass->operator==(AFleabotBoss::ms_oClass)) return 22;
    if (a_pClass->operator==(APopper::ms_oClass)) return 23;
    if (a_pClass->operator==(APlankton::ms_oClass)) return 25;
    if (a_pClass->operator==(ACrocker::ms_oClass)) return 24;
    if (a_pClass->operator==(ACalamitous::ms_oClass)) return 26;
    return -1;
}

TClass *GetEnemyClass(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0: return &ASyndicateGrunt::ms_oClass;
    case 1: return &ASyndicateGruntMelee::ms_oClass;
    case 2: return &ASyndicateGruntBomber::ms_oClass;
    case 3: return &ASyndicateGruntW::ms_oClass;
    case 4: return &ASyndicateGruntUWMelee::ms_oClass;
    case 5: return &ASyndicateGruntUWBomber::ms_oClass;
    case 6: return &ADoomsdayTrooper::ms_oClass;
    case 7: return &ADoomsdayTrooperUW::ms_oClass;
    case 8: return &ADoomsdayTrooperShielded::ms_oClass;
    case 9: return &ADoomsdayTrooperShieldedUW::ms_oClass;
    case 10: return &AGhostPirate::ms_oClass;
    case 15: return &AGhostGuard::ms_oClass;
    case 16: return &AGhostGeneric::ms_oClass;
    case 11: return &AGiantClam::ms_oClass;
    case 12: return &AJellyFishHarvester::ms_oClass;
    case 13: return &APhaseSoldier::ms_oClass;
    case 14: return &AGoddardISD::ms_oClass;
    case 17: return &AVlad::ms_oClass;
    case 18: return &AWalker::ms_oClass;
    case 19: return &AGhostRat::ms_oClass;
    case 20: return &AJackFenton::ms_oClass;
    case 21: return &AMiniFleabot::ms_oClass;
    case 22: return &AFleabotBoss::ms_oClass;
    case 23: return &APopper::ms_oClass;
    case 24: return &ACrocker::ms_oClass;
    case 25: return &APlankton::ms_oClass;
    case 26: return &ACalamitous::ms_oClass;
    default: return TNULL;
    }
}

// The breakable-toy spawner at the start of the unit.
AToyPool::AToyPool()
{
    for (TINT i = 0; i < 10; i++) {
        APropBreakable *pProp = static_cast<APropBreakable *>(ANTEntityManager::ms_pSingleton->CreateEntity(&APropBreakable::ms_oClass));
        m_apProps[i] = pProp;

        const TCHAR *szModel;
        TINT iType = i % 5;
        switch (iType) {
        case 0: szModel = "buildingblocks"; break;
        case 1: szModel = "toy_ball"; break;
        case 2: szModel = "toy_yacht"; break;
        case 3: szModel = "toybucketspade"; break;
        case 4: szModel = "toyspinningtop"; break;
        default: szModel = "buildingblocks"; break;
        }

        TMatrix44 oMatrix = TMatrix44::IDENTITY;
        TVector4 vColour(0.43f, 0.43f, 0.43f, 1.0f);
        m_apProps[i]->CreateWithHealth(oMatrix, vColour, szModel, 1);
        m_apProps[i]->SetVisible(0);
        m_apProps[i]->SetInHash(TFALSE);
        m_apProps[i]->m_pCollision->m_iFlags = 0;
        m_apProps[i]->m_iCollisionFlags = 0;
        m_aiFlags[i] = 1;
    }
    m_iLastToy = ARandom::ms_pSingleton->m_oRandom.GetInt(9);
}

// Stand-in for a function the linker removed: its only trace is the -1.0f
// after the constructor's constants.
static TSTRIPPED TFLOAT StrippedNegOne() { return -1.0f; }

AToyPool::~AToyPool()
{
}

APropBreakable *AToyPool::TakeToy()
{
    if (m_iLastToy > 8)
        m_iLastToy = 0;
    else
        ++m_iLastToy;
    TINT i = m_iLastToy;
    if (m_aiFlags[i] == 1) {
        m_aiFlags[i] = 0;
        return m_apProps[m_iLastToy];
    }
    return TNULL;
}

void AToyPool::ReturnToy(APropBreakable *a_pProp)
{
    a_pProp->ResetPickupState();
    for (TINT i = 0; i < 10; ++i) {
        if (a_pProp == m_apProps[i]) {
            m_aiFlags[i] = 1;
            return;
        }
    }
}
