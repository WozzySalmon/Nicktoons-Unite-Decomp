// Unit 0x7F1C27E4-0x7F1C7980: several source files (the .rodata before
// AFadeTransitionState's has seven "bad_alloc" blocks); the record list,
// the sub-quest tokens, the player slots and the counters.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TArray.h"
#include "game/TUnk80195918.h"
#include "game/TUnk80195960.h"
#include "game/AApplication.h"

#include "game/TUnk7F1C27E4.h"

void TUnk7F1C27E4Record::Unk7F1C27E4(TINT a_iUnk, const void *a_pUnk0, TINT a_iUnk1,
                                     const void *a_pUnk2, TINT a_iUnk2, const void *a_pName)
{
    m_aiUnk[1] = a_iUnk1;
    m_aiUnk[0] = (TINT)a_pUnk0;
    m_aiUnk[2] = (TINT)a_pName;
    if (a_pUnk2 != TNULL) {
        m_aiUnk[4] = a_iUnk2;
        m_aiUnk[3] = (TINT)a_pUnk2;
    } else {
        m_aiUnk[4] = 0;
        m_aiUnk[3] = 0;
    }
}

TUnk7F1C2810::TUnk7F1C2810()
{
    m_iUnk0 = 0;
    m_pUnk4 = TNULL;
    m_iUnk8 = -1;
    m_fUnkC = 0.0f;
}

void TUnk7F1C2810::Unk7F1C2844(TFLOAT a_fDelta)
{
    m_fUnkC += a_fDelta;
}

void TUnk7F1C2810::Unk7F1C2854()
{
    m_iUnk0 = 0;
    m_fUnkC = 0.0f;
}

void TUnk7F1C2810::Unk7F1C286C()
{
    if (IsLastTask())
        return;
    m_iUnk0++;
    m_fUnkC = 0.0f;
}

void TUnk7F1C2810::Unk7F1C28BC(const TUnk7F1C2378Pair **a_ppUnk4, TINT a_iUnk8)
{
    m_pUnk4 = a_ppUnk4;
    m_iUnk8 = a_iUnk8;
    Unk7F1C2854();
}

void TUnk7F1C2810::Unk7F1C28E8()
{
    m_fUnkC = Unk7F0E8424() + 0.01f;
}

#include "game/TUnk7F1C2928.h"

TUnk7F1C2928::TUnk7F1C2928()
{
}

TUnk7F1C2928::~TUnk7F1C2928()
{
}

void TUnk7F1C2928::Unk7F1C296C()
{
    for (TINT i = 0; i < 8; i++) {
        TUnk7F1C2928Node *pNode = new TUnk7F1C2928Node;
        pNode->m_pUnk8 = TNULL;
        pNode->m_iUnkC = 0;
        pNode->m_iUnk10 = 0;
        m_oSpare.PushBack(pNode);
    }
}

void TUnk7F1C2928::Unk7F1C29DC()
{
    m_oSpare.DeleteAll();
    m_oUsed.DeleteAll();
}

TBOOL TUnk7F1C2928::Unk7F1C2A14(ANTCharEntity *a_pEntity)
{
    T2DList<TUnk7F1C2928Node>::Iterator it = m_oUsed.Begin();
    T2DList<TUnk7F1C2928Node>::Iterator itEnd = m_oUsed.End();
    for (; it != itEnd; ++it) {
        if (it->m_pUnk8 == a_pEntity)
            return TTRUE;
    }
    return TFALSE;
}

TINT TUnk7F1C2928::Unk7F1C2AA4(ANTCharEntity *a_pEntity)
{
    T2DList<TUnk7F1C2928Node>::Iterator it = m_oUsed.Begin();
    T2DList<TUnk7F1C2928Node>::Iterator itEnd = m_oUsed.End();
    for (; it != itEnd; ++it) {
        if (it->m_pUnk8 == a_pEntity)
            return it->m_iUnkC;
    }
    return 0;
}

TINT TUnk7F1C2928::Unk7F1C2B34(ANTCharEntity *a_pEntity)
{
    T2DList<TUnk7F1C2928Node>::Iterator it = m_oUsed.Begin();
    T2DList<TUnk7F1C2928Node>::Iterator itEnd = m_oUsed.End();
    for (; it != itEnd; ++it) {
        if (it->m_pUnk8 == a_pEntity)
            return it->m_iUnk10;
    }
    return 0;
}

void TUnk7F1C2928::Unk7F1C2BC4(ANTCharEntity *a_pEntity, TINT a_iState)
{
    T2DList<TUnk7F1C2928Node>::Iterator it = m_oUsed.Begin();
    T2DList<TUnk7F1C2928Node>::Iterator itEnd = m_oUsed.End();
    for (; it != itEnd; ++it) {
        if (it->m_pUnk8 == a_pEntity) {
            it->m_iUnk10 = a_iState;
            return;
        }
    }
}

void TUnk7F1C2928::Unk7F1C2C54(ANTCharEntity *a_pEntity)
{
    if (m_oSpare.IsEmpty())
        return;
    if (!Unk7F1C2A14(a_pEntity)) {
        TUnk7F1C2928Node *pNode = m_oSpare.PopBack();
        pNode->m_pUnk8 = a_pEntity;
        pNode->m_iUnkC = 1;
        m_oUsed.PushBack(pNode);
    } else {
        T2DList<TUnk7F1C2928Node>::Iterator it = m_oUsed.Begin();
        T2DList<TUnk7F1C2928Node>::Iterator itEnd = m_oUsed.End();
        for (; it != itEnd; ++it) {
            if (it->m_pUnk8 == a_pEntity)
                it->m_iUnkC++;
        }
    }
}

