#ifndef GAME_TUNK7F14934C_H
#define GAME_TUNK7F14934C_H

#include "game/AModelInstance.h"
#include "toshi/TMatrix44.h"
#include "toshi/TRef.h"
#include "toshi/TString8.h"

// The 0x18-byte helper embedded in APickupUnlimitedPower (at 0x328, stride
// 0x18). It owns the "powerupsmall" model and two optional models found by
// name; the code is in src/game/APickupSubquestToken.cpp. Its one-slot
// vtable is lbl_8007F708.
class TUnk7F14934C {
public:
    TUnk7F14934C();
    virtual ~TUnk7F14934C();

    void Unk7F1496F0(const TString8 &a_rName1, const TString8 &a_rName2, TFLOAT a_fUnkC, TFLOAT a_fUnk10);
    void Unk7F1498F4(TINT a_iUnk);
    void Unk7F149954(const TMatrix44 &a_rMatrix, TFLOAT a_fScale);
    void Unk7F149A38(const TMatrix44 &a_rMatrix);
    void Unk7F149A98();

    TRef<AModelInstance> m_aUnk0[2]; // 0x0, 0x4
    TRef<AModelInstance> m_oUnk8;    // 0x8
    TFLOAT m_fUnkC;                  // 0xC
    TFLOAT m_fUnk10;                 // 0x10
};

#endif
