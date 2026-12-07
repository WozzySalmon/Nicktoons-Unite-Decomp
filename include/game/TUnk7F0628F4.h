#ifndef GAME_TUNK7F0628F4_H
#define GAME_TUNK7F0628F4_H

#include "toshi/Defines.h"

// A 0x30-byte collision/query object (its unit, Unk7F05EF50, is still the
// original's code). It holds two 0x18-byte fixed stacks of 5 pointers:
// count at 0 (-1 when empty), slots at 4.
class TUnk7F0628F4 {
public:
    TUnk7F0628F4() {}
    void Construct() __asm__("__12TUnk7F0628F4");
    void Unk7F062968(TINT a_iFlags) __asm__("_._12TUnk7F0628F4"); // the destructor
    void Unk7F062AB0() __asm__("Unk7F062AB0__12TUnk7F0628F4");
    void Unk7F062B1C() __asm__("Unk7F062B1C__12TUnk7F0628F4");

    struct Stack {
        TINT m_iCount;      // 0x0, -1 when empty
        void *m_apItems[5]; // 0x4

        TINT Unk7F139BF8();
        void **Unk7F139C04(TINT a_iIndex);
    };

    Stack m_oStack0;  // 0x0
    Stack m_oStack18; // 0x18
};

#endif