void TUnk7F1C2928::Unk7F1C2D34(ANTCharEntity *a_pEntity)
{
    T2DList<TUnk7F1C2928Node>::Iterator it = m_oUsed.Begin();
    T2DList<TUnk7F1C2928Node>::Iterator itEnd = m_oUsed.End();
    for (; it != itEnd; ++it) {
        if (it->m_pUnk8 == a_pEntity) {
            it->m_iUnkC--;
            if (it->m_iUnkC <= 0) {
                it->m_iUnkC = 0;
                it->m_iUnk10 = 0;
                T2DList<TUnk7F1C2928Node>::Iterator itErase = it;
                m_oUsed.Erase(itErase);
                m_oSpare.PushBack(it);
            }
            return;
        }
    }
}

#include "game/TUnk80195D08.h"

TUnk80195D08::TUnk80195D08() : m_oUnk4(10, 0), m_iUnk14(11)
{
    Unk7F1C305C();
}

TUnk80195D08::~TUnk80195D08()
{
}

void TUnk80195D08::Unk7F1C305C()
{
    TUnk80195D08Info oInfo;

    oInfo.m_pUnk0 = "GhostRat";
    oInfo.m_uiUnk4 = 0x28E500FF;
    m_oUnk4.Push(TUnk80195D08Entry(0, oInfo));
    oInfo.m_pUnk0 = "GhostRat";
    oInfo.m_uiUnk4 = 0xFFFFFFFF;
    m_oUnk4.Push(TUnk80195D08Entry(1, oInfo));
    oInfo.m_pUnk0 = "zombie";
    oInfo.m_uiUnk4 = 0xFFFFFFFF;
    m_oUnk4.Push(TUnk80195D08Entry(2, oInfo));
    oInfo.m_pUnk0 = "fairy";
    oInfo.m_uiUnk4 = 0xFFFFFFFF;
    m_oUnk4.Push(TUnk80195D08Entry(3, oInfo));
    oInfo.m_pUnk0 = "resistance_fighter";
    oInfo.m_uiUnk4 = 0xFFFFFFFF;
    m_oUnk4.Push(TUnk80195D08Entry(4, oInfo));
    oInfo.m_pUnk0 = "prism";
    oInfo.m_uiUnk4 = 0xFFFFFFFF;
    m_oUnk4.Push(TUnk80195D08Entry(5, oInfo));
    oInfo.m_pUnk0 = "generator";
    oInfo.m_uiUnk4 = 0xFFFFFFFF;
    m_oUnk4.Push(TUnk80195D08Entry(6, oInfo));
    oInfo.m_pUnk0 = "ghost_pirate";
    oInfo.m_uiUnk4 = 0xFFFFFFFF;
    m_oUnk4.Push(TUnk80195D08Entry(7, oInfo));
    oInfo.m_pUnk0 = "goddard";
    oInfo.m_uiUnk4 = 0xFFFFFFFF;
    m_oUnk4.Push(TUnk80195D08Entry(8, oInfo));
    oInfo.m_pUnk0 = "lever";
    oInfo.m_uiUnk4 = 0xFFFFFFFF;
    m_oUnk4.Push(TUnk80195D08Entry(9, oInfo));
}

#include "game/APlayerEntity.h"
#include "game/APlayerBehaviour.h"
#include "game/TUnk80195D14.h"
#include "game/AAINetwork.h"
#include "game/TUnk801956B4.h"
#include "game/ASoundManager.h"
#include "game/AAISchedule.h"
#include "game/TUnk8019565C.h"
#include "game/APlayerInputComponent.h"

TINT TUnk80195D08::Unk7F1C5084()
{
    TINT iTotal = 0;
    for (TINT i = 0; i < 4; i++)
        iTotal += TUnk80195D14::ms_pSingleton->GetPlayer(i)->m_iUnk4DC;
    return iTotal;
}

void TUnk80195D08::Unk7F1C50C4()
{
    for (TINT i = 0; i < 4; i++)
        TUnk80195D14::ms_pSingleton->GetPlayer(i)->m_iUnk4DC = 0;
}

TUnk7F2AECAC *TUnk80195D08::Unk7F1C5104()
{
    if (m_iUnk14 == 11)
        return TNULL;
    TUnk80195D08Entry oKey;
    oKey.m_iUnk0 = m_iUnk14;
    Iterator it = m_oUnk4.Find(oKey);
    return Unk7F2AECAC(Get(it)->m_oUnk4.m_pUnk0);
}

TINT TUnk80195D08::Unk7F1C5268()
{
    if (m_iUnk14 == 11)
        return 0;
    TUnk80195D08Entry oKey;
    oKey.m_iUnk0 = m_iUnk14;
    Iterator it = m_oUnk4.Find(oKey);
    return Get(it)->m_oUnk4.m_uiUnk4;
}

#include "game/TUnk80195D0C.h"
#include "game/TUnk8019599C.h"

TUnk80195D0C::TUnk80195D0C()
{
    Unk7F1C5508();
}

TUnk80195D0C::~TUnk80195D0C()
{
    ms_pSingleton = TNULL;
}

