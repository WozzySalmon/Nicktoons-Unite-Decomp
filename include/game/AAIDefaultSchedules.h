#ifndef GAME_AAIDEFULTSCHEDULES_H
#define GAME_AAIDEFULTSCHEDULES_H

#include "toshi/TObject.h"

// The 0x801981F4 constant is three ints and two floats.
struct TUnk7F1C2378SData {
    TINT m_aiUnk[3];
    TFLOAT m_fUnkC;
    TFLOAT m_fUnk10;
};

// One 0x14-byte record of the default-schedule table at 0x8012CD70.
// fn_7F1C27E4 fills its five words and ignores its first argument.
struct TUnk7F1C27E4Record {
    TINT m_aiUnk[5];

    void Unk7F1C27E4(TINT a_iUnk, const void *a_pUnk0, TINT a_iUnk1,
                     const void *a_pUnk2, TINT a_iUnk2,
                     const void *a_pName) __asm__("fn_7F1C27E4");
};

// The table starts with a base id (-1 before InitialiseClass), then twelve
// records indexed relative to that id.
struct TUnk7F1C27E4Table {
    TUnk7F1C27E4Table() { m_iUnk0 = -1; }

    TUnk7F1C27E4Record *Get(TINT a_iId) { TUnk7F1C27E4Record *p = m_aRecords; return &p[a_iId - m_iUnk0]; }

    TINT m_iUnk0;
    TUnk7F1C27E4Record m_aRecords[12];
};

extern TUnk7F1C27E4Table lbl_8012CD70 __asm__("lbl_8012CD70");

class AAIDefaultSchedules : public TObject {
    TDECLARE_CLASS();
};

// The first column of the 0x8009813C table and of the small .sdata2
// constants is an int, the second a float (2.3f, 1.0f, 5.0f, ...).
struct TUnk7F1C2378Pair {
    TINT m_iUnk0;
    TFLOAT m_fUnk4;
};

#endif
