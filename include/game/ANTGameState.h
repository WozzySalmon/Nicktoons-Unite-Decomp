#ifndef GAME_ANTGAMESTATE_H
#define GAME_ANTGAMESTATE_H

#include "game/AGameState.h"

class TInputDevice;

// The base of most of the game's states (0x58 bytes, no members of its
// own). It opens the in-game menu on the pause command and adds two
// virtual functions; the new ones keep their addresses' names. The code
// is in src/game/ANTGameState.cpp.
class ANTGameState : public AGameState {
    TDECLARE_CLASS();

public:
    ANTGameState();
    virtual ~ANTGameState();

    virtual TBOOL Unk7(void *a_pUnk) __asm__("fn_7F012C8C");
    // Opens the in-game menu on command 6.
    virtual TBOOL Unk8(void *a_pInputEvent) __asm__("fn_7F012CAC");
    // Called with a controller (fn_7F013040 in game/Unk7F012F1C.cpp).
    virtual TBOOL Unk25(TInputDevice *a_pDevice) __asm__("fn_7F012EBC");
    // TTRUE unless a_pObject is a game state.
    virtual TBOOL Unk26(TObject *a_pObject) __asm__("fn_7F012DD4");
};

inline TBOOL ANTGameState::Unk25(TInputDevice *a_pDevice) { return TTRUE; }

#endif
