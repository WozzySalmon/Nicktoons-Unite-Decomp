// Unit 0x7F1C55BC-0x7F1C76B4: APlayerManager.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "toshi/TArray.h"
#include "game/ALevelWorldView.h"
#include "game/ACameraController.h"
#include "game/AApplication.h"
#include "game/AAIScheduleManager.h"
#include "game/AAITargetRegistry.h"
#include "game/ASubquestItemManager.h"
#include "game/APlayerEntity.h"
#include "game/APlayerBehaviour.h"
#include "game/APlayerManager.h"
#include "game/AAINetwork.h"
#include "game/AJoinManager.h"
#include "game/ASoundManager.h"
#include "game/AAISchedule.h"
#include "game/AHudData.h"
#include "game/APlayerInputComponent.h"
#include "game/ALivesManager.h"
#include "game/AGameplayData.h"
#include "toshi/TStringManager.h"
#include "game/ATokenManager.h"
#include "toshi/TUtil.h"
#include "game/AInputDeviceManager.h"
#include "toshi/TMath.h"
#include "toshi/TColor.h"

static inline TBOOL HasChains(APlayerEntity *a_pPlayer)
{
    return a_pPlayer->m_pChains != TNULL;
}

APlayerManager::APlayerManager()
    : m_iMarkedPlayer(0)
    , m_fMarkTime(0.2f)
    , m_vSpawnPosition(TVector4::VEC_ZERO)
    , m_aColours(0, 4)
{
    AHudBarData *pHud = AHudData::ms_pSingleton->m_pBars;
    m_aColours.SetNumElements(4);
    m_aColours[0] = Unk7F211480Colour(pHud->m_aafPlayerColours[0][0], pHud->m_aafPlayerColours[0][1],
                                      pHud->m_aafPlayerColours[0][2], 1.0f);
    m_aColours[1] = Unk7F211480Colour(pHud->m_aafPlayerColours[1][0], pHud->m_aafPlayerColours[1][1],
                                      pHud->m_aafPlayerColours[1][2], 1.0f);
    m_aColours[2] = Unk7F211480Colour(pHud->m_aafPlayerColours[2][0], pHud->m_aafPlayerColours[2][1],
                                      pHud->m_aafPlayerColours[2][2], 1.0f);
    m_aColours[3] = Unk7F211480Colour(pHud->m_aafPlayerColours[3][0], pHud->m_aafPlayerColours[3][1],
                                      pHud->m_aafPlayerColours[3][2], 1.0f);
    TUtil::MemSet(&m_apPlayers[0], 0, sizeof(m_apPlayers));
    TUtil::MemSet(&m_aiControllers[0], 0, sizeof(m_aiControllers));
    TUtil::MemSet(&m_aDevices[0], 0, sizeof(m_aDevices));
    TUtil::MemSet(&m_aiUnk44[0], 0, sizeof(m_aiUnk44));
    TUtil::MemSet(&m_aiColourSlots[0], 0, sizeof(m_aiColourSlots));
    for (TINT i = 0; i < 4; i++)
        m_aJoinOrder[i] = 4;
    for (TINT i = 0; i < 4; i++)
        m_aiColourSlots[i] = 0;
}

// Before the players go, tells AJoinManager which device, character and
// slot each one in play had.
APlayerManager::~APlayerManager()
{
    for (TINT i = 0; i <= 3; i++) {
        if (m_apPlayers[i]->IsPlayerControlled() == TTRUE) {
            TINT iCharacter = GetPlayer(i)->m_iCharacterId;
            TUINT8 uiSlot = FindUnk2DC(i);
            ADeviceCommand oCommand = AInputDeviceManager::ms_pSingleton->GetCommandFor((TInputDevice *)m_aiControllers[i]);
            AJoinManager::GetSingleton()->SetJoinedValues(&oCommand, i, iCharacter, uiSlot);
        }
    }
}

