// Unit 0x7F02E34C-0x7F02F338: AJoinManager (the command queue singleton at
// AJoinManager::ms_pSingleton), split from game/AVibrationManager.cpp.
#include <new>
#include "game/AGUIMenu.h"
#include "toshi/TObject.h"
#include "game/AJoinManager.h"
#include "game/AVibrationManager.h"
#include "game/AVibratorManager.h"
#include "game/AGUIAudioContext.h"
#include "game/APlayerManager.h"
#include "game/AFonts.h"
#include "game/ALetterBoxHudElement.h"
#include "game/ALoadingScreenState.h"
#include "game/APlayerEntity.h"
#include "game/AApplication.h"
#include "game/AVibrationPattern.h"
#include "game/ANickToonsWorldState.h"
#include "toshi/TInputDeviceController.h"

template <> AJoinManager *TSingleton<AJoinManager>::ms_pSingleton = TNULL;

template <> void T2Vector<AVibrationEntry, 4>::Clear();
template <> void T2Vector<AVibrationEntry, 4>::PushBack(const AVibrationEntry &a_rItem);
template <> T2Vector<AVibrationEntry, 4>::Iterator T2Vector<AVibrationEntry, 4>::Begin();
template <> T2Vector<AVibrationEntry, 4>::Iterator T2Vector<AVibrationEntry, 4>::End();
template <>
T2Vector<AVibrationEntry, 4>::Iterator T2Vector<AVibrationEntry, 4>::Erase(const Iterator &a_rIterator);

AJoinManager::AJoinManager()
{
    m_iJoinMode = 2;
}

AJoinManager::~AJoinManager()
{
    m_oLostDevices.Clear();
    m_oJoinedDevices.Clear();
}

void AJoinManager::AddLost(ADeviceCommand a_oCommand, TINT a_iValue)
{
    if (IsLost(a_oCommand) == TFALSE) {
        AVibrationEntry oEntry;
        oEntry.SetCommand(a_oCommand);
        oEntry.m_i10 = a_iValue;
        m_oLostDevices.PushBack(oEntry);
    }
}

TBOOL AJoinManager::TakeLost(ADeviceCommand a_oCommand, TINT *a_pOut)
{
    TBOOL bFound = TFALSE;
    TBOOL bAgain;
    do {
        bAgain = TFALSE;
        for (TUnk7F02F0BCArray::Iterator it = m_oLostDevices.Begin(); it != m_oLostDevices.End(); ++it) {
            if ((it.Value().GetCommand() == a_oCommand) == TTRUE) {
                *a_pOut = it.Value().m_i10;
                m_oLostDevices.Erase(TUnk7F02F0BCArray::Iterator(it));
                bFound = TTRUE;
                bAgain = TTRUE;
                break;
            }
        }
    } while (bAgain == TTRUE);
    return bFound;
}

void AJoinManager::AddJoined(const ADeviceCommand *a_pCommand)
{
    if (HasJoined(*a_pCommand) == TFALSE) {
        AVibrationEntry oEntry;
        oEntry.SetCommand(*a_pCommand);
        m_oJoinedDevices.PushBack(oEntry);
    }
}

TBOOL AJoinManager::HasJoined(ADeviceCommand a_oCommand)
{
    for (TUnk7F02F0BCArray::Iterator it = m_oJoinedDevices.Begin(); it != m_oJoinedDevices.End(); ++it) {
        if ((it.Value().GetCommand() == a_oCommand) == TTRUE)
            return TTRUE;
    }
    return TFALSE;
}

TBOOL AJoinManager::IsLost(ADeviceCommand a_oCommand)
{
    for (TUnk7F02F0BCArray::Iterator it = m_oLostDevices.Begin(); it != m_oLostDevices.End(); ++it) {
        if ((it.Value().GetCommand() == a_oCommand) == TTRUE)
            return TTRUE;
    }
    return TFALSE;
}

TBOOL AJoinManager::SetJoinedValues(const ADeviceCommand *a_pCommand, TINT a_i0, TINT a_i1, TINT a_i2)
{
    for (TUnk7F02F0BCArray::Iterator it = m_oJoinedDevices.Begin(); it != m_oJoinedDevices.End(); ++it) {
        if ((it.Value().GetCommand() == *a_pCommand) == TTRUE) {
            it.Value().m_i10 = a_i0;
            it.Value().m_i14 = a_i1;
            it.Value().m_i18 = a_i2;
            return TTRUE;
        }
    }
    return TFALSE;
}

