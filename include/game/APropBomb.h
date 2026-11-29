#ifndef GAME_APROPBOMB_H
#define GAME_APROPBOMB_H

#include "game/APropPickupable.h"

// Placeholder for the bomb entity created for APropCalamitousBarrier by
// fn_7F080774. Its own unit (game/Unk7F124A04.cpp) is still the original's
// code. It is a pickupable prop with two more virtual slots (92 and 93), so
// slot 93 has the same vtable offset (0x2EC) as in the original. The helper in
// APropCalamitousBarrier's unit only reads m_iUnk250 and calls slot 93.
class APropBomb : public APropPickupable {
public:
    APropBomb() __asm__("fn_7F124A9C");

    static TClass ms_oClass;

    virtual void Unk92() __asm__("fn_7F125288"); // slot 92
    virtual void Unk93() __asm__("fn_7F125380"); // slot 93

    TUINT8 m_aUnk24C[4]; // 0x24C..0x24F
    TINT m_iUnk250;      // 0x250: the bomb's index
    TUINT8 m_aUnk254[8]; // 0x254..0x25B
};

#endif