void TUnk80195D0C::Unk7F1C549C(TINT a_iValue)
{
    m_iUnk4 += a_iValue;
    Unk7F1C5580();
}

void TUnk80195D0C::Unk7F1C54CC(TINT a_iValue)
{
    if (ms_bUnk80195D10 == 0) {
        m_iUnk4 -= a_iValue;
        Unk7F1C5580();
    }
}

void TUnk80195D0C::Unk7F1C5508()
{
    m_iUnk4 = g_oTheApp.m_pUnk6C->m_aUnk00[1];
}

void TUnk80195D0C::Unk7F1C551C()
{
    m_iUnk4 = TUnk8019599C::ms_pSingleton->m_pUnk20->m_iUnk64;
    Unk7F1C5580();
}

TBOOL TUnk80195D0C::Unk7F1C5550()
{
    return m_iUnk4 < 0;
}

TINT TUnk80195D0C::Unk7F1C555C()
{
    return ms_bUnk80195D10 != 0 ? 99 : m_iUnk4;
}

void TUnk80195D0C::Unk7F1C5578(TBOOL a_bValue)
{
    ms_bUnk80195D10 = a_bValue;
}

void TUnk80195D0C::Unk7F1C5580()
{
    TUnk7F2402AC *pData = g_oTheApp.m_pUnk6C;
    pData->m_aUnk00[1] = TArray<TINT>::TArrayMax(0, m_iUnk4);
}

#include "toshi/TStringManager.h"

// The ten names of the sub-quest tokens ("GHOSTRAT", "ZOMBIE", ...).
extern const TCHAR *lbl_800B8280[10];

TINT Unk7F1C53B8(const TCHAR *a_szName) __asm__("fn_7F1C53B8");

// The number of the item named a_szName, or 11 for none.
TINT Unk7F1C53B8(const TCHAR *a_szName)
{
    for (TINT i = 0; i < 10; i++) {
        if (TStringManager::String8CompareNoCase(lbl_800B8280[i], a_szName, -1) == 0)
            return i;
    }
    return 11;
}

void TUnk80195D14::Unk7F1C5AD4(APlayerEntity *a_pUnk0, APlayerEntity *a_pUnk1, APlayerEntity *a_pUnk2,
                               APlayerEntity *a_pUnk3)
{
    if (a_pUnk0 != TNULL)
        m_apPlayers[0] = a_pUnk0;
    if (a_pUnk1 != TNULL)
        m_apPlayers[1] = a_pUnk1;
    if (a_pUnk2 != TNULL)
        m_apPlayers[2] = a_pUnk2;
    if (a_pUnk3 != TNULL)
        m_apPlayers[3] = a_pUnk3;
}

void TUnk80195D14::Unk7F1C5E64(TInputDeviceController *a_pController)
{
    TINT i = 0;
    do {
        if (m_aiControllers[i] == (TINT)a_pController) {
            Unk7F1C5EB0(i);
            break;
        }
        i++;
    } while (i <= 3);
}

void TUnk80195D14::Unk7F1C60F4(TINT a_iValue)
{
    if (a_iValue != 5) {
        m_aiControllers[a_iValue] = 0;
    }
}

TINT TUnk80195D14::Unk7F1C6990(TINT a_iController)
{
    for (TINT i = 0; i < 4; i++) {
        if (m_aiControllers[i] == a_iController)
            return m_apPlayers[i]->m_iUnk314;
    }
    return 4;
}

TINT TUnk80195D14::Unk7F1C69C4(void *a_pController)
{
    if (a_pController != TNULL) {
        for (TINT i = 0; i < 4; i++) {
            if (m_aiControllers[i] == (TINT)a_pController)
                return m_apPlayers[i]->m_pUnk318;
        }
    }
    return 5;
}

TUINT TUnk80195D14::Unk7F1C6A0C()
{
    TINT iCount = 0;
    for (TINT i = 0; i < 4; i++) {
        APlayerEntity *pPlayer = m_apPlayers[i];
        if (pPlayer != TNULL && pPlayer->Unk7F080388())
            iCount++;
    }
    return iCount;
}

TINT TUnk80195D14::Unk7F1C6A7C()
{
    TINT iSlot = 0;
    if (m_aiUnk2A0[0] != 0) {
        do {
            iSlot++;
            if (iSlot > 3)
                break;
        } while (m_aiUnk2A0[iSlot] != 0);
    }
    if (iSlot == 4)
        return 4;
    m_aiUnk2A0[iSlot] = 1;
    return iSlot;
}

void TUnk80195D14::Unk7F1C6AD0(TINT a_iSlot)
{
    if (a_iSlot != 4) {
        m_aiUnk2A0[a_iSlot] = 0;
    }
}

APlayerEntity *TUnk80195D14::Unk7F1C6AEC(TINT a_iId)
{
    for (TINT i = 0; i < 4; i++) {
        if (a_iId == m_apPlayers[i]->m_iUnk314)
            return m_apPlayers[i];
    }
    return TNULL;
}

#include "game/TUnk80195D1C.h"
#include "toshi/TUtil.h"

TUnk80195D1C::TUnk80195D1C()
{
    // Near miss: the original loads the size (li r4) before the address
    // (addi r3); every form tried (the array, &m_aiOld[0], GetArray(), the
    // capacity) gives the other order.
    TUtil::MemClear(&m_aiOld[0], sizeof(m_aiOld));
    Unk7F1C796C();
}

