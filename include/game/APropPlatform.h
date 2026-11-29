#ifndef GAME_APROGPLATFORM_H
#define GAME_APROGPLATFORM_H

#include "game/AWorldPropAnimated.h"
#include "game/TUnk7F0D5074.h"
#include "game/TUnk7F15000C.h"
#include "game/TUnk7F14FDE4.h"

// Placeholder for APropPlatform (its unit is still the original's code): a
// 0x260-byte world prop. Its main vtable is AWorldPropAnimated's
// lbl_8007A1A8, with no slot of its own changed, so it derives from that
// shared class; TUnk7F13ED24 supplies the list/vtable pointer at 0x150.
// The members are the ones APropPausedPlatform's code reads.
class APropPlatform : public AWorldPropAnimated {
    TDECLARE_CLASS();

public:
    APropPlatform() __asm__("fn_7F14E730");


    void Unk7F14FDE4(TUnk7F14E150 a_oEntry, TFLOAT a_fDeltaTime) __asm__("fn_7F14FDE4");
    void Unk7F14FC98(TUnk7F14E150 a_oEntry, TFLOAT a_fDeltaTime) __asm__("fn_7F14FC98");

    TINT m_iUnk170;           // 0x170
    TUINT8 m_aUnk174[0x20];   // 0x174
    TINT m_iUnk194;           // 0x194
    TINT m_iUnk198;           // 0x198
    TUINT8 m_aUnk19C[0x14];   // 0x19C
    TUnk7F15000C m_oUnk1B0;   // 0x1B0
    TUnk7F15000C m_oUnk1C0;   // 0x1C0
    TINT m_iUnk1D0;           // 0x1D0
    TUINT8 m_aUnk1D4[0xC];    // 0x1D4
    TVector4 m_vUnk1E0;       // 0x1E0
    TUINT8 m_aUnk1F0[0x34];   // 0x1F0
    TINT m_iUnk224;           // 0x224
    TUINT8 m_aUnk228[0x8];    // 0x228
    TUnk7F0D5074 m_oEntries;  // 0x230
};

#endif
