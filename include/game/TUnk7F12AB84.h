#ifndef GAME_TUNK7F12AB84_H
#define GAME_TUNK7F12AB84_H

#include "toshi/Defines.h"
#include "game/TUnk7F129738.h"

// The stack of spare DoodleBob state objects (0x70 bytes). The static pointer
// at lbl_80195B98 is the one the projectile and weapon share. Its vtable
// pointer is at 0x6C; slot 1 is the deleting destructor (fn_7F12ABCC).
// The count-and-items list at manager + 8 (24 entries).
class TUnk7F12AD64List {
public:
    TINT m_iCount;                // 0
    TUnk7F129738 *m_apItems[24];  // 4

    void Unk7F12AD64(TUnk7F129738 *const *a_ppItem);
    TUnk7F129738 **Unk7F12AD8C();
};

class TUnk7F12AB84 {
public:
    TUINT8 m_aUnk00[0x8];   // 0x0..0x7
    TUnk7F12AD64List m_oList; // 0x8..0x67: the pool's count and 24 entries

    TUnk7F12AB84();
    virtual ~TUnk7F12AB84(); // the deleting destructor (fn_7F12ABCC)

    static TUnk7F12AB84 *ms_pSingleton __asm__("lbl_80195B98");

    void Unk7F12AC20();
    void Unk7F12AC94();
    TUnk7F129738 *Unk7F12ACFC();
    void Unk7F12AD24(TUnk7F129738 *a_pObj);

};

#endif
