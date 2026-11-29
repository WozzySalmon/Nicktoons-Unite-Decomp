#ifndef GAME_AHARDDEATHZONE_H
#define GAME_AHARDDEATHZONE_H

#include "game/ADeathZone.h"

// A death zone that pulls the players towards a point and darkens the screen.
// Its unit is game/AHardDeathZone.cpp. The functions are in the order of the
// original file; the ones after the static initialiser would be inline.
class AHardDeathZone : public ADeathZone {
    TDECLARE_CLASS();

public:
    AHardDeathZone();
    virtual ~AHardDeathZone(); // slot 1: fn_7F15FC50

    virtual void Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3); // slot 32
    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    void Unk7F160038();
    virtual void Unk7F084654(); // slot 35

    TFLOAT m_fUnk1D0;    // 0x1D0: the timer
    APlayerEntity *m_pEntity1D4; // 0x1D4: the player caught in the zone
    TUINT8 m_aUnk1D8[8]; // 0x1D8..0x1DF
};

#endif
