#ifndef GAME_TUNK801959B8_H
#define GAME_TUNK801959B8_H

#include "toshi/Defines.h"

// The counter-HUD object that the pointer at 0x801959B8 (0x60 of the state
// in lbl_80195958) points to. Its functions
// are named after their addresses; ATriggerCounter's slot 43 calls them.
class TUnk801959B8 {
public:
    void Unk7F01AA38(TINT a_iValue) __asm__("fn_7F01AA38");
    void Unk7F01AEE8() __asm__("fn_7F01AEE8");
    void Unk7F01A8DC(TINT a_iValue) __asm__("fn_7F01A8DC");
    void Unk7F01AB14(TINT a_iValue) __asm__("fn_7F01AB14");
};

#endif
