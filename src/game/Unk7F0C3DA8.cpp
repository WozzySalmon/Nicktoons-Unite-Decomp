// Unit 0x7F0C3DA8-0x7F0C4D80: the enemy pool TUnk80195AE0
// (include/game/TUnk80195AE0.h) and the list functions it uses (T2DList<> copies,
// include/toshi/T2DList.h). The old game/Unk7F0C3DA8.cpp also held the knock
// animations (game/Unk7F0C4D80.cpp); each has its own "bad_alloc" in .rodata.
#include <new>
#include "toshi/TRenderName.h"
#include "game/TUnk80195AE0.h"
#include "game/AEnemy.h"
#include "game/AEnemyTrigger.h"
#include "game/ANTEntityManager.h"
#include "game/TUnk7F0C4380.h"
#include "game/TUnk7F0C8CD0.h"
#include "game/TUnk7F1FE320.h"
#include "game/AWeaponShrinkGunTargets.h"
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
#include "game/APhaseSoldier.h"
#include "game/AGoddardISD.h"
#include "game/AGhostGuard.h"
#include "game/AGhostGeneric.h"
#include "game/AGhostRat.h"
#include "game/AVlad.h"
#include "game/AWalker.h"
#include "game/AMiniFleabot.h"
#include "game/AFleabotBoss.h"
#include "game/APlankton.h"
#include "game/ACrocker.h"
#include "game/ACalamitous.h"
#include "game/AJackFenton.h"
#include "game/APopper.h"
#include "toshi/TTRB.h"
#include "toshi/TUtil.h"
#include "toshi/TString8.h"
#include "game/APlayerBehaviour.h"

// The nine TRB files of the enemies (a TRB, its "Main" symbol and the file's
// name for each), in the original's .sdata.
extern TTRB *lbl_80195B78 __asm__("lbl_80195B78");

extern void *lbl_80195B7C __asm__("lbl_80195B7C");

extern const TCHAR *lbl_80195B80 __asm__("lbl_80195B80");

extern TTRB *lbl_80195B30 __asm__("lbl_80195B30");

extern void *lbl_80195B34 __asm__("lbl_80195B34");

extern const TCHAR *lbl_80195B38 __asm__("lbl_80195B38");

extern TTRB *lbl_80195B24 __asm__("lbl_80195B24");

extern void *lbl_80195B28 __asm__("lbl_80195B28");

extern const TCHAR *lbl_80195B2C __asm__("lbl_80195B2C");

extern TTRB *lbl_80195B60 __asm__("lbl_80195B60");

extern void *lbl_80195B64 __asm__("lbl_80195B64");

extern const TCHAR *lbl_80195B68 __asm__("lbl_80195B68");

extern TTRB *lbl_80195B48 __asm__("lbl_80195B48");

extern void *lbl_80195B4C __asm__("lbl_80195B4C");

extern const TCHAR *lbl_80195B50 __asm__("lbl_80195B50");

extern TTRB *lbl_80195B3C __asm__("lbl_80195B3C");

extern void *lbl_80195B40 __asm__("lbl_80195B40");

extern const TCHAR *lbl_80195B44 __asm__("lbl_80195B44");

extern TTRB *lbl_80195AF8 __asm__("lbl_80195AF8");

extern void *lbl_80195AFC __asm__("lbl_80195AFC");

extern const TCHAR *lbl_80195B00 __asm__("lbl_80195B00");

extern TTRB *lbl_80195B54 __asm__("lbl_80195B54");

extern void *lbl_80195B58 __asm__("lbl_80195B58");

extern const TCHAR *lbl_80195B5C __asm__("lbl_80195B5C");

extern TTRB *lbl_80195B6C __asm__("lbl_80195B6C");

extern void *lbl_80195B70 __asm__("lbl_80195B70");

extern const TCHAR *lbl_80195B74 __asm__("lbl_80195B74");

// The TRB file helpers (game/Unk7F006B28.cpp).
void Unk7F006B28(TTRB **a_ppTRB, void **a_ppSymbol, const TCHAR *a_szName) __asm__("fn_7F006B28");

void Unk7F006BC0(TTRB **a_ppTRB, void **a_ppSymbol) __asm__("fn_7F006BC0");

TUnk80195AE0::TUnk80195AE0()
{
    m_iUnk1B4 = 0;
    new TUnk80195D50();
    new TUnk7F0C8CD0();
    Unk7F0C48FC(-1);
}

