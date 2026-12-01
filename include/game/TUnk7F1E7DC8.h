#ifndef GAME_TUNK7F1E7DC8_H
#define GAME_TUNK7F1E7DC8_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"

class ANTCharEntity;
class TVector4;

// The 0x50-byte helper APlankton constructs twice. Its own unit is still the
// original's code; the functions here are the ones APlankton calls.
class TUnk7F1E7DC8 {
public:
    TUnk7F1E7DC8() __asm__("fn_7F1E7DC8");
    void Unk7F1DD880() __asm__("fn_7F1DD880");
    void Unk7F1E7E3C(TINT a_iUnk) __asm__("fn_7F1E7E3C");
    void Unk7F1E8444(TFLOAT a_fDeltaTime) __asm__("fn_7F1E8444");
    TBOOL Unk7F1E8950() __asm__("fn_7F1E8950");
    void Unk7F1E7F18(const TVector4 &a_rPosition, const TVector4 &a_rVec, ANTCharEntity *a_pEntity) __asm__("fn_7F1E7F18");

    TVector4 m_vUnk00;     // 0x00
    TFLOAT m_fUnk10;       // 0x10
    TUINT8 m_aUnk14[0x3C]; // 0x14..0x4F
};

#endif