void AJoinManager::Update(TFLOAT a_fDeltaTime)
{
}

void AJoinManager::JoinAllDevices(TINT a_iUnk)
{
    if (m_iJoinMode == 0 || a_iUnk != 0) {
        ClearJoined();
        AInputDeviceManager *pInput = AInputDeviceManager::ms_pSingleton;
        AInputDeviceManager::DeviceList *pList = &pInput->m_oActiveDevices;
        AInputDeviceManager::DeviceList::Iterator it = pList->Begin();
        while (it != pList->End()) {
            TInputDevice *pDevice = it->m_pDevice;
            ADeviceCommand oCommand = pInput->GetCommandFor(pDevice);
            {
                ADeviceCommand oCommandCopy = oCommand;
                AddJoined(&oCommandCopy);
            }
            if (APlayerManager::IsSingletonCreated() == TTRUE) {
                APlayerManager *pManager = APlayerManager::ms_pSingleton;
                TINT iPlayer = pManager->GetPlayerIndex(pDevice);
                APlayerEntity *pPlayer = pManager->GetPlayer(iPlayer);
                if (pPlayer != TNULL) {
                    ADeviceCommand oCommandCopy = oCommand;
                    SetJoinedValues(&oCommandCopy, iPlayer, pPlayer->m_iCharacterId,
                                 pManager->FindJoinPlace(iPlayer));
                }
            }
            ++it;
        }
    }
}

void AJoinManager::AssignPlayers()
{
    TUnk7F02F0BCArray::Iterator it = m_oJoinedDevices.Begin();
    TUnk7F02F0BCArray::Iterator end = m_oJoinedDevices.End();
    APlayerManager *pManager = APlayerManager::ms_pSingleton;
    AInputDeviceManager *pInput = AInputDeviceManager::ms_pSingleton;
    for (TUnk7F02F0BCArray::Iterator it2 = m_oJoinedDevices.Begin(); it2 != m_oJoinedDevices.End(); ++it2) {
        if (pInput->IsActive(it2.Value().GetCommand().m_pDevice) == 0) {
            if (it2.Value().IsSet() == TTRUE) {
                ADeviceCommand oCommand = it2.Value().GetCommand();
                oCommand.m_iCommand = 0;
                AddLost(oCommand, it2.Value().m_i10);
            }
        }
    }
    while (it != end) {
        if (it.Value().IsSet() == TTRUE) {
            ADeviceCommand oCommand = it.Value().GetCommand();
            if (oCommand.m_pDevice != TNULL) {
                ADeviceCommand oCommand2 = it.Value().GetCommand();
                if (oCommand2.m_pDevice->IsA(&TInputDeviceController::ms_oClass)) {
                    ADeviceCommand oCommand3 = it.Value().GetCommand();
                    pManager->JoinPlayer(oCommand3.m_pDevice, it.Value().m_i10, it.Value().m_i14,
                                          it.Value().m_i18);
                }
            }
        }
        it.Value().Reset();
        ++it;
    }
    JoinAllDevices(0);
}

void AJoinManager::ClearLost()
{
    m_oLostDevices.Clear();
}

void AJoinManager::ClearJoined()
{
    m_oJoinedDevices.Clear();
}

template <> void T2Vector<AVibrationEntry, 4>::Clear()
{
    for (TINT i = 0; i < m_iNumElements; i++)
        m_aItems[i] = AVibrationEntry();
    m_iNumElements = 0;
}

template <> void T2Vector<AVibrationEntry, 4>::PushBack(const AVibrationEntry &a_rItem)
{
    m_aItems[m_iNumElements] = a_rItem;
    m_iNumElements++;
}

template <> T2Vector<AVibrationEntry, 4>::Iterator T2Vector<AVibrationEntry, 4>::Begin()
{
    return Iterator(0, this);
}

template <> T2Vector<AVibrationEntry, 4>::Iterator T2Vector<AVibrationEntry, 4>::End()
{
    return Iterator(m_iNumElements, this);
}

template <>
T2Vector<AVibrationEntry, 4>::Iterator T2Vector<AVibrationEntry, 4>::Erase(const Iterator &a_rIterator)
{
    TINT i = a_rIterator.Index();
    for (; i < m_iNumElements - 1; i++)
        m_aItems[i] = m_aItems[i + 1];

    m_aItems[m_iNumElements - 1] = AVibrationEntry();
    m_iNumElements--;

    return Iterator(a_rIterator.m_iIndex, this);
}