TUnk80195AE0::~TUnk80195AE0()
{
    for (TINT i = 0; i < 27; i++)
        m_aoUnkDC[i].DeleteAll();

    for (TINT i = 0; i <= 26; i++) {
        T2DList<TUnk7F0C4D4C>::Iterator it = m_aoUnk04[i].Begin();
        T2DList<TUnk7F0C4D4C>::Iterator itEnd = m_aoUnk04[i].End();
        for (; it != itEnd; ++it) {
            AEnemy *pEnemy = it->m_pUnk08;
            if (pEnemy)
                delete pEnemy;
        }
        m_aoUnk04[i].DeleteAll();
    }

    Unk7F0C49A8(-1);
    if (TUnk80195D50::ms_pSingleton)
        delete TUnk80195D50::ms_pSingleton;
    if (TUnk7F0C8CD0::ms_pSingleton)
        delete TUnk7F0C8CD0::ms_pSingleton;
    // ms_pSingleton is cleared by ~TSingleton.
}

void TUnk80195AE0::Unk7F0C4028(TFLOAT a_fDeltaTime)
{
    TUnk80195D50::ms_pSingleton->Update(a_fDeltaTime);
}

// Makes a_iCount enemies of a_iKey's type and lines them up waiting.
void TUnk80195AE0::Unk7F0C404C(TINT a_iKey, TINT a_iCount)
{
    TClass *pClass = TNULL;
    switch (a_iKey) {
    case 0:
        pClass = &ASyndicateGrunt::ms_oClass;
        break;
    case 1:
        pClass = &ASyndicateGruntMelee::ms_oClass;
        break;
    case 2:
        pClass = &ASyndicateGruntBomber::ms_oClass;
        break;
    case 3:
        pClass = &ASyndicateGruntW::ms_oClass;
        break;
    case 4:
        pClass = &ASyndicateGruntUWMelee::ms_oClass;
        break;
    case 5:
        pClass = &ASyndicateGruntUWBomber::ms_oClass;
        break;
    case 6:
        pClass = &ADoomsdayTrooper::ms_oClass;
        break;
    case 7:
        pClass = &ADoomsdayTrooperUW::ms_oClass;
        break;
    case 8:
        pClass = &ADoomsdayTrooperShielded::ms_oClass;
        break;
    case 9:
        pClass = &ADoomsdayTrooperShieldedUW::ms_oClass;
        break;
    case 10:
        pClass = &AGhostPirate::ms_oClass;
        break;
    case 11:
        pClass = &AGiantClam::ms_oClass;
        break;
    case 12:
        pClass = &AJellyFishHarvester::ms_oClass;
        break;
    case 13:
        pClass = &APhaseSoldier::ms_oClass;
        break;
    case 14:
        pClass = &AGoddardISD::ms_oClass;
        break;
    case 15:
        pClass = &AGhostGuard::ms_oClass;
        break;
    // Cases 16 and 25 come after the next ones in the original's code.
    case 17:
        pClass = &AVlad::ms_oClass;
        break;
    case 18:
        pClass = &AWalker::ms_oClass;
        break;
    case 19:
        pClass = &AGhostRat::ms_oClass;
        break;
    case 16:
        pClass = &AGhostGeneric::ms_oClass;
        break;
    case 20:
        pClass = &AJackFenton::ms_oClass;
        break;
    case 21:
        pClass = &AMiniFleabot::ms_oClass;
        break;
    case 22:
        pClass = &AFleabotBoss::ms_oClass;
        break;
    case 23:
        pClass = &APopper::ms_oClass;
        break;
    case 24:
        pClass = &ACrocker::ms_oClass;
        break;
    case 26:
        pClass = &ACalamitous::ms_oClass;
        break;
    case 25:
        pClass = &APlankton::ms_oClass;
        break;
    }

    if (pClass != TNULL) {
        for (TINT i = 0; i < a_iCount; i++) {
            TUnk7F0C4D4C *pNode = new TUnk7F0C4D4C;
            // The cast is made once, with its null check, before the store.
            AEnemy *pEnemy = static_cast<AEnemy *>(ANTEntityManager::ms_pSingleton->Unk7F080774(pClass));
            pNode->m_pUnk08 = pEnemy;
            pNode->m_pUnk08->Unk7F0BCCC0(0);
            pNode->m_pUnk08->Unk7F0823C4(0);
            pNode->m_pUnk08->m_oUnk3D4.Set(7, TTRUE);
            ANTEntityManager::ms_pSingleton->Unk7F080878(pNode->m_pUnk08);
            m_aoUnk04[a_iKey].PushBack(pNode);
        }
    }
}

