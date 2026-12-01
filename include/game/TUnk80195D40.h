#ifndef GAME_TUNK80195D40_H
#define GAME_TUNK80195D40_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"

class ANTCharEntity;

// Placeholder for the object whose pointer is at lbl_80195D40. Only the
// function APickupSolid's constructor calls on it is known; its own unit is
// still the original's code. The name is the singleton's address.
class TUnk80195D40 {
public:
    // The caller passes the pickup and 2.0f; fn_7F1D947C uses only its this
    // (checked in its own code), but the original's caller has both.
    void Unk7F1D947C(void *a_pPickup, TFLOAT a_fUnk) __asm__("fn_7F1D947C");
    void Unk7F1DC898() __asm__("fn_7F1DC898");
    void Unk7F1DC960(TINT a_iUnk, TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3) __asm__("fn_7F1DC960");
    void Unk7F1DCBC0(TINT a_iUnk) __asm__("fn_7F1DCBC0");
    void Unk7F1DDA30() __asm__("fn_7F1DDA30");
    void Unk7F1DD090(const TVector4 &a_rVector, TFLOAT a_fUnk) __asm__("fn_7F1DD090");
    void Unk7F1DD880() __asm__("fn_7F1DD880");
    void Unk7F1DCDE4(TVector4 *a_pTarget, TVector4 *a_pSource) __asm__("fn_7F1DCDE4");

    static TUnk80195D40 *ms_pSingleton __asm__("lbl_80195D40");

    ANTCharEntity *m_pOwner; // 0x0: set to the enclosing character
    TUINT8 m_aUnk04[0x68];   // 0x4..0x6B
    TINT m_iUnk6C;           // 0x6C
    TUINT8 m_aUnk70[0x30];   // 0x70..0x9F
};

#endif
