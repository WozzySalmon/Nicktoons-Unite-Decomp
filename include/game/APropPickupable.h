#ifndef GAME_APROPPICKUPABLE_H
#define GAME_APROPPICKUPABLE_H

#include "game/AWorldPropAnimated.h"
#include "toshi/TVector4.h"

// The base of the pickupable props (0x24C bytes). Its unit is
// game/Unk7F1684F4.cpp, which is still the original's code: the constructor
// is fn_7F16877C and the destructor fn_7F168968. The main vtable is
// lbl_80088D08; tools/vtdiff.py against AWorldPropAnimated's gives the
// overrides below and the eight new slots, 84-91.
class APropPickupable : public AWorldPropAnimated {
    TDECLARE_CLASS();

public:
    APropPickupable(TINT a_i188, TINT a_i18C, TFLOAT a_f190, TFLOAT a_f1F8, TFLOAT a_f200) __asm__("fn_7F16877C");
    virtual ~APropPickupable(); // slot 1

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime) __asm__("fn_7F168BA8"); // slot 11
    virtual void Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut) __asm__("fn_7F1692E8"); // slot 33
    virtual void Unk7F0828CC(class TUnk7F069E78 *a_pProperties) __asm__("fn_7F1689B0"); // slot 34 and TUnk7F13ED24 slot 2
    virtual void Unk7F084654() __asm__("fn_7F169A2C"); // slot 35
    virtual TBOOL Unk7F08469C() __asm__("fn_7F16A154"); // slot 48
    virtual TBOOL Unk7F0846A4() __asm__("fn_7F16A11C"); // slot 49

    virtual void Unk84() __asm__("fn_7F169844"); // slot 84
    virtual void Unk85() __asm__("fn_7F16A18C"); // slot 85
    virtual void Unk86() __asm__("fn_7F16A194"); // slot 86
    virtual void Unk87() __asm__("fn_7F16A1AC"); // slot 87
    virtual void Unk88() __asm__("fn_7F168AB8"); // slot 88
    virtual void Unk89() __asm__("fn_7F16A19C"); // slot 89
    virtual void Unk90() __asm__("fn_7F16A1A4"); // slot 90
    virtual void Unk91() __asm__("fn_7F16A034"); // slot 91

    TVector4 m_vUnk170; // 0x170: zero in the parent's constructor
    TUINT8 m_aUnk180[0x24C - 0x180]; // 0x180..0x24B
};

#endif
