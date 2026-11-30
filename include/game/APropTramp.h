#ifndef GAME_APROPTRAMP_H
#define GAME_APROPTRAMP_H

#include "game/AWorldPropAnimated.h"
#include "toshi/TMatrix44.h"

class TUnk7F069E78;
class APropPlatform;

// A trampoline prop (0x1A0 bytes): its unit, game/Unk7F15C208.cpp, is not
// decompiled yet. Its TClass parent is AWorldPropAnimated and its main vtable
// is lbl_80086480. Only the slots and members that APropAnemone's code reads
// are declared here.
class APropTramp : public AWorldPropAnimated {
    TDECLARE_CLASS();

public:
    APropTramp() __asm__("fn_7F15C2A0");
    // fn_7F15C34C builds the trampoline carried by APropTrampPlatform. It
    // takes the pooled name (unused by the constructor) and its owner.
    APropTramp(const TPString8 &a_rName, APropPlatform *a_pOwner) __asm__("fn_7F15C34C");
    virtual ~APropTramp(); // slot 1: fn_7F15C5B0

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime) __asm__("fn_7F15C7D8"); // slot 11
    virtual void Unk7F083FF4(const TMatrix44 &a_rcTransform) __asm__("fn_7F15C6F0"); // slot 12
    virtual void Unk7F084118(const TVector4 &a_rcPosition) __asm__("fn_7F15C764"); // slot 14
    virtual void Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3) __asm__("fn_7F15CCA4"); // slot 32
    virtual void Unk7F0828CC(TUnk7F069E78 *a_pProperties) __asm__("fn_7F15CEE4"); // slot 34
    virtual void Unk7F082B04(const TVector4 &a_rcColour) __asm__("fn_7F15D254"); // slot 66
    virtual void Unk7F13D4A4() __asm__("fn_7F15CFA0"); // slot 81
    virtual void Unk7F07DB8C() __asm__("fn_7F15D098"); // slot 84

    TINT m_iUnk170;            // 0x170
    TUINT8 m_aUnk174[0x1C];    // 0x174..0x18F
    TFLOAT m_fUnk190;          // 0x190
    TINT m_iUnk194;            // 0x194
    TINT m_iUnk198;            // 0x198
    TINT m_iUnk19C;            // 0x19C
};

#endif
