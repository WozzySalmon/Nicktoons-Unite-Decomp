#ifndef GAME_ADPL1RATCATCHINGSTATE_H
#define GAME_ADPL1RATCATCHINGSTATE_H

#include "game/AMiniGameState.h"
#include "toshi/TVector4.h"

class ANTWorldEntity;
class AActorBoxGhost;
class AActorBoxGhost;

// The rat-catching mini-game state (0x170 bytes). The three doors it finds
// by name are the rat room door, the box-shadow door and the box ghost.
class ADPL1RatCatchingState : public AMiniGameState {
    TDECLARE_CLASS();

public:
    ADPL1RatCatchingState();
    virtual ~ADPL1RatCatchingState();

    virtual void OnInsertion();
    virtual TBOOL UpdateGame(TFLOAT a_fDeltaTime);

    TINT m_iState5C;          // 0x5C: 0, 1
    TFLOAT m_fTimer60;        // 0x60
    ANTWorldEntity *m_pRatRoomDoor; // 0x64: "RatRoomDoor"
    ANTWorldEntity *m_pBoxDoor; // 0x68: "OvershadowBoxDoor"
    AActorBoxGhost *m_pBoxGhost; // 0x6C: "BoxGhost"
    TWCHAR m_wszMessage[8];    // 0x70: the property-receiver buffer
    TUINT8 m_aUnk80[0xF0];    // 0x80..0x16F
};

#endif
