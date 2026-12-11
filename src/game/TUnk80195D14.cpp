// Unit 0x7F1C55BC-0x7F1C76B4: TUnk80195D14.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "toshi/TArray.h"
#include "game/TUnk80195918.h"
#include "game/TUnk80195960.h"
#include "game/AApplication.h"
#include "game/TUnk7F1C27E4.h"
#include "game/TUnk7F1C2928.h"
#include "game/TUnk80195D08.h"
#include "game/APlayerEntity.h"
#include "game/APlayerBehaviour.h"
#include "game/TUnk80195D14.h"
#include "game/AAINetwork.h"
#include "game/TUnk801956B4.h"
#include "game/ASoundManager.h"
#include "game/AAISchedule.h"
#include "game/TUnk8019565C.h"
#include "game/APlayerInputComponent.h"
#include "game/TUnk80195D0C.h"
#include "game/TUnk8019599C.h"
#include "toshi/TStringManager.h"
#include "game/TUnk80195D1C.h"
#include "toshi/TUtil.h"
#include "game/TUnk801956A0.h"
#include "toshi/TMath.h"

static inline TBOOL HasUnk4E0(APlayerEntity *a_pPlayer)
{
    return a_pPlayer->m_pUnk4E0 != TNULL;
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
        m_apPlayers[i]->FindComponent<APlayerInputComponent>()->SetUnk64(0);
        m_aDevices[i].m_iUnk4 = TUnk801956A0::ms_pSingleton->Unk7F027DA0Dev(a_pDevice);
        m_aDevices[i].m_iUnk0 = TUnk801956A0::ms_pSingleton->Unk7F027DA8(a_pDevice);
        m_aiControllers[i] = (TINT)a_pDevice;
        m_Unk2B0.Unk7F1DF754(i, m_apPlayers[i], uiSlot);
        m_Unk2B0.Unk7F1DFDFC(m_apPlayers[i], 1);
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

void TUnk80195D14::Unk7F1C60F4(TINT a_iValue)
{
    if (a_iValue != 5) {
        m_aiControllers[a_iValue] = 0;
    }
}

void Unk7F0A2758(APlayerEntity *a_pPlayer, TINT a_iUnk) __asm__("fn_7F0A2758");

// The largest float (FLT_MAX), shared by many units.
extern const TFLOAT lbl_801984EC __asm__("lbl_801984EC");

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

extern TFLOAT lbl_80195D18 __asm__("lbl_80195D18");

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

// TTRUE when a player has an entity at 0x4E0.
TBOOL TUnk80195D14::Unk7F1C6E40()
{
    TBOOL bAny = TFALSE;
    if (HasUnk4E0(m_apPlayers[2]) || HasUnk4E0(m_apPlayers[3]) || HasUnk4E0(m_apPlayers[0]) ||
        HasUnk4E0(m_apPlayers[1]))
        bAny = TTRUE;
    return bAny;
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

// The middle of the players: the average of their positions.
TVector4 TUnk80195D14::Unk7F1C7134()
{
    TVector4 vSum = TVector4::VEC_ZERO;
    for (TINT i = 0; i < 4; i++) {
        APlayerEntity *pPlayer = m_apPlayers[i];
        if (pPlayer)
            vSum.Add(pPlayer->m_vTranslation);
    }
    vSum *= 0.25f;
    return vSum;
}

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

void TUnk80195D14::Unk7F1C7568()
{
    for (TINT i = 0; i <= 3; i++) {
        if (m_apPlayers[i] != TNULL)
            m_apPlayers[i]->FindComponent<APlayerInputComponent>()->Unk7F0BC4B0();
    }
}

void TUnk80195D14::Unk7F1C7650()
{
    for (TINT i = 0; i < 4; i++) {
        APlayerEntity *pPlayer = m_apPlayers[i];
        if (pPlayer != TNULL)
            pPlayer->Unk7F082B5C(0.1f);
    }
}
