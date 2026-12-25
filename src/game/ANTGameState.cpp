// Unit 0x7F012BB0-0x7F012F1C (was the end of game/ATextFormat.cpp):
// ANTGameState (include/game/ANTGameState.h).

#include <new>
#include "game/ANTGameState.h"
#include "game/AInGameMainMenuState.h"
#include "game/AInputDeviceManager.h"

#include "game/AJoinManager.h"

// The first function of game/AInputHelpers.cpp: a command 7 for any event.
ADeviceCommand MakeNoDeviceCommand(void *a_pInputEvent) __asm__("MakeNoDeviceCommand__FPv");

// The game state controller (as in src/game/AGameState.cpp).
class AGameStateController {
public:
    void PushState(AGameState *a_pState) __asm__("PushState__20AGameStateControllerP10AGameState");
    static AGameStateController *ms_pSingleton __asm__("_t10TSingleton1Z20AGameStateController.ms_pSingleton");
};

TDEFINE_CLASS(ANTGameState, AGameState, 0x10000, 4);

ANTGameState::ANTGameState()
{
}

ANTGameState::~ANTGameState()
{
}

TBOOL ANTGameState::OnDeviceRemoved(void *a_pUnk)
{
    return AGameState::OnDeviceRemoved(a_pUnk);
}

TBOOL ANTGameState::OnDeviceInserted(void *a_pInputEvent)
{
    if (AJoinManager::IsSingletonCreated() && !AJoinManager::ms_pSingleton->m_iJoinMode) {
        ADeviceCommand oCommand = AInputDeviceManager::ms_pSingleton->GetCommandFor(static_cast<TInputDevice *>(a_pInputEvent));
        AJoinManager::ms_pSingleton->AddJoined(&oCommand);
    }

    ADeviceCommand oCommand = MakeNoDeviceCommand(a_pInputEvent);

    if (oCommand.m_pDevice == TNULL && oCommand.m_iCommand == 6) {
        if (AJoinManager::IsSingletonCreated() && !AJoinManager::ms_pSingleton->m_iJoinMode) {
            AInGameMainMenuState *pState = new AInGameMainMenuState(5, oCommand);
            pState->SetInputEvent(a_pInputEvent);
            AGameStateController::ms_pSingleton->PushState(pState);
        }
    }

    return AGameState::OnDeviceInserted(a_pInputEvent);
}

TBOOL ANTGameState::IsNotGameState(TObject *a_pObject)
{
    // A local: the original sets the class up before the GetClass call,
    // in a saved register.
    const TClass *pClass = &AGameState::ms_oClass;
    return !a_pObject->GetClass()->IsA(pClass);
}
