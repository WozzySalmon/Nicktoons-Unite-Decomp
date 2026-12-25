#ifndef GAME_AHARDDEATHZONE_H
#define GAME_AHARDDEATHZONE_H

#include "game/ADeathZone.h"

// A death zone that pulls the players towards a point and darkens the screen.
// Its unit is game/AHardDeathZone.cpp. The functions are in the order of the
// original file; the ones after the static initialiser would be inline.
class TPString8;
class AHardDeathZone : public ADeathZone {
    TDECLARE_CLASS();

public:
    AHardDeathZone();
    virtual ~AHardDeathZone(); // slot 1

    virtual void OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup); // slot 32
    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    void RespawnPlayers();
    virtual void PostCreate(); // slot 35

    TFLOAT m_fTimer;    // 0x1D0: the timer
    APlayerEntity *m_pEntity1D4; // 0x1D4: the player caught in the zone
    TUINT8 m_aUnk1D8[8]; // 0x1D8..0x1DF
};

#endif
