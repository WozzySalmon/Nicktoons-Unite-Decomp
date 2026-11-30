#ifndef GAME_TUNK801959A0_H
#define GAME_TUNK801959A0_H

#include "game/ANTWorldEntity.h"

class TVector4;

// The object whose pointer is at lbl_801959A0. Its unit is still the
// original's code, so the search function keeps its address's name. The
// callback is the object AWeapon passes to that search; its vtable is the
// table at 0x8008C9E8.
class TUnk801959A0Callback {
public:
    virtual TBOOL Unk1(ANTWorldEntity *a_pEntity) = 0;
};

// The search returns an array of 8-byte records: the entity in the first
// word, another word the callers don't read.
struct TUnk7F075B94Result {
    ANTWorldEntity *m_pEntity;
    void *m_pUnk04;
};

class ANTEntityManager;

class TUnk801959A0 {
public:
    void Unk7F075F0C(ANTEntityManager *a_pManager, TINT a_iUnk1, TINT a_iUnk2,
                     TFLOAT a_fUnk1, TFLOAT a_fUnk2, TFLOAT a_fUnk3, TFLOAT a_fUnk4) __asm__("fn_7F075F0C");
    TUnk7F075B94Result *Unk7F075B94(const void *a_pKey, TUINT32 *a_pCount, TUnk801959A0Callback *a_pCallback,
                      TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3, TFLOAT a_fRadius) __asm__("fn_7F075B94");
    // Registers a moved entity in the grid: the world prop's slots 12/14
    // call it with 0 when the squared move is positive (fn_7F075594).
    void Unk7F075594(ANTWorldEntity *a_pEntity, TINT a_iUnk) __asm__("fn_7F075594");

    static TUnk801959A0 *ms_pSingleton __asm__("lbl_801959A0");
};

#endif
