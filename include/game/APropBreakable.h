#ifndef GAME_APROPBREAKABLE_H
#define GAME_APROPBREAKABLE_H

#include "game/APropPickupable.h"
#include "game/TUnk7F069E78.h"

class TMatrix44;
class TVector4;
class TUnk7F160F98Target;

// Minimal placeholder for the parent of APropIgnitableBreakable, until the
// APropBreakable job's real header lands. It is 0x2A0 bytes and derives from
// APropPickupable, as the TClass parent says. The declarations are the
// differences between lbl_80087978 and APropPickupable's vtable
// (tools/vtdiff.py); their names and signatures match the real header.
class APropBreakable : public APropPickupable {
    TDECLARE_CLASS();

public:
    APropBreakable() __asm__("fn_7F160674");
    virtual ~APropBreakable(); // slot 1: fn_7F160758

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime) __asm__("fn_7F1610F0"); // slot 11
    virtual void Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut) __asm__("fn_7F160B9C"); // slot 33
    virtual void Unk7F0828CC(TUnk7F069E78 *a_pProperties) __asm__("fn_7F1608D0"); // slot 34
    virtual void Unk7F084654() __asm__("fn_7F161290"); // slot 35
    virtual TINT Unk7F084688() __asm__("fn_7F161710"); // slot 45
    virtual TBOOL Unk7F084694() __asm__("fn_7F1616F4"); // slot 47
    virtual TBOOL Unk7F0846A4() __asm__("fn_7F160B3C"); // slot 49
    virtual void Unk91() __asm__("fn_7F16123C"); // slot 91
    virtual void Unk92(const TMatrix44 &a_rcMatrix, const TVector4 &a_rcVec, TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3, TINT a_iUnk4) __asm__("fn_7F1609E4"); // slot 92
    virtual TUnk7F160F98Target *Unk93() __asm__("fn_7F1616FC"); // slot 93
    virtual TBOOL Unk94(TINT a_iUnk) __asm__("fn_7F1610D0"); // slot 94
    virtual void Unk95() __asm__("fn_7F161704"); // slot 95
    virtual void Unk96() __asm__("fn_7F160D7C"); // slot 96

    TUINT8 m_aPad24C[4];
    TFLOAT m_fUnk250;
    TFLOAT m_fUnk254;
    TUINT8 m_aPad258[0x2A0 - 0x258];
};

#endif
