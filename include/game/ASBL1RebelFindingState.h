#ifndef GAME_ASBL1REBELFINDINGSTATE_H
#define GAME_ASBL1REBELFINDINGSTATE_H

#include "game/AMiniGameState.h"
#include "toshi/T2DynamicVector.h"

class ABikiniBottomRebelEntity;

// A mini-game state (0xFC bytes): when it is inserted it collects every
// ABikiniBottomRebelEntity in the level and shows how many there are (text
// 0xBF); once each one's word at 0x2F0 is set it shows text 0xC2, waits four
// seconds and ends. The code is in src/game/ASBL1RebelFindingState.cpp.
class ASBL1RebelFindingState : public AMiniGameState {
    TDECLARE_CLASS();

public:
    ASBL1RebelFindingState();
    virtual ~ASBL1RebelFindingState();

    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual TBOOL UpdateGame(TFLOAT a_fDeltaTime);

    void Unk7F201B60();
    // TTRUE once every rebel's m_iUnk2F0 is set.
    TBOOL AreAllRebelsFound();
    void StartGame();
    void OnAllFound();
    void UpdateEndTimer(TFLOAT a_fDeltaTime);
    // Stops every other mini-game state of the owner (as
    // ASBL1SandyEscortState does in its update).
    void StopOtherMiniGames();

    TINT m_iState;                                       // 0x5C: 0 to 3
    T2DynamicVector<ABikiniBottomRebelEntity *> m_vecRebels; // 0x60
    TFLOAT m_fTimer;                                     // 0x78
    TWCHAR m_wszText[0x40];                              // 0x7C
};

#endif
