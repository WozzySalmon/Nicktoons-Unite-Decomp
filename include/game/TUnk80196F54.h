#ifndef GAME_TUNK80196F54_H
#define GAME_TUNK80196F54_H

#include "toshi/TPString8.h"

// The pooled string at lbl_80196F54, shared by the shakable props: it holds
// their "Type" string. It lives in .sdata, so a static member is used to get
// the compiler to address it through r13.
class TUnk80196F54 {
public:
    static TPooledString8 *ms_pSingleton __asm__("lbl_80196F54");
};

#endif
