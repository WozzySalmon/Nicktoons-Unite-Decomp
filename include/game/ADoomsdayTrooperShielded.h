#ifndef GAME_ADOOMSDAYTROOPERSHIELDED_H
#define GAME_ADOOMSDAYTROOPERSHIELDED_H

#include "game/ADoomsdayTrooper.h"

// A shielded Doomsday trooper (0x610 bytes). Its TClass parent and its
// constructor's parent are ADoomsdayTrooper; its main vtable lbl_800628B0
// differs from lbl_800613A0 in only six slots (tools/vtdiff.py), so it
// derives from that shared class and declares only those six. The types and
// names come from the shared headers; the functions are from its vtable.
class ADoomsdayTrooperShielded : public ADoomsdayTrooper {
public:
    static TClass ms_oClass;

    ADoomsdayTrooperShielded(TINT a_iUnk = 0) __asm__("fn_7F0D3458");
    virtual ~ADoomsdayTrooperShielded(); // slot 1: fn_7F0D34AC

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime) __asm__("fn_7F0D3514"); // slot 11
    virtual void Unk7F083414() __asm__("fn_7F0D3534"); // slot 20
    virtual void Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut) __asm__("fn_7F0D3554"); // slot 33
    virtual TINT Unk145() __asm__("fn_7F0D3614"); // slot 145
    virtual void Unk7F0BCCC0() __asm__("fn_7F0D34F4"); // slot 147
    virtual void Unk7F0D17D0() __asm__("fn_7F0D360C"); // slot 179

};

#endif
