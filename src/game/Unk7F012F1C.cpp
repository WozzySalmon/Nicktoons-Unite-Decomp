// game/Unk7F012F1C.cpp (0x7F012F1C-0x7F013380): the input helpers the game
// states use to tell which controller an event came from and which player
// it belongs to. The loading icon after it (0x7F013380) is in
// game/Unk7F013380.cpp.

#include <new>
#include "game/AControllerRemovedState.h"
#include "game/TUnk7F02FA7C.h"

// Fills in a command for no device (the first word is set by the caller).
static inline void InitNoDevice(TUnkCommand *a_pCommand)
{
    a_pCommand->m_iUnk04 = -1;
    a_pCommand->m_iCommand = 7;
    a_pCommand->m_pUnk0C = TNULL;
}

TUnkCommand MakeNoDeviceCommand(void *a_pInputEvent)
{
    TUnkCommand oCommand;
    oCommand.m_iUnk00 = -1;
    InitNoDevice(&oCommand);
    return oCommand;
}

TBOOL HasFreePlayer(TObject *a_pDevice)
{
    if (TUnk80195D14::IsSingletonCreated() == 1) {
        TInputDeviceController *pDevice = TNULL;
        if (a_pDevice != TNULL && a_pDevice->IsA(&TInputDeviceController::ms_oClass) == 1)
            pDevice = static_cast<TInputDeviceController *>(a_pDevice);
        TUnk80195D14 *pPlayers = TUnk80195D14::ms_pSingleton;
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
        if (TUnk80195958::IsSingletonCreated() == 1)
            TUnk80195958::ms_pSingleton->m_iUnk94 = bResult;
        a_pState->OnPlayerDeviceRemoved(static_cast<TInputDevice *>(a_pDevice));
        if (pDevice != TNULL) {
            TUnk80195D14 *pPlayers = TUnk80195D14::ms_pSingleton;
            pPlayers->ClearController(pPlayers->GetPlayerIndex(pDevice));
        }
    } else if (TUnk80195D14::IsSingletonCreated() == 1) {
        if (pDevice != TNULL)
            TUnk80195D14::ms_pSingleton->OnDeviceRemoved(pDevice);
    }
    return bResult;
}

TUnkCommand MakeCommand(TInputDevice *a_pDevice)
{
    TUnkCommand oCommand = TUnk801956A0::ms_pSingleton->GetCommandFor(a_pDevice);
    oCommand.m_pUnk0C = a_pDevice;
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
    TUnk801956A0::DeviceList *pList = &TUnk801956A0::ms_pSingleton->m_oActiveDevices;
    TUnk801956A0::DeviceList::Iterator it = pList->Begin();
    TUnk801956A0::DeviceList::Iterator end = pList->End();
    while (it != end) {
        RumbleDevice(it->m_pDevice);
        ++it;
    }
}

void RumblePlayer(TINT a_iController)
{
    if (TUnk80195D14::IsSingletonCreated() == 1 && a_iController != 5) {
        RumbleDevice(reinterpret_cast<TObject *>(TUnk80195D14::ms_pSingleton->m_aiControllers[a_iController]));
    }
}

void RumbleDevice(TObject *a_pDevice)
{
    if (a_pDevice != TNULL) {
        const TUnk800B7048Float *pSounds = TNULL;
        TINT iCount = 0;
        if (TUnk7F02FA7C::ms_pSingleton->GetPattern(0, &pSounds, &iCount) == 1) {
            TVibrator *pEntry = reinterpret_cast<TVibrator *>(
                TUnk801956A0::ms_pSingleton->GetVibrator(static_cast<TInputDevice *>(a_pDevice)));
            pEntry->RunScript(
                reinterpret_cast<TInputGCDeviceController::MotorCommand *>(const_cast<TUnk800B7048Float *>(pSounds)),
                iCount);
        }
    }
}

TUnk801956A0::DeviceList::Iterator TUnk801956A0::DeviceList::Begin() const
{
    return Iterator(m_oRoot.m_pNext);
}

TUnk801956A0::DeviceList::Iterator TUnk801956A0::DeviceList::End() const
{
    return Iterator(const_cast<T2GenericDList::Node *>(&m_oRoot));
}
