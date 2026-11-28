// Unit 0x7F012BB0-0x7F012F1C (was the end of game/Unk7F0123BC.cpp):
// ANTGameState (include/game/ANTGameState.h).

#include <new>
#include "game/ANTGameState.h"

// The classes ANTGameState uses, with only what it uses.

// An input command (16 bytes).
struct TUnkCommand {
    TINT m_iUnk00;
    TINT m_iUnk04;
    TINT m_iCommand; // 0x8
    TINT m_iUnk0C;
};

// Gives the command of an input event.
class TUnk801956A0 {
public:
    TUnkCommand GetCommand(void *a_pInputEvent) __asm__("fn_7F027BF4");
    static TUnk801956A0 *ms_pSingleton __asm__("lbl_801956A0");
};

class TUnk801956B4 {
public:
    void Unk7F02E6FC(TUnkCommand *a_pCommand) __asm__("fn_7F02E6FC");
    static TBOOL IsSingletonCreated() { return ms_pSingleton != TNULL; }
    static TUnk801956B4 *ms_pSingleton __asm__("lbl_801956B4");

    TUINT8 m_aUnk00[0xEC];
    TBOOL m_bUnkEC; // 0xEC
};

// The first function of game/Unk7F012F1C.cpp: a command 7 for any event.
TUnkCommand Unk7F012F1C(void *a_pInputEvent) __asm__("fn_7F012F1C");

// The in-game menu (game/Unk7F1C84DC.cpp).
class AInGameMainMenuState : public ANTGameState {
public:
    AInGameMainMenuState(TINT a_iUnk, TUnkCommand a_oCommand) __asm__("fn_7F1CA0A4");
    void SetInputEvent(void *a_pInputEvent) __asm__("fn_7F1CAAEC");

    TUINT8 m_aUnk58[0xA4 - 0x58];
};

// The game state controller (as in src/game/AGameState.cpp).
class TUnk7F0115C4 {
public:
    void PushState(AGameState *a_pState) __asm__("fn_7F011918");
    static TUnk7F0115C4 *ms_pSingleton __asm__("lbl_80195650");
};

TDEFINE_CLASS(ANTGameState, AGameState, 0x10000, 4);

ANTGameState::ANTGameState()
{
}

ANTGameState::~ANTGameState()
{
}

TBOOL ANTGameState::Unk7(void *a_pUnk)
{
    return AGameState::Unk7(a_pUnk);
}

TBOOL ANTGameState::Unk8(void *a_pInputEvent)
{
    if (TUnk801956B4::IsSingletonCreated() && !TUnk801956B4::ms_pSingleton->m_bUnkEC) {
        TUnkCommand oCommand = TUnk801956A0::ms_pSingleton->GetCommand(a_pInputEvent);
        TUnk801956B4::ms_pSingleton->Unk7F02E6FC(&oCommand);
    }

    TUnkCommand oCommand = Unk7F012F1C(a_pInputEvent);

    if (oCommand.m_iUnk0C == 0 && oCommand.m_iCommand == 6) {
        if (TUnk801956B4::IsSingletonCreated() && !TUnk801956B4::ms_pSingleton->m_bUnkEC) {
            AInGameMainMenuState *pState = new AInGameMainMenuState(5, oCommand);
            pState->SetInputEvent(a_pInputEvent);
            TUnk7F0115C4::ms_pSingleton->PushState(pState);
        }
    }

    return AGameState::Unk8(a_pInputEvent);
}

TBOOL ANTGameState::Unk26(TObject *a_pObject)
{
    // A local: the original sets the class up before the GetClass call,
    // in a saved register.
    const TClass *pClass = &AGameState::ms_oClass;
    return !a_pObject->GetClass()->IsA(pClass);
}
