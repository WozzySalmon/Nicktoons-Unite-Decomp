#ifndef GAME_TUNK7F1F0768_H
#define GAME_TUNK7F1F0768_H

#include "game/AModelInstance.h"
#include "toshi/TMatrix44.h"
#include "toshi/TString8.h"
#include "toshi/TVector4.h"

// The small "fx_dpshieldghost" effect (8 bytes) the Danny shield keeps three
// of at 0x180. Its functions are in the AShieldBob unit; the names are the
// addresses because no Toshi decomp has them.
class TUnk7F1F0768 {
public:
    void Unk7F1F0768Ctor() __asm__("fn_7F1F0768");
    void Unk7F1F0868(TINT a_iUnk) __asm__("fn_7F1F0868");
    void Unk7F1F0978(const TString8 &a_rName) __asm__("fn_7F1F0978");
    void Unk7F1F0AB0(const TMatrix44 &a_rcMatrix, TFLOAT a_fUnk1, TFLOAT a_fUnk2) __asm__("fn_7F1F0AB0");
    void Unk7F1F0B4C(const TVector4 &a_rcVec) __asm__("fn_7F1F0B4C");
    void Unk7F1F0B9C() __asm__("fn_7F1F0B9C");
    void Unk7F1F0BC4(TFLOAT a_fDeltaTime) __asm__("fn_7F1F0BC4");
    void Unk7F1F0C98(const TVector4 &a_rcVec) __asm__("fn_7F1F0C98");

    AModelInstance *m_pModel; // 0x0
    TFLOAT m_fUnk4;           // 0x4
};

#endif