TUnk80195D1C::~TUnk80195D1C()
{
    ms_pSingleton = TNULL;
}

void TUnk80195D1C::Unk7F1C7740(TINT a_iIndex, TINT a_iDelta)
{
    m_aiOld[a_iIndex] += a_iDelta;
    m_aiOld[a_iIndex] = TArray<TINT>::TArrayMin(999, m_aiOld[a_iIndex]);
    Unk7F1C7934();
}

void TUnk80195D1C::Unk7F1C779C(TINT a_iIndex, TINT a_iAmount)
{
    m_aiOld[a_iIndex] -= a_iAmount;
    m_aiOld[a_iIndex] = TArray<TINT>::TArrayMax(0, m_aiOld[a_iIndex]);
    Unk7F1C7934();
}

TINT TUnk80195D1C::Unk7F1C77F8(TINT a_iIndex)
{
    return m_aiOld[a_iIndex];
}

void TUnk80195D1C::Unk7F1C7934()
{
    TUnk7F2402AC *pData = g_oTheApp.m_pUnk6C;
    TINT16 iTotal = 0;
    for (TINT i = 0; i < 4; i++) {
        TUINT16 uiValue = GetOld(i);
        iTotal += uiValue;
    }
    pData->m_aUnk00[0] = iTotal;
}

void TUnk80195D1C::Unk7F1C796C()
{
    m_aiOld[0] = g_oTheApp.m_pUnk6C->m_aUnk00[0];
}

void Unk7F0A2758(APlayerEntity *a_pPlayer, TINT a_iUnk) __asm__("fn_7F0A2758");

// The largest float (FLT_MAX), shared by many units.
extern const TFLOAT lbl_801984EC __asm__("lbl_801984EC");

// The player nearest a_rcPos on the ground, or TNULL; with a_bActive only
// the players whose Unk7F080388 holds.
APlayerEntity *TUnk80195D14::Unk7F1C6644(const TVector4 &a_rPos, TBOOL a_bActive)
{
    TFLOAT fClosest = lbl_801984EC;
    APlayerEntity *pClosest = TNULL;
    for (TINT i = 0; i < 4; i++) {
        if (m_apPlayers[i] == TNULL)
            continue;
        if (a_bActive && !m_apPlayers[i]->Unk7F080388())
            continue;
        TFLOAT fDistance = TVector4::DistanceSqXZ(m_apPlayers[i]->m_vTranslation, a_rPos);
        if (fDistance >= fClosest)
            continue;
        fClosest = fDistance;
        pClosest = m_apPlayers[i];
    }
    return pClosest;
}

// The squared ground distance from a_rcPos to the nearest player.
TFLOAT TUnk80195D14::Unk7F1C6710(const TVector4 &a_rcPos, TBOOL a_bActive)
{
    TFLOAT fClosest = lbl_801984EC;
    for (TINT i = 0; i < 4; i++) {
        if (m_apPlayers[i] == TNULL)
            continue;
        if (a_bActive && !m_apPlayers[i]->Unk7F080388())
            continue;
        TFLOAT fDistance = TVector4::DistanceSqXZ(m_apPlayers[i]->m_vTranslation, a_rcPos);
        if (fDistance >= fClosest)
            continue;
        fClosest = fDistance;
    }
    return fClosest;
}

// The nearest player within a_fMaxDistance (squared), or TNULL.
APlayerEntity *TUnk80195D14::Unk7F1C67D4(const TVector4 &a_rPosition, TBOOL a_bCheck81, TBOOL a_bCheck45,
                                         TFLOAT a_fMaxDistance)
{
    TFLOAT fClosest = lbl_801984EC;
    APlayerEntity *pClosest = TNULL;
    for (TINT i = 0; i < 4; i++) {
        if (m_apPlayers[i] == TNULL)
            continue;
        if (a_bCheck81 && !m_apPlayers[i]->Unk7F080388())
            continue;
        if (a_bCheck45 && m_apPlayers[i]->Unk7F084688())
            continue;
        TFLOAT fDistance = TVector4::DistanceSq(a_rPosition, m_apPlayers[i]->m_vTranslation);
        if (fDistance >= fClosest)
            continue;
        pClosest = m_apPlayers[i];
        fClosest = fDistance;
    }
    if (a_fMaxDistance >= fClosest)
        return pClosest;
    return TNULL;
}

// The player with the fewest claimed slots below a_iFewest (its index in
// *a_piIndex), or TNULL.
APlayerEntity *TUnk80195D14::Unk7F1C68D4(TBOOL a_bActive, TINT *a_piIndex, TINT a_iFewest)
{
    APlayerEntity *pFewest = TNULL;
    for (TINT i = 0; i <= 3; i++) {
        if (m_apPlayers[i] == TNULL)
            continue;
        if (a_bActive && !m_apPlayers[i]->Unk7F080388())
            continue;
        TINT iClaimed = m_aUnk60[i].Unk7F095B70();
        if (iClaimed >= a_iFewest)
            continue;
        a_iFewest = iClaimed;
        pFewest = m_apPlayers[i];
        if (a_piIndex)
            *a_piIndex = i;
    }
    return pFewest;
}

