#ifndef GAME_TUNK80195960_H
#define GAME_TUNK80195960_H

#include "game/ANTWorldEntityAnimated.h"
#include "toshi/TPString8.h"

// Placeholder for the object whose pointer is at lbl_80195960 (its own unit
// is still the original's code): ASBL1SandyEscortState calls it the state
// controller. It is an animated world entity: its constructor
// (fn_7F06FB78) starts with ANTWorldEntityAnimated's. The functions
// below keep their addresses' names.
class TUnk7F01F518;

class TUnk80195960 : public ANTWorldEntityAnimated {
public:
    TINT Unk7F073118(const TPString8 &a_rName) __asm__("fn_7F073118");
    TFLOAT Unk7F0736D4(const TPString8 &a_rName) __asm__("fn_7F0736D4");
    TBOOL Unk7F073500(const TPString8 &a_rName) __asm__("fn_7F073500");
    void Unk7F070FF4(TINT a_iUnk) __asm__("fn_7F070FF4");
    void Unk7F071F60(TINT a_iValue, TFLOAT a_f1, TFLOAT a_f2) __asm__("fn_7F071F60");
    void Unk7F071614(const class TVector2 &a_rAxes) __asm__("fn_7F071614");
    void Unk7F2AC424(TFLOAT a_fDeltaTime) __asm__("fn_7F2AC424");
    // The address of m_vUnk1A0.
    const TVector4 *Unk7F0729A4() __asm__("fn_7F0729A4");
    TFLOAT Unk7F07293C() __asm__("fn_7F07293C");

    TUINT8 m_aUnk150[0x164 - 0x150];
    TUnk7F01F518 *m_pUnk164; // 0x164
    TUINT8 m_aUnk168[0x10]; // 0x168..0x177
    TINT m_iUnk178; // 0x178: APropPlayerTeleport sets this when it teleports
    TUINT8 m_aUnk17C[0x1A0 - 0x17C]; // 0x17C..0x19F
    TVector4 m_vUnk1A0; // 0x1A0: the position ADeathZone measures respawn points from (fn_7F15EED4)

    static TUnk80195960 *ms_pSingleton __asm__("lbl_80195960");
};

#endif
