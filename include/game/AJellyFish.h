#ifndef GAME_AJELLYFISH_H
#define GAME_AJELLYFISH_H

#include "game/ANTWorldEntityAnimated.h"
#include "game/TUnk7F15000C.h"

class TPString8;

// Placeholder for AJellyFish (its own unit, game/Unk7F0D38A4.cpp, is still
// the original's code). Only the members and functions other units read are
// declared. The vtable is at lbl_800635B0; slots 81-95 are listed here so
// that slot 96 gets its real vtable offset.
class AJellyFish : public ANTWorldEntityAnimated {
public:
    // fn_7F0D4058 sets the jellyfish's state (a_iUnk 0..5).
    void Unk7F0D4058(TINT a_iUnk) __asm__("fn_7F0D4058");
    // fn_7F0D4B14 moves it towards its current goal; fn_7F0D4D1C makes it
    // face a target (a_iUnk 0 or 1).
    TINT Unk7F0D4B14() __asm__("fn_7F0D4B14");
    void Unk7F0D4D1C(TINT a_iUnk) __asm__("fn_7F0D4D1C");

    virtual void Unk7F13D4A4() __asm__("fn_7F13D4A4"); // slot 81
    virtual void Unk7F13E2B8() __asm__("fn_7F13E2B8"); // slot 82
    virtual TFLOAT Unk7F13DC64(const class TPString8 &a_rName, TFLOAT a_fSpeed, TBOOL a_bLoop) __asm__("fn_7F13DC64"); // slot 83
    virtual void Unk7F1505B0() __asm__("fn_7F1505B0"); // slot 84
    // Slot 85 is an empty function; the platforms' slot-32 overrides call it
    // with no arguments set. Slot 86 compares r4 and r5 as vectors and keeps
    // f1 (fn_7F14F90C); APropPausedPlatform's update calls it.
    virtual void Unk7F150928() __asm__("fn_7F150928"); // slot 85
    virtual void Unk7F14F90C(TUnk7F15000C a_oPos1, TUnk7F15000C a_oPos2,
                             TFLOAT a_fDeltaTime) __asm__("fn_7F14F90C"); // slot 86
    virtual TBOOL Unk7F15000C(TUnk7F15000C a_oPos1, TUnk7F15000C a_oPos2,
                              TVector4 *a_pVector, TFLOAT a_fUnk) __asm__("fn_7F15000C"); // slot 87
    virtual void Unk7F14FEEC(const TVector4 &a_rVec1, const TVector4 &a_rVec2,
                             TVector4 *a_pOut, TFLOAT a_fStep) __asm__("fn_7F14FEEC"); // slot 88
    virtual void Unk89() __asm__("fn_7F0D43AC"); // slot 89
    virtual void Unk90() __asm__("fn_7F0D3BCC"); // slot 90
    virtual void Unk91() __asm__("fn_7F0D3C04"); // slot 91
    virtual void Unk92() __asm__("fn_7F0D3C78"); // slot 92
    virtual void Unk93() __asm__("fn_7F0D3D58"); // slot 93
    virtual void Unk94() __asm__("fn_7F0D3CE8"); // slot 94
    virtual void Unk95() __asm__("fn_7F0D4E44"); // slot 95
    // Slot 96: given the translation at 0x60 and the one at 0x1C0, writes
    // a third vector (the jellyfish's facing direction).
    virtual void Unk7F0D4780(const TVector4 &a_rFrom, const TVector4 &a_rTo, TVector4 &a_rOut) __asm__("fn_7F0D4780");

    TUINT8 m_aUnk150[0x70]; // 0x150..0x1BF
    TVector4 m_vTranslation1C0; // 0x1C0
    TUINT8 m_aUnk1D0[0x264 - 0x1D0]; // 0x1D0..0x263
    // Compared with 2 by AJellyFishBehaviour's slot 35.
    TINT m_iUnk264; // 0x264
    TUINT8 m_aUnk268[0x280 - 0x268]; // 0x268..0x27F
};

#endif
