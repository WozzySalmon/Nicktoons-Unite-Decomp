#ifndef GAME_ASHIELDJIMMY_H
#define GAME_ASHIELDJIMMY_H

#include "game/AShield.h"
#include "game/TUnk7F1EE708.h"

// Jimmy's shield (0x1B0 bytes, TClass parent AShield), the parent of
// AShieldCalamitous. Its unit, game/Unk7F1ED53C.cpp, is still a stub: the
// functions keep their addresses' names. The slots are the ones whose
// function differs from AShield's (its vtable lbl_8009D1A0).
class AShieldJimmy : public AShield {
    TDECLARE_CLASS();

public:
    AShieldJimmy(void *a_pUnk, TFLOAT a_fUnk) __asm__("fn_7F1EE01C");
    // fn_7F1EE124 (renamed _._12AShieldJimmy): stores the vtables, destroys
    // the three objects at 0x180 and calls AShield's destructor.
    virtual ~AShieldJimmy(); // slot 1

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime) __asm__("fn_7F1EE2B8"); // slot 11
    virtual void Unk7F084118(const TVector4 &a_rcPosition) __asm__("fn_7F1EE31C"); // slot 14
    virtual void Unk7F1ECAC4() __asm__("fn_7F1EE1E0"); // slot 81
    virtual void Unk7F1ECBF8() __asm__("fn_7F1EE264"); // slot 82
    virtual void Unk7F1ECD24(const TVector4 &a_rPosition, const TVector4 &a_rDirection) __asm__("fn_7F1EE3A0"); // slot 83

    TUnk7F1EE708 m_aUnk180[3]; // 0x180, 0x190, 0x1A0
};

#endif
