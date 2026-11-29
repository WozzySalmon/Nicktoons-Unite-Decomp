#ifndef GAME_AAIDEFULTSCHEDULES_H
#define GAME_AAIDEFULTSCHEDULES_H

#include "toshi/TObject.h"
#include "game/TUnk7F1C27E4.h"

// The 0x801981F4 constant is three ints and two floats.
struct TUnk7F1C2378SData {
    TINT m_aiUnk[3];
    TFLOAT m_fUnkC;
    TFLOAT m_fUnk10;
};

extern TUnk7F1C27E4Table<12> lbl_8012CD70 __asm__("lbl_8012CD70");

class AAIDefaultSchedules : public TObject {
    TDECLARE_CLASS();
};

#endif
