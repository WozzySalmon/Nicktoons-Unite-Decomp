#ifndef GAME_TUNK7F074AB4_H
#define GAME_TUNK7F074AB4_H

#include "game/AMotorComponent.h"
#include "toshi/TClass.h"

class TObject;

// The motor component constructed by fn_7F074AB4 and stored in world
// entities at 0x9C. Its own unit is still the original's code; the word at
// 0x24 receives a collision mask from APropPlayerTeleport.
class TUnk7F074AB4 : public AMotorComponent {
public:
    TUINT8 m_aUnk18[0xC]; // 0x18..0x23
    TINT m_iUnk24;        // 0x24
};


// The six component pointers at ANTWorldEntity+0x9C. fn_7F074AB4 fills them
// by asking each component object's GetClass whether it is of the class whose
// TClass object is passed to fn_7F074B94. Both functions keep the names of
// their addresses: no Toshi decomp has them.
class TUnk7F074AC0 {
public:
    void Unk7F074AB4(TObject *a_pOwner);
    TBOOL Unk7F074B94(const TClass *a_pClass, TObject *a_pOwner, TObject *&a_rpOut);

    TObject *m_pUnk00; // 0x0
    TObject *m_pUnk04; // 0x4
    TObject *m_pUnk08; // 0x8
    TObject *m_pUnk0C; // 0xC
    TObject *m_pUnk10; // 0x10
    TObject *m_pUnk14; // 0x14
};

// The 0x18-byte block fn_7F074A90 clears (the six component pointers at
// ANTWorldEntity+0x9C and +0xB4).
class TUnk7F074A90 {
public:
    TUnk7F074A90();

    TINT m_i00; // 0x0
    TINT m_i04; // 0x4
    TINT m_i08; // 0x8
    TINT m_i0C; // 0xC
    TINT m_i10; // 0x10
    TINT m_i14; // 0x14
};

#endif
