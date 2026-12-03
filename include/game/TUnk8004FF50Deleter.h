#ifndef GAME_TUNK8004FF50DELETER_H
#define GAME_TUNK8004FF50DELETER_H

// The ground search callback whose vtable is lbl_8004FF50 (game/Unk7F069938.cpp).
// The original's class has only inline virtual functions, so its unit (the only
// one with #pragma implementation) emits the vtable first and the functions
// after it, in declaration order. The header's TUnk8004FF50 stands for the
// same class in the AI network and the character entity (its vtable has no
// destructor slot there), so this one has a name of its own.
#pragma interface

#include "game/TUnk7F1808E0Base.h"

class TUnk8004FF50Deleter : public TUnk7F1808E0Base {
public:
    virtual TBOOL Unk5(TUnk7F068444 *) __asm__("fn_7F069938");
    virtual TBOOL Unk7(ANTWorldEntity *) __asm__("fn_7F069940");
    virtual ~TUnk8004FF50Deleter();
    virtual TBOOL Unk4(const TVector4 &a_rcNormal) __asm__("fn_7F06997C");
};

#endif