// TTRUE when all four players' Unk7F084688 holds.
TBOOL TUnk80195D14::Unk7F1C6B18()
{
    TBOOL bAll = TFALSE;
    if (m_apPlayers[2]->Unk7F084688() && m_apPlayers[3]->Unk7F084688() && m_apPlayers[0]->Unk7F084688() &&
        m_apPlayers[1]->Unk7F084688())
        bAll = TTRUE;
    return bAll;
}

// TFALSE when a player fails Unk7F084688 but passes Unk7F080388.
TBOOL TUnk80195D14::Unk7F1C6BE0()
{
    if ((!m_apPlayers[2]->Unk7F084688() && m_apPlayers[2]->Unk7F080388()) ||
        (!m_apPlayers[3]->Unk7F084688() && m_apPlayers[3]->Unk7F080388()) ||
        (!m_apPlayers[0]->Unk7F084688() && m_apPlayers[0]->Unk7F080388()) ||
        (!m_apPlayers[1]->Unk7F084688() && m_apPlayers[1]->Unk7F080388()))
        return TFALSE;
    return TTRUE;
}

TBOOL TUnk80195D14::Unk7F1C6D38()
{
    if (m_apPlayers[2]->Unk7F080388() || m_apPlayers[0]->Unk7F080388() || m_apPlayers[1]->Unk7F080388())
        return TFALSE;
    if (m_apPlayers[3]->Unk7F080388()) {
        if (m_apPlayers[3]->m_pUnk44C)
            return (TBOOL)m_apPlayers[3]->m_pUnk44C->Unk7F0803B8();
        return (TBOOL)m_apPlayers[3]->Unk7F0803B8();
    }
    return TTRUE;
}

static inline TBOOL HasUnk4E0(APlayerEntity *a_pPlayer)
{
    return a_pPlayer->m_pUnk4E0 != TNULL;
}

// TTRUE when a player has an entity at 0x4E0.
TBOOL TUnk80195D14::Unk7F1C6E40()
{
    TBOOL bAny = TFALSE;
    if (HasUnk4E0(m_apPlayers[2]) || HasUnk4E0(m_apPlayers[3]) || HasUnk4E0(m_apPlayers[0]) ||
        HasUnk4E0(m_apPlayers[1]))
        bAny = TTRUE;
    return bAny;
}

// The middle of the players: the average of their positions.
TVector4 &TUnk80195D14::Unk7F1C7134(TVector4 &a_rOut, TUnk80195D14 *a_pPlayers)
{
    TVector4 vSum = TVector4::VEC_ZERO;
    for (TINT i = 0; i < 4; i++) {
        APlayerEntity *pPlayer = a_pPlayers->m_apPlayers[i];
        if (pPlayer)
            vSum.Add(pPlayer->m_vTranslation);
    }
    vSum *= 0.25f;
    a_rOut = vSum;
    return a_rOut;
}

// The claim slot of player a_iPlayer nearest a_rcPos (-1 without that player).
TINT TUnk80195D14::Unk7F1C7450(TINT a_iPlayer, const TVector4 &a_rcPos)
{
    if (m_apPlayers[a_iPlayer] == TNULL)
        return -1;
    const TMatrix44 &mWorld = m_apPlayers[a_iPlayer]->Unk7F083F24();
    TFLOAT fClosest = lbl_801984EC;
    TINT iClosest = -1;
    TVector4 vSlot;
    for (TINT i = 0; i <= 3; i++) {
        vSlot = m_aUnk60[a_iPlayer].Unk7F095B20(i)->m_vUnk00;
        TMatrix44::RotateVector(vSlot, mWorld, vSlot);
        vSlot.Add(mWorld.GetTranslation());
        TFLOAT fDistance = TVector4::DistanceSq(a_rcPos, vSlot);
        if (fDistance >= fClosest)
            continue;
        fClosest = fDistance;
        iClosest = i;
    }
    return iClosest;
}

// Empty in the game (Unk7F1C6ED8 passes it which pair of players chose).
void TUnk80195D14::Unk7F1C6ED4(TINT a_iPair)
{
}

void TUnk80195D14::Unk7F1C6ED8(TINT a_iController, TINT a_iUnk3A0)
{
    if (a_iController == 5 || a_iUnk3A0 == 5)
        return;
    switch (a_iController) {
    case 0:
        if (a_iUnk3A0 == 1)
            Unk7F1C6ED4(1);
        else if (a_iUnk3A0 == 3)
            Unk7F1C6ED4(2);
        else
            Unk7F1C6ED4(0);
        break;
    case 1:
        if (a_iUnk3A0 == 0)
            Unk7F1C6ED4(1);
        else if (a_iUnk3A0 == 3)
            Unk7F1C6ED4(4);
        else
            Unk7F1C6ED4(3);
        break;
    case 3:
        if (a_iUnk3A0 == 0)
            Unk7F1C6ED4(2);
        else if (a_iUnk3A0 == 1)
            Unk7F1C6ED4(4);
        else
            Unk7F1C6ED4(5);
        break;
    case 2:
        if (a_iUnk3A0 == 0)
            Unk7F1C6ED4(0);
        else if (a_iUnk3A0 == 3)
            Unk7F1C6ED4(5);
        else
            Unk7F1C6ED4(3);
        break;
    }
    GetPlayer(a_iController)->Unk7F0A2E8C();
    GetPlayer(a_iUnk3A0)->Unk7F0A2E8C();
}

