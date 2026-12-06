#ifndef GAME_TUNK7F0C8CD0_H
#define GAME_TUNK7F0C8CD0_H

#include "toshi/Defines.h"
#include "toshi/TSingleton.h"

class APropBreakable;

// The breakable-toy pool whose methods are the first functions of the
// ASyndicateGrunt unit (0x60 bytes): ten APropBreakable toys that the
// enemies hand out and take back. A TSingleton (pointer at lbl_80195AEC);
// the destructor is its only virtual, so GCC 2.95 puts the vtable pointer
// after the data, at 0x5C.
class TUnk7F0C8CD0 : public TSingleton<TUnk7F0C8CD0> {
public:
    TUnk7F0C8CD0();
    virtual ~TUnk7F0C8CD0();

    // Hands out the next toy in turn if it is free (TNULL if not).
    APropBreakable *Unk7F0C8F38();
    // Takes a toy back.
    void Unk7F0C8F8C(APropBreakable *a_pProp);

    // 0x0: the empty TSingleton base still takes 4 bytes
    TUINT32 m_iUnk04;                // 0x04
    APropBreakable *m_apProps[10];   // 0x08
    TINT m_aiFlags[10];              // 0x30: 1 while the toy is free
    TINT m_iUnk58;                   // 0x58: the last toy handed out
};

#endif