void APlayerManager::SetPlayers(APlayerEntity *a_pUnk0, APlayerEntity *a_pUnk1, APlayerEntity *a_pUnk2,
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

TBOOL APlayerManager::AssignDevice(TInputDevice *a_pDevice)
{
    for (TINT i = 0; i < 4; i++) {
        if (m_aiControllers[i] == (TINT)a_pDevice)
            return TFALSE;
    }
    for (TINT i = 0; i <= 3; i++) {
        if (m_apPlayers[i] == TNULL || m_apPlayers[i]->IsPlayerControlled())
            continue;
        TVector4 vPosition;
        if (m_apPlayers[i]->FindRegroupPosition(vPosition) == 2)
            continue;
        TUINT8 uiSlot = ClaimUnk2DC(i);
        m_apPlayers[i]->SetCharacterId(ms_pSingleton->TakeColourSlot());
        m_apPlayers[i]->SetPosition(vPosition);
        m_apPlayers[i]->SetHumanControlled(1);
        m_apPlayers[i]->FindComponent<APlayerInputComponent>()->SetUnk64(0);
        m_aDevices[i].m_iSubPort = AInputDeviceManager::ms_pSingleton->Unk7F027DA0Dev(a_pDevice);
        m_aDevices[i].m_iPort = AInputDeviceManager::ms_pSingleton->GetPortOf(a_pDevice);
        m_aiControllers[i] = (TINT)a_pDevice;
        m_oColourMarkers.SetFollowed(i, m_apPlayers[i], uiSlot);
        m_oColourMarkers.ShowFor(m_apPlayers[i], 1);
        return TTRUE;
    }
    return TFALSE;
}

void APlayerManager::JoinPlayer(TInputDevice *a_pDevice, TINT a_iPlayer, TINT a_iSlot, TINT a_iUnk18)
{
    TVector4 vPosition;
    if (m_apPlayers[a_iPlayer]->FindRegroupPosition(vPosition) == 2)
        return;
    m_apPlayers[a_iPlayer]->SetCharacterId(a_iSlot);
    m_aiColourSlots[a_iSlot] = 1;
    m_apPlayers[a_iPlayer]->SetPosition(vPosition);
    m_apPlayers[a_iPlayer]->SetHumanControlled(1);
    m_aDevices[a_iPlayer].m_iSubPort = AInputDeviceManager::ms_pSingleton->Unk7F027DA0Dev(a_pDevice);
    m_aDevices[a_iPlayer].m_iPort = AInputDeviceManager::ms_pSingleton->GetPortOf(a_pDevice);
    m_aJoinOrder[a_iUnk18] = a_iPlayer;
    m_aiControllers[a_iPlayer] = (TINT)a_pDevice;
    m_oColourMarkers.SetFollowed(a_iPlayer, m_apPlayers[a_iPlayer], a_iUnk18);
}

void APlayerManager::OnDeviceRemoved(TInputDeviceController *a_pController)
{
    TINT i = 0;
    do {
        if (m_aiControllers[i] == (TINT)a_pController) {
            ReleasePlayer(i);
            break;
        }
        i++;
    } while (i <= 3);
}

void APlayerManager::ReleasePlayer(TINT a_iIndex)
{
    TINT iCharacter = m_apPlayers[a_iIndex]->m_iCharacterId;
    m_apPlayers[a_iIndex]->FindComponent<APlayerInputComponent>()->m_iGrabbed = 0;
    m_apPlayers[a_iIndex]->SetHumanControlled(0);
    if (iCharacter != 4)
        ATokenManager::ms_pSingleton->ShareTokens(iCharacter);
    FreeColourSlot(GetPlayer(a_iIndex)->m_iCharacterId);
    m_apPlayers[a_iIndex]->SetCharacterId(4);
    m_aDevices[a_iIndex].m_iPort = -1;
    m_aDevices[a_iIndex].m_iSubPort = -1;
    m_aiControllers[a_iIndex] = 0;
    m_oColourMarkers.ClearSlot(a_iIndex);
    ReplaceUnk2DC(a_iIndex, 4);
}

void APlayerManager::SetController(TINT a_iIndex, TInputDevice *a_pDevice)
{
    if (a_iIndex != 5) {
        if (a_pDevice != TNULL) {
            m_aDevices[a_iIndex].m_iSubPort = AInputDeviceManager::ms_pSingleton->Unk7F027DA0Dev(a_pDevice);
            m_aDevices[a_iIndex].m_iPort = AInputDeviceManager::ms_pSingleton->GetPortOf(a_pDevice);
        } else {
            m_aDevices[a_iIndex].m_iSubPort = -1;
            m_aDevices[a_iIndex].m_iPort = -1;
        }
        m_aiControllers[a_iIndex] = (TINT)a_pDevice;
    }
}

void APlayerManager::ClearController(TINT a_iValue)
{
    if (a_iValue != 5) {
        m_aiControllers[a_iValue] = 0;
    }
}

void Respawn(APlayerEntity *a_pPlayer, TINT a_iUnk) __asm__("Respawn__13APlayerEntityP14ANTWorldEntity");

// The largest float (FLT_MAX), shared by many units.
extern const TFLOAT g_fMaxFloat __asm__("g_fMaxFloat");

void APlayerManager::SwapPlayer(TINT a_iFrom, TINT a_iTo)
{
    if (a_iFrom == a_iTo)
        return;
    if (m_apPlayers[a_iTo]->FindComponent<AAISchedule>()->m_iEnabled == 0) {
        ASoundManager::ms_pSingleton->PlayCue(1);
        return;
    }
    if (m_apPlayers[a_iTo]->IsDead() == 1 || m_apPlayers[a_iTo] == TNULL ||
        m_apPlayers[a_iTo]->IsPlayerControlled() != TFALSE)
        return;
    TVector4 vPosition;
    if (m_apPlayers[a_iTo]->FindRegroupPosition(vPosition) == 2) {
        ASoundManager::ms_pSingleton->PlayCue(1);
        return;
    }
    m_apPlayers[a_iTo]->SetPosition(vPosition);
    m_apPlayers[a_iFrom]->SetHumanControlled(0);
    TINT iCharacter = GetPlayer(a_iFrom)->m_iCharacterId;
    m_apPlayers[a_iFrom]->SetCharacterId(GetPlayer(a_iTo)->m_iCharacterId);
    TUINT8 uiSlot = FindUnk2DC(a_iFrom);
    m_apPlayers[a_iTo]->SetCharacterId(iCharacter);
    m_apPlayers[a_iTo]->SetHumanControlled(1);
    m_aiControllers[a_iTo] = m_aiControllers[a_iFrom];
    m_aiControllers[a_iFrom] = 0;
    m_aDevices[a_iTo].m_iPort = m_aDevices[a_iFrom].m_iPort;
    m_aDevices[a_iTo].m_iSubPort = m_aDevices[a_iFrom].m_iSubPort;
    m_aDevices[a_iFrom].m_iPort = -1;
    m_aDevices[a_iFrom].m_iSubPort = -1;
    m_oColourMarkers.ClearSlot(a_iFrom);
    ReplaceUnk2DC(a_iFrom, a_iTo);
    m_oColourMarkers.SetFollowed(a_iTo, m_apPlayers[a_iTo], uiSlot);
}

void APlayerManager::Update(TFLOAT a_fDeltaTime)
{
    if (AJoinManager::IsSingletonCreated() != TTRUE || AJoinManager::GetSingleton()->m_iJoinMode != 0)
        return;
    for (TINT i = 0; i <= 3; i++)
        m_aAttackSlots[i].UpdateSlots(a_fDeltaTime);
    m_oColourMarkers.Update();
    m_fMarkTime -= a_fDeltaTime;
    if (m_fMarkTime > 0.2f)
        return;
    MarkClosestNodes(m_iMarkedPlayer);
    m_iMarkedPlayer++;
    if (m_iMarkedPlayer > 3)
        m_iMarkedPlayer = 0;
    m_fMarkTime = 0.2f;
}

TBOOL APlayerManager::IsAnyControlled()
{
    for (TINT i = 0; i <= 3; i++) {
        if (m_apPlayers[i]->IsPlayerControlled() == TTRUE)
            return TTRUE;
    }
    return TFALSE;
}

// Passes an input event to the input component of the player whose
// controller sent it.
TBOOL APlayerManager::ProcessInput(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    TInputDevice *pSource = a_pEvent->m_pSource;
    for (TINT i = 0; i <= 3; i++) {
        if (pSource == (TInputDevice *)m_aiControllers[i])
            return m_apPlayers[i]->FindComponent<APlayerInputComponent>()->HandleDoodad(
                a_iCommand, const_cast<TInputInterface::InputEvent *>(a_pEvent));
    }
    return TFALSE;
}

// The player nearest a_rcPos on the ground, or TNULL; with a_bActive only
// the players whose IsPlayerControlled holds.
APlayerEntity *APlayerManager::GetClosestPlayer(const TVector4 &a_rPos, TBOOL a_bActive)
{
    TFLOAT fClosest = g_fMaxFloat;
    APlayerEntity *pClosest = TNULL;
    for (TINT i = 0; i < 4; i++) {
        if (m_apPlayers[i] == TNULL)
            continue;
        if (a_bActive && !m_apPlayers[i]->IsPlayerControlled())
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
TFLOAT APlayerManager::GetClosestPlayerDistanceSq(const TVector4 &a_rcPos, TBOOL a_bActive)
{
    TFLOAT fClosest = g_fMaxFloat;
    for (TINT i = 0; i < 4; i++) {
        if (m_apPlayers[i] == TNULL)
            continue;
        if (a_bActive && !m_apPlayers[i]->IsPlayerControlled())
            continue;
        TFLOAT fDistance = TVector4::DistanceSqXZ(m_apPlayers[i]->m_vTranslation, a_rcPos);
        if (fDistance >= fClosest)
            continue;
        fClosest = fDistance;
    }
    return fClosest;
}

// The nearest player within a_fMaxDistance (squared), or TNULL.
APlayerEntity *APlayerManager::GetClosestPlayerWithin(const TVector4 &a_rPosition, TBOOL a_bCheck81, TBOOL a_bCheck45,
                                         TFLOAT a_fMaxDistance)
{
    TFLOAT fClosest = g_fMaxFloat;
    APlayerEntity *pClosest = TNULL;
    for (TINT i = 0; i < 4; i++) {
        if (m_apPlayers[i] == TNULL)
            continue;
        if (a_bCheck81 && !m_apPlayers[i]->IsPlayerControlled())
            continue;
        if (a_bCheck45 && m_apPlayers[i]->IsDead())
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
APlayerEntity *APlayerManager::GetLeastFollowedPlayer(TBOOL a_bActive, TINT *a_piIndex, TINT a_iFewest)
{
    APlayerEntity *pFewest = TNULL;
    for (TINT i = 0; i <= 3; i++) {
        if (m_apPlayers[i] == TNULL)
            continue;
        if (a_bActive && !m_apPlayers[i]->IsPlayerControlled())
            continue;
        TINT iClaimed = m_aAttackSlots[i].GetNumTaken();
        if (iClaimed >= a_iFewest)
            continue;
        a_iFewest = iClaimed;
        pFewest = m_apPlayers[i];
        if (a_piIndex)
            *a_piIndex = i;
    }
    return pFewest;
}

TINT APlayerManager::GetCharacterOfController(TINT a_iController)
{
    for (TINT i = 0; i < 4; i++) {
        if (m_aiControllers[i] == a_iController)
            return m_apPlayers[i]->m_iCharacterId;
    }
    return 4;
}

TINT APlayerManager::GetPlayerIndex(void *a_pController)
{
    if (a_pController != TNULL) {
        for (TINT i = 0; i < 4; i++) {
            if (m_aiControllers[i] == (TINT)a_pController)
                return m_apPlayers[i]->m_iPlayerIndex;
        }
    }
    return 5;
}

TUINT APlayerManager::GetNumControlled()
{
    TINT iCount = 0;
    for (TINT i = 0; i < 4; i++) {
        APlayerEntity *pPlayer = m_apPlayers[i];
        if (pPlayer != TNULL && pPlayer->IsPlayerControlled())
            iCount++;
    }
    return iCount;
}

TINT APlayerManager::TakeColourSlot()
{
    TINT iSlot = 0;
    if (m_aiColourSlots[0] != 0) {
        do {
            iSlot++;
            if (iSlot > 3)
                break;
        } while (m_aiColourSlots[iSlot] != 0);
    }
    if (iSlot == 4)
        return 4;
    m_aiColourSlots[iSlot] = 1;
    return iSlot;
}

extern TFLOAT g_fPlayerNodeRadius __asm__("g_fPlayerNodeRadius");

void APlayerManager::FreeColourSlot(TINT a_iSlot)
{
    if (a_iSlot != 4) {
        m_aiColourSlots[a_iSlot] = 0;
    }
}

APlayerEntity *APlayerManager::FindByCharacter(TINT a_iId)
{
    for (TINT i = 0; i < 4; i++) {
        if (a_iId == m_apPlayers[i]->m_iCharacterId)
            return m_apPlayers[i];
    }
    return TNULL;
}

// TTRUE when all four players' IsDead holds.
TBOOL APlayerManager::AreAllDead()
{
    TBOOL bAll = TFALSE;
    if (m_apPlayers[2]->IsDead() && m_apPlayers[3]->IsDead() && m_apPlayers[0]->IsDead() &&
        m_apPlayers[1]->IsDead())
        bAll = TTRUE;
    return bAll;
}

// TFALSE when a player fails IsDead but passes IsPlayerControlled.
TBOOL APlayerManager::AreAllControlledDead()
{
    if ((!m_apPlayers[2]->IsDead() && m_apPlayers[2]->IsPlayerControlled()) ||
        (!m_apPlayers[3]->IsDead() && m_apPlayers[3]->IsPlayerControlled()) ||
        (!m_apPlayers[0]->IsDead() && m_apPlayers[0]->IsPlayerControlled()) ||
        (!m_apPlayers[1]->IsDead() && m_apPlayers[1]->IsPlayerControlled()))
        return TFALSE;
    return TTRUE;
}

TBOOL APlayerManager::IsOnlyDannyPossessing()
{
    if (m_apPlayers[2]->IsPlayerControlled() || m_apPlayers[0]->IsPlayerControlled() || m_apPlayers[1]->IsPlayerControlled())
        return TFALSE;
    if (m_apPlayers[3]->IsPlayerControlled()) {
        if (m_apPlayers[3]->m_pPossessedCharacter)
            return (TBOOL)m_apPlayers[3]->m_pPossessedCharacter->GetPhasedOut();
        return (TBOOL)m_apPlayers[3]->GetPhasedOut();
    }
    return TTRUE;
}

// TTRUE when a player has an entity at 0x4E0.
TBOOL APlayerManager::IsAnyInChains()
{
    TBOOL bAny = TFALSE;
    if (HasChains(m_apPlayers[2]) || HasChains(m_apPlayers[3]) || HasChains(m_apPlayers[0]) ||
        HasChains(m_apPlayers[1]))
        bAny = TTRUE;
    return bAny;
}

// Empty in the game (SetSwapChoice passes it which pair of players chose).
void APlayerManager::Unk7F1C6ED4(TINT a_iPair)
{
}

void APlayerManager::SetSwapChoice(TINT a_iController, TINT a_iUnk3A0)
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
    GetPlayer(a_iController)->ResetCommandButton();
    GetPlayer(a_iUnk3A0)->ResetCommandButton();
}

TBOOL APlayerManager::HasChosen(TINT a_iController, TINT a_iUnk3A0)
{
    if (a_iController == 5 || a_iUnk3A0 == 5)
        return TFALSE;
    return m_apPlayers[a_iController]->m_iChosenPlayer == a_iUnk3A0;
}

void APlayerManager::TeleportAIPlayers()
{
    for (TINT i = 0; i < 4; i++) {
        APlayerEntity *pPlayer = m_apPlayers[i];
        if (pPlayer != TNULL && !pPlayer->IsPlayerControlled())
            m_apPlayers[i]->m_oComponents.m_pBehaviour->StartReturnSearch();
    }
}

// The middle of the players: the average of their positions.
TVector4 APlayerManager::GetCentre()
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
void APlayerManager::MarkClosestNodes(TINT a_iPlayer)
{
    if (!AAINetwork::IsSingletonCreated())
        return;
    APlayerEntity *pPlayer = m_apPlayers[a_iPlayer];
    if (pPlayer == TNULL)
        return;
    AAINetwork::ClosestNodes &rNodes =
        AAINetwork::GetSingleton()->GetClosestNodes2(pPlayer->m_vTranslation, 5, g_fPlayerNodeRadius, 0xFF);
    AAINetwork::ClosestNodes::Iterator it;
    AAINetwork::ClosestNodes::Iterator itEnd;
    itEnd = rNodes.End();
    for (it = rNodes.Begin(); it != itEnd; ++it)
        it.Value().pNode->SetFlag(0x80);
}

TBOOL APlayerManager::RespawnDead()
{
    TBOOL bAny = TFALSE;
    for (TINT i = 0; i < 4; i++) {
        if (m_apPlayers[i]->IsDead()) {
            Respawn(m_apPlayers[i], 0);
            bAny = TTRUE;
        }
    }
    return bAny;
}

APlayerEntity *APlayerManager::GetFirstControlled()
{
    for (TINT i = 0; i < 4; i++) {
        APlayerEntity *pPlayer = m_apPlayers[i];
        if (pPlayer != TNULL && pPlayer->IsPlayerControlled())
            return m_apPlayers[i];
    }
    return TNULL;
}

TINT APlayerManager::GetColour(TINT a_iCharacter)
{
    // The element's address first (as an inline accessor returning a
    // reference would): the indexed load then takes the base first.
    TINT *p = &m_aColours[a_iCharacter];
    return *p;
}

// The claim slot of player a_iPlayer nearest a_rcPos (-1 without that player).
TINT APlayerManager::GetClosestSlot(TINT a_iPlayer, const TVector4 &a_rcPos)
{
    if (m_apPlayers[a_iPlayer] == TNULL)
        return -1;
    const TMatrix44 &mWorld = m_apPlayers[a_iPlayer]->GetTransform();
    TFLOAT fClosest = g_fMaxFloat;
    TINT iClosest = -1;
    TVector4 vSlot;
    for (TINT i = 0; i <= 3; i++) {
        vSlot = m_aAttackSlots[a_iPlayer].GetSlot(i)->m_vPosition;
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

void APlayerManager::ReleaseAllButtons()
{
    for (TINT i = 0; i <= 3; i++) {
        if (m_apPlayers[i] != TNULL)
            m_apPlayers[i]->FindComponent<APlayerInputComponent>()->ReleaseAllButtons();
    }
}

void APlayerManager::TickPlayers()
{
    for (TINT i = 0; i < 4; i++) {
        APlayerEntity *pPlayer = m_apPlayers[i];
        if (pPlayer != TNULL)
            pPlayer->Tick(0.1f);
    }
}