extern TFLOAT lbl_80195D18 __asm__("lbl_80195D18");

// Marks the AI nodes closest to a player (flag 0x80).
void TUnk80195D14::Unk7F1C7218(TINT a_iPlayer)
{
    if (!AAINetwork::IsSingletonCreated())
        return;
    APlayerEntity *pPlayer = m_apPlayers[a_iPlayer];
    if (pPlayer == TNULL)
        return;
    AAINetwork::ClosestNodes &rNodes =
        AAINetwork::GetSingleton()->GetClosestNodes2(pPlayer->m_vTranslation, 5, lbl_80195D18, 0xFF);
    AAINetwork::ClosestNodes::Iterator it;
    AAINetwork::ClosestNodes::Iterator itEnd;
    itEnd = rNodes.End();
    for (it = rNodes.Begin(); it != itEnd; ++it)
        it.Value().pNode->SetFlag(0x80);
}

void TUnk80195D14::Unk7F1C7568()
{
    for (TINT i = 0; i <= 3; i++) {
        if (m_apPlayers[i] != TNULL)
            m_apPlayers[i]->FindComponent<APlayerInputComponent>()->Unk7F0BC4B0();
    }
}

// Passes an input event to the input component of the player whose
// controller sent it.
TBOOL TUnk80195D14::Unk7F1C653C(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    TInputDevice *pSource = a_pEvent->m_pSource;
    for (TINT i = 0; i <= 3; i++) {
        if (pSource == (TInputDevice *)m_aiControllers[i])
            return m_apPlayers[i]->FindComponent<APlayerInputComponent>()->Unk7F0BBD40(
                a_iCommand, const_cast<TInputInterface::InputEvent *>(a_pEvent));
    }
    return TFALSE;
}

void TUnk80195D14::Unk7F1C63F8(TFLOAT a_fDeltaTime)
{
    if (TUnk801956B4::IsSingletonCreated() != TTRUE || TUnk801956B4::GetSingleton()->m_iUnkEC != 0)
        return;
    for (TINT i = 0; i <= 3; i++)
        m_aUnk60[i].Unk7F095B2C(a_fDeltaTime);
    m_Unk2B0.Unk7F1DF8B0();
    m_fUnk2E4 -= a_fDeltaTime;
    if (m_fUnk2E4 > 0.2f)
        return;
    Unk7F1C7218(m_iUnk2E0);
    m_iUnk2E0++;
    if (m_iUnk2E0 > 3)
        m_iUnk2E0 = 0;
    m_fUnk2E4 = 0.2f;
}

TBOOL TUnk80195D14::Unk7F1C64D0()
{
    for (TINT i = 0; i <= 3; i++) {
        if (m_apPlayers[i]->Unk7F080388() == TTRUE)
            return TTRUE;
    }
    return TFALSE;
}

void TUnk80195D14::Unk7F1C5D64(TInputDevice *a_pDevice, TINT a_iPlayer, TINT a_iSlot, TINT a_iUnk18)
{
    TVector4 vPosition;
    if (m_apPlayers[a_iPlayer]->Unk7F0A6A28(vPosition) == 2)
        return;
    m_apPlayers[a_iPlayer]->Unk7F0A7040(a_iSlot);
    m_aiUnk2A0[a_iSlot] = 1;
    m_apPlayers[a_iPlayer]->Unk7F084118(vPosition);
    m_apPlayers[a_iPlayer]->Unk7F09FC4C(1);
    m_aDevices[a_iPlayer].m_iUnk4 = TUnk801956A0::ms_pSingleton->Unk7F027DA0Dev(a_pDevice);
    m_aDevices[a_iPlayer].m_iUnk0 = TUnk801956A0::ms_pSingleton->Unk7F027DA8(a_pDevice);
    m_aUnk2DC[a_iUnk18] = a_iPlayer;
    m_aiControllers[a_iPlayer] = (TINT)a_pDevice;
    m_Unk2B0.Unk7F1DF754(a_iPlayer, m_apPlayers[a_iPlayer], a_iUnk18);
}

static inline TINT MakeColour(TINT a_iR, TINT a_iG, TINT a_iB, TINT a_iA)
{
    return (a_iR << 24) | (a_iG << 16) | (a_iB << 8) | a_iA;
}

