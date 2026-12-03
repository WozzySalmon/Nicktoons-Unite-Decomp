#ifndef GAME_TUNK7F08B260_H
#define GAME_TUNK7F08B260_H

#include "game/TUnk7F08861C.h"

// A player component (vtable lbl_80056070, constructor fn_7F08B260): it
// marks the water props the player can spray.
class TUnk7F08B260 : public TUnk7F08861C {
public:
    TUnk7F08B260(ANTWorldEntity *a_pOwner) __asm__("fn_7F08B260");
    virtual ~TUnk7F08B260();

    virtual TINT Unk3();
    virtual void *Unk4();
    virtual TINT Unk5();
    virtual TINT Unk6();
    virtual TINT Unk7();
    virtual TFLOAT Unk9();
    virtual TINT Unk10(ANTWorldEntity &a_rTarget);
};

// The original emits these three after the static initialiser, in this order.
inline TINT TUnk7F08B260::Unk7() { return 1; }
inline TINT TUnk7F08B260::Unk6() { return 0; }
inline TINT TUnk7F08B260::Unk3() { return 3; }

#endif
