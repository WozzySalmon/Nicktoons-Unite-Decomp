#ifndef GAME_TUNK80195D08_H
#define GAME_TUNK80195D08_H

#include "toshi/Defines.h"

// The object in lbl_80195D08. Only the member ATriggerCounter's slot 43 uses.
class TUnk80195D08 {
public:
    void Unk7F1C50C4() __asm__("fn_7F1C50C4");

    TUINT8 m_aUnk00[0x14]; // 0x00..0x13
    TINT m_iUnk14; // 0x14

    static TUnk80195D08 *ms_pSingleton __asm__("lbl_80195D08");
};

#endif
