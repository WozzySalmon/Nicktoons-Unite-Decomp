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
    void Unk7F1D947C(void *a_pPickup, TFLOAT a_fUnk) __asm__("Unk7F1D947C__12TUnk7F1D9410Pvf");
    void Unk7F1DC898() __asm__("__16TUnk7F1DC898Beam");
    void Unk7F1DC960(TINT a_iUnk, TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3) __asm__("Unk7F1DC960__16TUnk7F1DC898Beamifff");
    void Unk7F1DCBC0(TINT a_iUnk) __asm__("_._16TUnk7F1DC898Beam");
    void Unk7F1DDA30() __asm__("Unk7F1DDA30__16TUnk7F1DC898Beam");
    void Unk7F1DD090(const TVector4 &a_rVector, TFLOAT a_fUnk) __asm__("Unk7F1DD090__16TUnk7F1DC898BeamRC8TVector4f");
    void Unk7F1DD880() __asm__("Unk7F1DD880__16TUnk7F1DC898Beam");
    void Unk7F1DCDE4(TVector4 *a_pTarget, TVector4 *a_pSource) __asm__("Unk7F1DCDE4__16TUnk7F1DC898BeamRC8TVector4T1");

    static TUnk80195D40 *ms_pSingleton __asm__("_t10TSingleton1Z12TUnk7F1D9410.ms_pSingleton");

    ANTCharEntity *m_pOwner; // 0x0: set to the enclosing character
    TUINT8 m_aUnk04[0x68];   // 0x4..0x6B
    TINT m_iUnk6C;           // 0x6C
    TUINT8 m_aUnk70[0x30];   // 0x70..0x9F
};

#endif
