#ifndef GAME_TUNK7F1808E0BASE_H
#define GAME_TUNK7F1808E0BASE_H

#include "game/ANTWorldEntity.h"


// The base of the callback object in AProjectileFlare's search: seven
// functions, then the destructor in slot 8. The functions the callback
// doesn't override belong to game/Unk7F067CF8.cpp and keep their addresses'
// names. Its vtable is in that unit (lbl_8004FEF0).
class TUnk7F1808E0Base {
public:
    virtual TINT Unk1() __asm__("fn_7F0698E0");
    virtual TINT Unk2() __asm__("fn_7F0698E8");
    virtual TINT Unk3() __asm__("fn_7F0698F0");
    // Slot 4 tests a surface normal (fn_7F0698F8 returns TFALSE; the
    // ground search below and the AI network's probe override it).
    virtual TBOOL Unk4(const TVector4 &a_rcNormal) __asm__("fn_7F0698F8");
    virtual TBOOL Unk5(TUnk7F068444 *a_pHit) __asm__("fn_7F06984C");
    virtual void Unk6() __asm__("fn_7F069900");
    virtual TBOOL Unk7(ANTWorldEntity *a_pEntity) __asm__("fn_7F069740");
};

// A ground search callback (vtable lbl_8004FF50, also in
// game/Unk7F067CF8.cpp): slot 4 accepts the surfaces whose normal points
// up enough (fn_7F06997C dots it with VEC_NEGY), slots 5 and 7 return
// TFALSE. Its destructor (fn_7F069948, slot 8) isn't declared: an asm name
// on a virtual destructor breaks the derived classes' destructors.
class TUnk8004FF50 : public TUnk7F1808E0Base {
public:
    virtual TBOOL Unk4(const TVector4 &a_rcNormal) __asm__("fn_7F06997C");
    virtual TBOOL Unk5(TUnk7F068444 *a_pHit) __asm__("fn_7F069938");
    virtual TBOOL Unk7(ANTWorldEntity *a_pEntity) __asm__("fn_7F069940");
};

#endif
