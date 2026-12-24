#ifndef GAME_AGAMESTATECONTROLLER_H
#define GAME_AGAMESTATECONTROLLER_H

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
// the parts they use. The code is in src/game/AGameStateController.cpp.
class AGameStateController : public TSingleton<AGameStateController> {
public:
    AGameStateController();
    virtual ~AGameStateController();
    // They forward to the current state's Unk21 and Unk22.
    virtual void Unk21();
    virtual void Unk22();

    // Pushes the bottom state (OpenBarnyard's OnCreate).
    TBOOL Init();
    // Updates the current state with the frame time (at most 0.1 seconds).
    void Update(TFLOAT a_fDeltaTime);
    // Takes the current state off the stack, deactivates, removes and
    // deletes it.
    void DestroyCurrentState();
    // Suspends and deactivates the current state, then pushes, inserts and
    // activates a_pState.
    void PushState(AGameState *a_pState);
    // Pops the current state unless it is the bottom one.
    void PopCurrentState();
    // Pops the current state; the state under it is resumed and activated.
    // When only the bottom state is left, the application is destroyed.
    void PopState(AGameState *a_pState);
    AGameState *GetCurrentState();
    // Gives an input event to the current state: first as commands of its
    // input map, then the event itself.
    TBOOL ProcessInput(const TInputInterface::InputEvent *a_pEvent);
    TBOOL ProcessInactiveDeviceInput(const TInputInterface::InputEvent *a_pEvent);
    // Destroys every state but the bottom one (only the current one is
    // deactivated).
    void Shutdown();
    void Unk7F012120();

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
class AGameStateControllerEventBase {
public:
    virtual void ThrowGlobal() const = 0;
};

class AGameStateControllerEvent : public AGameStateControllerEventBase {
public:
    enum {
        TYPE_ACTIVATED = 1,
        TYPE_DEACTIVATED = 2,
    };

    AGameStateControllerEvent(AGameState *a_pState, TINT a_eType) : m_pState(a_pState), m_eType(a_eType) {}

    virtual void ThrowGlobal() const;

    AGameState *m_pState; // 0x4
    TINT m_eType;         // 0x8
};

#endif