// Spawns an enemy of a type (the first waiting one, or else the one that has
// been out the longest and can be taken from its trigger).
TUnk7F0C4380 *TUnk80195AE0::Unk7F0C4380(TINT a_iType, const TVector4 &a_rVec, const TQuaternion &a_rQuat,
                                        TINT a_iUnk30, TINT a_iUnk31, void *a_pUnk40, TINT a_iUnk32,
                                        void *a_pUnk38, TINT a_iUnk)
{
    AEnemy *pEnemy = TNULL;
    if (!m_aoUnk04[a_iType].IsEmpty()) {
        TUnk7F0C4D4C *pNode = m_aoUnk04[a_iType].PopBack();
        ANTEntityManager::ms_pSingleton->Unk7F080828(pNode->m_pUnk08);
        m_aoUnkDC[a_iType].PushBack(pNode);
        pEnemy = pNode->m_pUnk08;
    }

    if (pEnemy == TNULL) {
        T2DList<TUnk7F0C4D4C>::Iterator it = m_aoUnkDC[a_iType].Begin(), itEnd = m_aoUnkDC[a_iType].End();
        for (; it != itEnd; ++it) {
            TUnk7F0C4D4C *pNode = it;
            if (pNode->m_pUnk08->m_oUnk3D4.IsSet(6) && pNode->m_pUnk08->m_pUnk3F0 != TNULL) {
                pNode->m_pUnk08->m_pUnk3F0->Unk7F0C7E1C(pNode->m_pUnk08);
                pNode->Remove();
                pEnemy = pNode->m_pUnk08;
                ANTEntityManager::ms_pSingleton->Unk7F080828(pEnemy);
                m_aoUnkDC[a_iType].PushBack(pNode);
                break;
            }
        }
    }

    if (pEnemy != TNULL) {
        TMatrix44 oMatrix;
        oMatrix.SetFromQuaternion(a_rQuat);
        ANTEntityManager::Unk7F081A60(oMatrix);
        pEnemy->Unk7F083FF4(oMatrix);
        pEnemy->Unk7F084118(a_rVec);
        pEnemy->m_iUnk3D8 = a_iUnk30;
        pEnemy->m_iUnk3DC = a_iUnk31;
        pEnemy->m_uiUnk3E0 = a_iUnk32;
        pEnemy->Unk7F13EFD0(static_cast<ANTWorldEntity *>(a_pUnk38));
        if (a_pUnk40 != TNULL)
            pEnemy->m_oComponents.GetBehaviour()->Unk7F1B9C04(static_cast<ANTWorldEntity *>(a_pUnk40));
        pEnemy->Unk7F0BCCC0(1);
        pEnemy->Unk7F0823C4(1);
        pEnemy->Unk7F084708();
        pEnemy->Unk7F0BFB04(m_iUnk1B4);
        pEnemy->SetUnkB8Bit6();
        if (a_iUnk == 1)
            TUnk7F1FE320::ms_pSingleton->Unk7F1FE384(static_cast<ANTWorldEntity *>(pEnemy));
    }
    return reinterpret_cast<TUnk7F0C4380 *>(pEnemy);
}

// Takes an enemy that was out in the level back into the waiting list of its type.
void TUnk80195AE0::Unk7F0C4630(AEnemy *a_pEnemy)
{
    TUnk7F0C4D4C *pFound = TNULL;
    for (TINT i = 0; i <= 26; i++) {
        // The iterators are declared before the inner loop: with them in
        // its init, ProDG drops the pFound test after the outer loop.
        T2DList<TUnk7F0C4D4C>::Iterator it = m_aoUnkDC[i].Begin(), itEnd = m_aoUnkDC[i].End();
        for (; it != itEnd; ++it) {
            if (it->m_pUnk08 == a_pEnemy) {
                pFound = it;
                break;
            }
        }
        if (pFound)
            break;
    }

    if (pFound) {
        pFound->Remove();
        a_pEnemy->Unk7F0BCCC0(0);
        a_pEnemy->Unk7F0823C4(0);
        a_pEnemy->ClearUnkB8Bit6();
        ANTEntityManager::ms_pSingleton->Unk7F080878(a_pEnemy);
        m_aoUnk04[a_pEnemy->Unk145()].PushBack(pFound);
    }
}

TINT TUnk80195AE0::Unk7F0C4768(TINT a_iId)
{
    return m_aoUnkDC[a_iId].Size();
}

TINT TUnk80195AE0::Unk7F0C4794(TINT a_iId)
{
    return m_aoUnk04[a_iId].Size();
}

