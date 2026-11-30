#ifndef GAME_TUNK80195B98_H
#define GAME_TUNK80195B98_H

#include "toshi/Defines.h"

class TUnk7F12ACFC;

// The 0x70-byte object whose constructor (fn_7F12AB84) stores it in
// lbl_80195B98. Its unit is still the original's code, so the constructor
// keeps its address's name. The virtual destructor is at vtable slot 0 of
// the vtable pointer at +0x6C; `delete` calls it with the in-charge flag 3.
class TUnk80195B98 {
public:
    TUnk80195B98() __asm__("fn_7F12AB84");
    virtual ~TUnk80195B98();

    TUnk7F12ACFC *Create() __asm__("fn_7F12ACFC");
    void Release(TUnk7F12ACFC *a_pObj) __asm__("fn_7F12AD24");

    static TUnk80195B98 *ms_pSingleton __asm__("lbl_80195B98");

    TUINT8 m_aUnk[0x6C]; // 0x0..0x6B; the vtable pointer follows at 0x6C
};

#endif