// Near miss: same instructions, but the original keeps one more saved
// register and one fewer stack slot (decomp-permuter only gets closer with
// an empty loop after SetNumElements).
TUnk80195D14::TUnk80195D14()
    : m_iUnk2E0(0)
    , m_fUnk2E4(0.2f)
    , m_vecUnk2F0(TVector4::VEC_ZERO)
    , m_aColours(0, 4)
{
    TUnk8019565C00 *pHud = TUnk8019565C::ms_pSingleton->m_pUnk00;
    m_aColours.SetNumElements(4);
    m_aColours[0] = MakeColour((TINT)(pHud->m_aafPlayerColours[0][0] * 255.0f),
                               (TINT)(pHud->m_aafPlayerColours[0][1] * 255.0f),
                               (TINT)(pHud->m_aafPlayerColours[0][2] * 255.0f), 0xFF);
    m_aColours[1] = MakeColour((TINT)(pHud->m_aafPlayerColours[1][0] * 255.0f),
                               (TINT)(pHud->m_aafPlayerColours[1][1] * 255.0f),
                               (TINT)(pHud->m_aafPlayerColours[1][2] * 255.0f), 0xFF);
    m_aColours[2] = MakeColour((TINT)(pHud->m_aafPlayerColours[2][0] * 255.0f),
                               (TINT)(pHud->m_aafPlayerColours[2][1] * 255.0f),
                               (TINT)(pHud->m_aafPlayerColours[2][2] * 255.0f), 0xFF);
    m_aColours[3] = MakeColour((TINT)(pHud->m_aafPlayerColours[3][0] * 255.0f),
                               (TINT)(pHud->m_aafPlayerColours[3][1] * 255.0f),
                               (TINT)(pHud->m_aafPlayerColours[3][2] * 255.0f), 0xFF);
    TUtil::MemSet(&m_apPlayers[0], 0, sizeof(m_apPlayers));
    TUtil::MemSet(&m_aiControllers[0], 0, sizeof(m_aiControllers));
    TUtil::MemSet(&m_aDevices[0], 0, sizeof(m_aDevices));
    TUtil::MemSet(&m_aiUnk44[0], 0, sizeof(m_aiUnk44));
    TUtil::MemSet(&m_aiUnk2A0[0], 0, sizeof(m_aiUnk2A0));
    for (TINT i = 0; i < 4; i++)
        m_aUnk2DC[i] = 4;
    for (TINT i = 0; i < 4; i++)
        m_aiUnk2A0[i] = 0;
}

// Before the players go, tells TUnk801956B4 which device, character and
// slot each one in play had.
TUnk80195D14::~TUnk80195D14()
{
    for (TINT i = 0; i <= 3; i++) {
        if (m_apPlayers[i]->Unk7F080388() == TTRUE) {
            TINT iCharacter = GetPlayer(i)->m_iUnk314;
            TUINT8 uiSlot = FindUnk2DC(i);
            TUnkCommand oCommand = TUnk801956A0::ms_pSingleton->Unk7F027BF4((TInputDevice *)m_aiControllers[i]);
            TUnk801956B4::GetSingleton()->Unk7F02EA28(&oCommand, i, iCharacter, uiSlot);
        }
    }
}

// Near miss: the original keeps the 0 it stores in the input component's
// 0x64 in a saved register set before the loop (li r20,0).
TBOOL TUnk80195D14::Unk7F1C5B08(TInputDevice *a_pDevice)
{
    for (TINT i = 0; i < 4; i++) {
        if (m_aiControllers[i] == (TINT)a_pDevice)
            return TFALSE;
    }
    for (TINT i = 0; i <= 3; i++) {
        if (m_apPlayers[i] == TNULL || m_apPlayers[i]->Unk7F080388())
            continue;
        TVector4 vPosition;
        if (m_apPlayers[i]->Unk7F0A6A28(vPosition) == 2)
            continue;
        TUINT8 uiSlot = ClaimUnk2DC(i);
        m_apPlayers[i]->Unk7F0A7040(ms_pSingleton->Unk7F1C6A7C());
        m_apPlayers[i]->Unk7F084118(vPosition);
        m_apPlayers[i]->Unk7F09FC4C(1);
        m_apPlayers[i]->FindComponent<APlayerInputComponent>()->m_iUnk64 = 0;
        m_aDevices[i].m_iUnk4 = TUnk801956A0::ms_pSingleton->Unk7F027DA0Dev(a_pDevice);
        m_aDevices[i].m_iUnk0 = TUnk801956A0::ms_pSingleton->Unk7F027DA8(a_pDevice);
        m_aiControllers[i] = (TINT)a_pDevice;
        m_Unk2B0.Unk7F1DF754(i, m_apPlayers[i], uiSlot);
        m_Unk2B0.Unk7F1DFDFC(m_apPlayers[i], 1);
        return TTRUE;
    }
    return TFALSE;
}

void TUnk80195D14::Unk7F1C5EB0(TINT a_iIndex)
{
    TINT iCharacter = m_apPlayers[a_iIndex]->m_iUnk314;
    m_apPlayers[a_iIndex]->FindComponent<APlayerInputComponent>()->m_iUnk64 = 0;
    m_apPlayers[a_iIndex]->Unk7F09FC4C(0);
    if (iCharacter != 4)
        TUnk80195D1C::ms_pSingleton->Unk7F1C7808(iCharacter);
    Unk7F1C6AD0(GetPlayer(a_iIndex)->m_iUnk314);
    m_apPlayers[a_iIndex]->Unk7F0A7040(4);
    m_aDevices[a_iIndex].m_iUnk0 = -1;
    m_aDevices[a_iIndex].m_iUnk4 = -1;
    m_aiControllers[a_iIndex] = 0;
    m_Unk2B0.Unk7F1DF864(a_iIndex);
    ReplaceUnk2DC(a_iIndex, 4);
}

