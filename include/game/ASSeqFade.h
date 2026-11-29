#ifndef GAME_ASSEQFADE_H
#define GAME_ASSEQFADE_H

#include "toshi/TObject.h"
#include "toshi/Defines.h"
#include "game/AGameState.h"

// Screen fades of the scripted sequences (0x1C bytes), as in OpenBarnyard's
// ASSeqFade. This version keeps the overlay colour as floats in [0, 1] and
// uses the state's second colour slot. The code is in
// src/game/ASSeqFade.cpp.
class ASSeqFade : public TObject {
    TDECLARE_CLASS();

public:
    ASSeqFade();
    virtual ~ASSeqFade();

    // Shows the overlay right away (a_bOpaque) or prepares fading in
    // from a clear screen.
    void Reset(TBOOL a_bOpaque) __asm__("fn_7F23CAA8");
    void FadeIn(TFLOAT a_fDuration, TFLOAT a_fUnk) __asm__("fn_7F23CB54");
    void FadeOut(TBOOL a_bReset, TFLOAT a_fDuration, TFLOAT a_fUnk) __asm__("fn_7F23CBC4");
    void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F23CC68");
    TBOOL Unk7F23CDAC() const __asm__("fn_7F23CDAC");

    // OpenBarnyard's inline IsOver. Update's first test is made through
    // it, and the compiler then keeps the two comparisons in different
    // condition registers (as in the original). TSTRIPPED removes the copy
    // GCC writes with -fno-weak; it has no data of its own.
    TBOOL IsOver() const TSTRIPPED;

    TINT m_bFadingIn;       // 0x4
    TFLOAT m_fDuration;     // 0x8
    TFLOAT m_fTime;         // 0xC
    TFLOAT m_fUnk10;        // 0x10: alpha at the end of the fade
    TFLOAT m_fAlpha;        // 0x14
    TFLOAT m_fUnk18;        // 0x18: alpha when the fade started
};

inline TBOOL ASSeqFade::IsOver() const
{
    return m_fTime >= m_fDuration;
}

#endif
