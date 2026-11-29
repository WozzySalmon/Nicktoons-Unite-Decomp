#ifndef GAME_TUNK801959A0_H
#define GAME_TUNK801959A0_H

#include "game/ANTWorldEntity.h"

// The object whose pointer is at lbl_801959A0. Its unit is still the
// original's code, so the search function keeps its address's name. The
// callback is the object AWeapon passes to that search; its vtable is the
// table at 0x8008C9E8.
class TUnk801959A0Callback {
public:
    virtual TBOOL Unk1(ANTWorldEntity *a_pEntity) = 0;
};

class TUnk801959A0 {
public:
    void *Unk7F075B94(void *a_pKey, TUINT32 *a_pCount, TUnk801959A0Callback *a_pCallback,
                      TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3) __asm__("fn_7F075B94");

    static TUnk801959A0 *ms_pSingleton __asm__("lbl_801959A0");
};

#endif
