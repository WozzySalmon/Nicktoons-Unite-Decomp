#ifndef GAME_TUNK7F0115C4_H
#define GAME_TUNK7F0115C4_H

#include "toshi/TSingleton.h"
#include "toshi/T2Vector.h"
#include "toshi/TGlobalEmitter.h"
#include "game/AGameState.h"
#include "game/AInputMapManager.h"

// The game state controller (0x64 bytes), OpenBarnyard's
// AGameStateController without the overlay and the transitions: a stack of
// up to ten game states (the bottom one is a plain AGameState that stays)
// and the commands of the current input event. AApplication creates it.
// This is the full class; AApplication.h and several units declare only
// the parts they use. The code is in src/game/Unk7F0115C4.cpp.
class TUnk7F0115C4 : public TSingleton<TUnk7F0115C4> {
public:
    TUnk7F0115C4() __asm__("fn_7F0115C4");
    virtual ~TUnk7F0115C4();
    // They forward to the current state's Unk21 and Unk22.
    virtual void Unk21() __asm__("fn_7F011778");
    virtual void Unk22() __asm__("fn_7F0117B0");

    // Pushes the bottom state (OpenBarnyard's OnCreate).
    TBOOL Init() __asm__("fn_7F0116BC");
    // Updates the current state with the frame time (at most 0.1 seconds).
    void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F01170C");
    // Takes the current state off the stack, deactivates, removes and
    // deletes it.
    void DestroyCurrentState() __asm__("fn_7F0117E8");
    // Suspends and deactivates the current state, then pushes, inserts and
    // activates a_pState.
    void PushState(AGameState *a_pState) __asm__("fn_7F011918");
    // Pops the current state unless it is the bottom one.
    void PopCurrentState() __asm__("fn_7F011B74");
    // Pops the current state; the state under it is resumed and activated.
    // When only the bottom state is left, the application is destroyed.
    void PopState(AGameState *a_pState) __asm__("fn_7F011BC0");
    AGameState *GetCurrentState() __asm__("fn_7F011E50");
    // Gives an input event to the current state: first as commands of its
    // input map, then the event itself.
    TBOOL ProcessInput(const TInputInterface::InputEvent *a_pEvent) __asm__("fn_7F011E78");
    TBOOL Unk7F011F7C(const TInputInterface::InputEvent *a_pEvent) __asm__("fn_7F011F7C");
    // Destroys every state but the bottom one (only the current one is
    // deactivated).
    void Shutdown() __asm__("fn_7F011FD0");
    void Unk7F012120() __asm__("fn_7F012120");

    T2Vector<AGameState *, 10> m_oStates; // 0x4
    TINT m_aCommandBuffer[5];             // 0x30
    AInputCommandArray m_oCommands;       // 0x44: on m_aCommandBuffer
    AGameState *m_pPushedState;           // 0x5C: while PushState runs
};

// OpenBarnyard's AGameStateControllerEvent: thrown to the global listeners
// when a state is activated or deactivated. It is laid out as a
// TGenericGlobalEvent (its vtable pointer first) and ThrowGlobal passes it
// on as one, but it doesn't derive from it here: the base's constructor is
// out of line (toshi/TGlobalEmitter.cpp), and the original builds the event
// without a call.
class TUnk7F0115C4EventBase {
public:
    virtual void ThrowGlobal() const = 0;
};

class TUnk7F0115C4Event : public TUnk7F0115C4EventBase {
public:
    enum {
        TYPE_ACTIVATED = 1,
        TYPE_DEACTIVATED = 2,
    };

    TUnk7F0115C4Event(AGameState *a_pState, TINT a_eType) : m_pState(a_pState), m_eType(a_eType) {}

    virtual void ThrowGlobal() const;

    AGameState *m_pState; // 0x4
    TINT m_eType;         // 0x8
};

#endif
