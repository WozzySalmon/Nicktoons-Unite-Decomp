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

TUnkCommand Unk7F012F1C(void *a_pInputEvent)
{
    TUnkCommand oCommand;
    oCommand.m_iUnk00 = -1;
    InitNoDevice(&oCommand);
    return oCommand;
}

TBOOL Unk7F012F60(TObject *a_pDevice)
{
    if (TUnk80195D14::IsSingletonCreated() == 1) {
        TInputDeviceController *pDevice = TNULL;
        if (a_pDevice != TNULL && a_pDevice->IsA(&TInputDeviceController::ms_oClass) == 1)
            pDevice = static_cast<TInputDeviceController *>(a_pDevice);
        TUnk80195D14 *pPlayers = TUnk80195D14::ms_pSingleton;
        TINT iPlayer = pPlayers->Unk7F1C69C4(pDevice);
        APlayerEntity *pPlayer = TNULL;
        if (iPlayer <= 3) {
            APlayerEntity **ppPlayers = pPlayers->m_apPlayers.GetArray();
            pPlayer = ppPlayers[iPlayer];
        }
        if (pPlayer != TNULL) {
            if (pPlayer->Unk7F080388() == 1)
                return TTRUE;
        }
    }
    return TFALSE;
}

TBOOL Unk7F013040(TObject *a_pDevice, AInGameMainMenuState *a_pState)
{
    TBOOL bResult = TFALSE;
    TInputDeviceController *pDevice = TNULL;
    if (a_pDevice != TNULL && a_pDevice->IsA(&TInputDeviceController::ms_oClass) == 1)
        pDevice = static_cast<TInputDeviceController *>(a_pDevice);

    if (Unk7F012F60(a_pDevice) == 1) {
        bResult = TTRUE;
        if (TUnk80195958::IsSingletonCreated() == 1)
            TUnk80195958::ms_pSingleton->m_iUnk94 = bResult;
        a_pState->Unk25(static_cast<TInputDevice *>(a_pDevice));
        if (pDevice != TNULL) {
            TUnk80195D14 *pPlayers = TUnk80195D14::ms_pSingleton;
            pPlayers->Unk7F1C60F4(pPlayers->Unk7F1C69C4(pDevice));
        }
    } else if (TUnk80195D14::IsSingletonCreated() == 1) {
        if (pDevice != TNULL)
            TUnk80195D14::ms_pSingleton->Unk7F1C5E64(pDevice);
    }
    return bResult;
}

TUnkCommand Unk7F013154(TInputDevice *a_pDevice)
{
    TUnkCommand oCommand = TUnk801956A0::ms_pSingleton->Unk7F027BF4(a_pDevice);
    oCommand.m_pUnk0C = a_pDevice;
    if (a_pDevice == TNULL) {
        oCommand.m_iCommand = 6;
        return oCommand;
    }
    if (a_pDevice->IsA(&TInputGCDeviceController::ms_oClass) == 1)
        oCommand.m_iCommand = 4;
    return oCommand;
}

void Unk7F013228()
{
    TUnk801956A0::DeviceList *pList = &TUnk801956A0::ms_pSingleton->m_oActiveDevices;
    TUnk801956A0::DeviceList::Iterator it = pList->Unk7F013368();
    TUnk801956A0::DeviceList::Iterator end = pList->Unk7F013378();
    while (it != end) {
        Unk7F0132FC(it->m_pDevice);
        ++it;
    }
}

void Unk7F0132AC(TINT a_iController)
{
    if (TUnk80195D14::IsSingletonCreated() == 1 && a_iController != 5) {
        TINT *piControllers = TUnk80195D14::ms_pSingleton->m_aiControllers;
        Unk7F0132FC(reinterpret_cast<TObject *>(piControllers[a_iController]));
    }
}

void Unk7F0132FC(TObject *a_pDevice)
{
    if (a_pDevice != TNULL) {
        const TUnk800B7048Float *pSounds = TNULL;
        TINT iCount = 0;
        if (TUnk7F02FA7C::ms_pSingleton->Unk7F02FE44(0, &pSounds, &iCount) == 1) {
            TUnk7F2ABEBCEntry *pEntry = reinterpret_cast<TUnk7F2ABEBCEntry *>(
                TUnk801956A0::ms_pSingleton->Unk7F027D18(static_cast<TInputDevice *>(a_pDevice)));
            pEntry->Unk7F2AC144(
                reinterpret_cast<TInputGCDeviceController::MotorCommand *>(const_cast<TUnk800B7048Float *>(pSounds)),
                iCount);
        }
    }
}

TUnk801956A0::DeviceList::Iterator TUnk801956A0::DeviceList::Unk7F013368() const
{
    return Iterator(m_oRoot.m_pNext);
}

TUnk801956A0::DeviceList::Iterator TUnk801956A0::DeviceList::Unk7F013378() const
{
    return Iterator(const_cast<T2GenericDList::Node *>(&m_oRoot));
}
