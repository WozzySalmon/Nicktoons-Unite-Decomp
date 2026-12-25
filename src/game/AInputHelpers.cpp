// game/AInputHelpers.cpp (0x7F012F1C-0x7F013380): the input helpers the game
// states use to tell which controller an event came from and which player
// it belongs to. The loading icon after it (0x7F013380) is in
// game/ALoadingIcon.cpp.

#include <new>
#include "game/AControllerRemovedState.h"
#include "game/AVibratorManager.h"

// Fills in a command for no device (the first word is set by the caller).
static inline void InitNoDevice(ADeviceCommand *a_pCommand)
{
    a_pCommand->m_iUnk04 = -1;
    a_pCommand->m_iCommand = 7;
    a_pCommand->m_pDevice = TNULL;
}

ADeviceCommand MakeNoDeviceCommand(void *a_pInputEvent)
{
    ADeviceCommand oCommand;
    oCommand.m_iPort = -1;
    InitNoDevice(&oCommand);
    return oCommand;
}

TBOOL HasFreePlayer(TObject *a_pDevice)
{
    if (APlayerManager::IsSingletonCreated() == 1) {
        TInputDeviceController *pDevice = TNULL;
        if (a_pDevice != TNULL && a_pDevice->IsA(&TInputDeviceController::ms_oClass) == 1)
            pDevice = static_cast<TInputDeviceController *>(a_pDevice);
        APlayerManager *pPlayers = APlayerManager::ms_pSingleton;
        TINT iPlayer = pPlayers->GetPlayerIndex(pDevice);
        APlayerEntity *pPlayer = pPlayers->GetPlayer(iPlayer);
        if (pPlayer != TNULL) {
            if (pPlayer->IsPlayerControlled() == 1)
                return TTRUE;
        }
    }
    return TFALSE;
}

TBOOL TryJoin(TObject *a_pDevice, AInGameMainMenuState *a_pState)
{
    TBOOL bResult = TFALSE;
    TInputDeviceController *pDevice = TNULL;
    if (a_pDevice != TNULL && a_pDevice->IsA(&TInputDeviceController::ms_oClass) == 1)
        pDevice = static_cast<TInputDeviceController *>(a_pDevice);

    if (HasFreePlayer(a_pDevice) == 1) {
        bResult = TTRUE;
        if (ANickToonsWorldState::IsSingletonCreated() == 1)
            ANickToonsWorldState::ms_pSingleton->m_iUnk94 = bResult;
        a_pState->OnPlayerDeviceRemoved(static_cast<TInputDevice *>(a_pDevice));
        if (pDevice != TNULL) {
            APlayerManager *pPlayers = APlayerManager::ms_pSingleton;
            pPlayers->ClearController(pPlayers->GetPlayerIndex(pDevice));
        }
    } else if (APlayerManager::IsSingletonCreated() == 1) {
        if (pDevice != TNULL)
            APlayerManager::ms_pSingleton->OnDeviceRemoved(pDevice);
    }
    return bResult;
}

ADeviceCommand MakeCommand(TInputDevice *a_pDevice)
{
    ADeviceCommand oCommand = AInputDeviceManager::ms_pSingleton->GetCommandFor(a_pDevice);
    oCommand.m_pDevice = a_pDevice;
    if (a_pDevice == TNULL) {
        oCommand.m_iCommand = 6;
        return oCommand;
    }
    if (a_pDevice->IsA(&TInputGCDeviceController::ms_oClass) == 1)
        oCommand.m_iCommand = 4;
    return oCommand;
}

void RumbleAllDevices()
{
    AInputDeviceManager::DeviceList *pList = &AInputDeviceManager::ms_pSingleton->m_oActiveDevices;
    AInputDeviceManager::DeviceList::Iterator it = pList->Begin();
    AInputDeviceManager::DeviceList::Iterator end = pList->End();
    while (it != end) {
        RumbleDevice(it->m_pDevice);
        ++it;
    }
}

void RumblePlayer(TINT a_iController)
{
    if (APlayerManager::IsSingletonCreated() == 1 && a_iController != 5) {
        RumbleDevice(reinterpret_cast<TObject *>(APlayerManager::ms_pSingleton->m_aiControllers[a_iController]));
    }
}

void RumbleDevice(TObject *a_pDevice)
{
    if (a_pDevice != TNULL) {
        const AVibrationStep *pSounds = TNULL;
        TINT iCount = 0;
        if (AVibratorManager::ms_pSingleton->GetPattern(0, &pSounds, &iCount) == 1) {
            TVibrator *pEntry = reinterpret_cast<TVibrator *>(
                AInputDeviceManager::ms_pSingleton->GetVibrator(static_cast<TInputDevice *>(a_pDevice)));
            pEntry->RunScript(
                reinterpret_cast<TInputGCDeviceController::MotorCommand *>(const_cast<AVibrationStep *>(pSounds)),
                iCount);
        }
    }
}

AInputDeviceManager::DeviceList::Iterator AInputDeviceManager::DeviceList::Begin() const
{
    return Iterator(m_oRoot.m_pNext);
}

AInputDeviceManager::DeviceList::Iterator AInputDeviceManager::DeviceList::End() const
{
    return Iterator(const_cast<T2GenericDList::Node *>(&m_oRoot));
}
