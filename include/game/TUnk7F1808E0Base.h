#ifndef GAME_TUNK7F1808E0BASE_H
#define GAME_TUNK7F1808E0BASE_H

#include "game/ANTWorldEntity.h"

struct TUnk7F063540Hit;

// The base of the callback object in AProjectileFlare's search: seven
// functions, then the destructor in slot 8. The functions the callback
// doesn't override belong to game/Unk7F067CF8.cpp and keep their addresses'
// names. Its vtable is in that unit (lbl_8004FEF0).
class TUnk7F1808E0Base {
public:
    virtual TINT Unk1() __asm__("fn_7F0698E0");
    virtual TINT Unk2() __asm__("fn_7F0698E8");
    virtual TINT Unk3() __asm__("fn_7F0698F0");
    virtual void Unk4() __asm__("fn_7F0698F8");
    virtual TBOOL Unk5(TUnk7F063540Hit *a_pHit) __asm__("fn_7F06984C");
    virtual void Unk6() __asm__("fn_7F069900");
    virtual TBOOL Unk7(ANTWorldEntity *a_pEntity) __asm__("fn_7F069740");
};

#endif