// BLOCKED(header): slot 156 takes the value in the original (r4 = a_iValue);
// AEnemy.h declares it without a parameter (see header_queue.jsonl).
void TUnk80195AE0::Unk7F0C47C0(TINT a_iValue)
{
    if (m_iUnk1B4 != a_iValue) {
        for (TINT i = 0; i <= 26; i++) {
            for (T2DList<TUnk7F0C4D4C>::Iterator it = ms_pSingleton->m_aoUnkDC[i].Begin(); it != ms_pSingleton->m_aoUnkDC[i].End(); ++it)
                it->m_pUnk08->Unk7F0BFB04(a_iValue);
        }
        m_iUnk1B4 = a_iValue;
    }
}

// Tells every enemy of a type out in the level to go.
void TUnk80195AE0::Unk7F0C4894(TINT a_iIndex)
{
    T2DList<TUnk7F0C4D4C> *pList = &m_aoUnkDC[a_iIndex];
    while (!pList->IsEmpty())
        pList->Back()->m_pUnk08->Unk7F0C07D8();
}

void TUnk80195AE0::Unk7F0C48FC(TINT a_iUnk)
{
    Unk7F006B28(&lbl_80195B78, &lbl_80195B7C, lbl_80195B80);
    Unk7F006B28(&lbl_80195B30, &lbl_80195B34, lbl_80195B38);
    Unk7F006B28(&lbl_80195B24, &lbl_80195B28, lbl_80195B2C);
    Unk7F006B28(&lbl_80195B60, &lbl_80195B64, lbl_80195B68);
    Unk7F006B28(&lbl_80195B48, &lbl_80195B4C, lbl_80195B50);
    Unk7F006B28(&lbl_80195B3C, &lbl_80195B40, lbl_80195B44);
    Unk7F006B28(&lbl_80195AF8, &lbl_80195AFC, lbl_80195B00);
    Unk7F006B28(&lbl_80195B54, &lbl_80195B58, lbl_80195B5C);
    Unk7F006B28(&lbl_80195B6C, &lbl_80195B70, lbl_80195B74);
}

void TUnk80195AE0::Unk7F0C49A8(TINT a_iUnk)
{
    Unk7F006BC0(&lbl_80195B78, &lbl_80195B7C);
    Unk7F006BC0(&lbl_80195B30, &lbl_80195B34);
    Unk7F006BC0(&lbl_80195B24, &lbl_80195B28);
    Unk7F006BC0(&lbl_80195B60, &lbl_80195B64);
    Unk7F006BC0(&lbl_80195B48, &lbl_80195B4C);
    Unk7F006BC0(&lbl_80195B3C, &lbl_80195B40);
    Unk7F006BC0(&lbl_80195AF8, &lbl_80195AFC);
    Unk7F006BC0(&lbl_80195B54, &lbl_80195B58);
    Unk7F006BC0(&lbl_80195B6C, &lbl_80195B70);
}

ANTWorldEntity *TUnk80195AE0::Unk7F0C4A30(TINT a_iId)
{
    ANTWorldEntity *pFound = TNULL;
    for (TINT i = 0; i <= 26; i++) {
        for (T2DList<TUnk7F0C4D4C>::Iterator it = m_aoUnk04[i].Begin(), itEnd = m_aoUnk04[i].End(); it != itEnd; ++it) {
            ANTWorldEntity &rEntity = *it->m_pUnk08;
            if (rEntity.m_iUnk04 == a_iId) {
                pFound = it->m_pUnk08;
                break;
            }
        }
        if (pFound != TNULL)
            break;
    }
    return pFound;
}

ANTWorldEntity *TUnk80195AE0::Unk7F0C4AF8(const TString8 &a_rName)
{
    ANTWorldEntity *pFound = TNULL;
    for (TINT i = 0; i <= 26; i++) {
        for (T2DList<TUnk7F0C4D4C>::Iterator it = m_aoUnk04[i].Begin(), itEnd = m_aoUnk04[i].End(); it != itEnd; ++it) {
            if (it->m_pUnk08->Unk7F23A12C()->CompareNoCase(a_rName, -1) == 0) {
                pFound = it->m_pUnk08;
                break;
            }
        }
        if (pFound != TNULL)
            break;
    }
    return pFound;
}

// Inline, so it is written after the T2DList instances, as in the original.
inline TUnk7F0C4D4C::~TUnk7F0C4D4C()
{
}


// The original's .rodata ends its function data with an unread "centreway"
// and -2.0f, -5.0f, 1.0f: a function the linker removed (TSTRIPPED). These
// stand-ins give them.
static TSTRIPPED const TCHAR *Unk7F0C3DA8_StrippedName() { return "centreway"; }
static TSTRIPPED TFLOAT Unk7F0C3DA8_StrippedConstants(TINT a_iIndex)
{
    if (a_iIndex == 0)
        return -2.0f;
    if (a_iIndex == 1)
        return -5.0f;
    return 1.0f;
}
