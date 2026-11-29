#ifndef GAME_APROPDOOR_H
#define GAME_APROPDOOR_H

#include "game/AWorldPropAnimated.h"

// A door (0x1A0 bytes). Its unit, game/Unk7F13F35C.cpp, is not decompiled
// yet; its constructor is fn_7F13F380 and its destructor fn_7F13F418. Its
// main vtable is lbl_8007A940: the slots below are the ones whose function
// differs from AWorldPropAnimated's (tools/vtdecl.py); slot 43 is pure.
// lbl_8007A920 is its table for TUnk7F13ED24 (the destructor and slot 34's
// function).
class APropDoor : public AWorldPropAnimated {
    TDECLARE_CLASS();

public:
    APropDoor() __asm__("fn_7F13F380");
    virtual ~APropDoor(); // slot 1

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime) __asm__("fn_7F13F7B4"); // slot 11
    virtual void Unk7F083FF4(const TMatrix44 &a_rcTransform) __asm__("fn_7F13F5BC"); // slot 12
    virtual void Unk7F084118(const TVector4 &a_rcPosition) __asm__("fn_7F13F6B8"); // slot 14
    virtual void Unk7F0828CC(class TUnk7F069E78 *a_pProperties) __asm__("fn_7F13FBF4"); // slot 34
    virtual void Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2) = 0; // slot 43: pure in APropDoor
    virtual void Unk7F082B04(const TVector4 &a_rcColour) __asm__("fn_7F13FB80"); // slot 66

    void Unk7F13F93C() __asm__("fn_7F13F93C");
    void Unk7F13F9B4() __asm__("fn_7F13F9B4");
    void Unk7F13FA20() __asm__("fn_7F13FA20");
    void Unk7F13FA54(const TPString8 &a_rName) __asm__("fn_7F13FA54"); // fn_7F1404B4 passes a pooled string

    TINT m_iUnk170;                         // 0x170: the trigger's state in APropDoorTrigger
    TINT m_iUnk174;                         // 0x174
    TUINT8 m_aUnk178[0x1A0 - 0x178];        // 0x178..0x19F
};

#endif
