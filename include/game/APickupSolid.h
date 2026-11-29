#ifndef GAME_APICKUPSOLID_H
#define GAME_APICKUPSOLID_H

#include "game/APickup2.h"

// A solid pickup (0x19C bytes). Its TClass parent is APickup2, so it derives
// from that shared class. tools/vtdecl.py
// (lbl_8007F028 against lbl_8007C168) lists only these changed slots; the
// other 73 slots, including slot 34 and the TUnk7F13ED24 base at 0x100, come
// from APickup2. The three vtable pointers are at 0x14, 0x18 and 0x104.
class APickupSolid : public APickup2 {
public:
    static TClass ms_oClass;

    APickupSolid(TINT a_iUnk, const TString8 &a_rName, TFLOAT a_fUnk) __asm__("fn_7F147BEC");
    virtual ~APickupSolid() {}

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime) __asm__("fn_7F147D0C"); // slot 11
    virtual void Unk7F1428AC() __asm__("fn_7F147E3C"); // slot 72
    virtual TINT Unk73() __asm__("fn_7F148354");      // slot 73
    virtual void Unk7F1429D8() __asm__("fn_7F147E08"); // slot 74
    virtual void Unk7F142F50() __asm__("fn_7F147E70"); // slot 75
    virtual void Unk7F142384() __asm__("fn_7F147C90"); // slot 77

    TUINT8 m_aUnk180[0x20]; // 0x180..0x19F
};

#endif