void TUnk80195D14::Unk7F1C6110(TINT a_iFrom, TINT a_iTo)
{
    if (a_iFrom == a_iTo)
        return;
    if (m_apPlayers[a_iTo]->FindComponent<AAISchedule>()->m_iUnk10 == 0) {
        ASoundManager::ms_pSingleton->Unk7F03CBE8(1);
        return;
    }
    if (m_apPlayers[a_iTo]->Unk7F084688() == 1 || m_apPlayers[a_iTo] == TNULL ||
        m_apPlayers[a_iTo]->Unk7F080388() != TFALSE)
        return;
    TVector4 vPosition;
    if (m_apPlayers[a_iTo]->Unk7F0A6A28(vPosition) == 2) {
        ASoundManager::ms_pSingleton->Unk7F03CBE8(1);
        return;
    }
    m_apPlayers[a_iTo]->Unk7F084118(vPosition);
    m_apPlayers[a_iFrom]->Unk7F09FC4C(0);
    TINT iCharacter = GetPlayer(a_iFrom)->m_iUnk314;
    m_apPlayers[a_iFrom]->Unk7F0A7040(GetPlayer(a_iTo)->m_iUnk314);
    TUINT8 uiSlot = FindUnk2DC(a_iFrom);
    m_apPlayers[a_iTo]->Unk7F0A7040(iCharacter);
    m_apPlayers[a_iTo]->Unk7F09FC4C(1);
    m_aiControllers[a_iTo] = m_aiControllers[a_iFrom];
    m_aiControllers[a_iFrom] = 0;
    m_aDevices[a_iTo].m_iUnk0 = m_aDevices[a_iFrom].m_iUnk0;
    m_aDevices[a_iTo].m_iUnk4 = m_aDevices[a_iFrom].m_iUnk4;
    m_aDevices[a_iFrom].m_iUnk0 = -1;
    m_aDevices[a_iFrom].m_iUnk4 = -1;
    m_Unk2B0.Unk7F1DF864(a_iFrom);
    ReplaceUnk2DC(a_iFrom, a_iTo);
    m_Unk2B0.Unk7F1DF754(a_iTo, m_apPlayers[a_iTo], uiSlot);
}

TBOOL TUnk80195D14::Unk7F1C708C(TINT a_iController, TINT a_iUnk3A0)
{
    if (a_iController == 5 || a_iUnk3A0 == 5)
        return TFALSE;
    return m_apPlayers[a_iController]->m_iUnk3A0 == a_iUnk3A0;
}

void TUnk80195D14::Unk7F1C70C4()
{
    for (TINT i = 0; i < 4; i++) {
        APlayerEntity *pPlayer = m_apPlayers[i];
        if (pPlayer != TNULL && !pPlayer->Unk7F080388())
            m_apPlayers[i]->m_oComponents.m_pBehaviour->Unk7F0B1CB0();
    }
}

TBOOL TUnk80195D14::Unk7F1C7358()
{
    TBOOL bAny = TFALSE;
    for (TINT i = 0; i < 4; i++) {
        if (m_apPlayers[i]->Unk7F084688()) {
            Unk7F0A2758(m_apPlayers[i], 0);
            bAny = TTRUE;
        }
    }
    return bAny;
}

APlayerEntity *TUnk80195D14::Unk7F1C73CC()
{
    for (TINT i = 0; i < 4; i++) {
        APlayerEntity *pPlayer = m_apPlayers[i];
        if (pPlayer != TNULL && pPlayer->Unk7F080388())
            return m_apPlayers[i];
    }
    return TNULL;
}

TINT TUnk80195D14::Unk7F1C7440(TINT a_iCharacter)
{
    // The element's address first (as an inline accessor returning a
    // reference would): the indexed load then takes the base first.
    TINT *p = &m_aColours[a_iCharacter];
    return *p;
}

void TUnk80195D14::Unk7F1C7650()
{
    for (TINT i = 0; i < 4; i++) {
        APlayerEntity *pPlayer = m_apPlayers[i];
        if (pPlayer != TNULL)
            pPlayer->Unk7F082B5C(0.1f);
    }
}

#include "game/TUnk801956A0.h"

void TUnk80195D14::Unk7F1C6060(TINT a_iIndex, TInputDevice *a_pDevice)
{
    if (a_iIndex != 5) {
        if (a_pDevice != TNULL) {
            m_aDevices[a_iIndex].m_iUnk4 = TUnk801956A0::ms_pSingleton->Unk7F027DA0Dev(a_pDevice);
            m_aDevices[a_iIndex].m_iUnk0 = TUnk801956A0::ms_pSingleton->Unk7F027DA8(a_pDevice);
        } else {
            m_aDevices[a_iIndex].m_iUnk4 = -1;
            m_aDevices[a_iIndex].m_iUnk0 = -1;
        }
        m_aiControllers[a_iIndex] = (TINT)a_pDevice;
    }
}

#include "toshi/TMath.h"

void TUnk80195D1C::Unk7F1C7808(TINT a_iIndex)
{
    TINT iTotal = m_aiOld[a_iIndex];
    TINT iPlayers = TUnk80195D14::ms_pSingleton->Unk7F1C6A0C();
    TBOOL bGaveRest = TFALSE;
    TINT iShare = TMath::FloorToInt((TFLOAT)iTotal / (TFLOAT)iPlayers);
    TINT iRest = iTotal - iShare * iPlayers;
    for (TINT i = 0; i < 4; i++) {
        APlayerEntity *pPlayer = TUnk80195D14::ms_pSingleton->Unk7F1C6AEC(i);
        if (pPlayer != TNULL && pPlayer->Unk7F080388()) {
            m_aiOld[i] += iShare;
            if (!bGaveRest) {
                m_aiOld[i] += iRest;
                bGaveRest = TTRUE;
            }
            TMath::Clip(m_aiOld[a_iIndex], 0, 999);
        }
    }
    m_aiOld[a_iIndex] = 0;
}
