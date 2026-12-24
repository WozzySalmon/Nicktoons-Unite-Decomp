#ifndef GAME_TUNK7F11A3C0_H
#define GAME_TUNK7F11A3C0_H

#include "toshi/Defines.h"

// The two objects ACalamitous's SetMarkersFlag reads at the entity's 0x3C and
// 0x40. The word at 0x20 is a state (5 selects the second virtual call), and
// the vtable pointer is at 0x24; the function called is slot 9.
class TUnk7F11A3C0Base {
public:
    TUINT8 m_aUnk00[0x20]; // 0x00..0x1F
    TINT m_iUnk20;         // 0x20
};

class TUnk7F11A3C0Node : public TUnk7F11A3C0Base {
public:
    virtual ~TUnk7F11A3C0Node(); // slot 1
    virtual void Unk2(); // slot 2
    virtual void Unk3(); // slot 3
    virtual void Unk4(); // slot 4
    virtual void Unk5(); // slot 5
    virtual void Unk6(); // slot 6
    virtual void Unk7(); // slot 7
    virtual void Unk8(); // slot 8
    virtual void Unk9(TINT a_iUnk); // slot 9
};

#endif
