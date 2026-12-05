#ifndef GAME_TUNK80195D1C_H
#define GAME_TUNK80195D1C_H

#include "toshi/Defines.h"
#include "game/TUnkSingletonBase.h"
#include "toshi/T2Array.h"

class TUnk80195D1C : public TUnkSingletonBase<TUnk80195D1C> { // 0x28 bytes, vtable at 0x24
public:
    TUnk80195D1C() __asm__("fn_7F1C76B4"); // fn_7F1C76B4
    virtual ~TUnk80195D1C();

    TINT Unk7F1C77F8(TINT a_iIndex) __asm__("fn_7F1C77F8");
    void Unk7F1C779C(TINT a_iIndex, TINT a_iAmount) __asm__("fn_7F1C779C");
    void Unk7F1C7740(TINT a_iIndex, TINT a_iDelta) __asm__("fn_7F1C7740");
    void Unk7F1C7934() __asm__("fn_7F1C7934");
    // Shares counter a_iIndex out between the players that are there, then clears it.
    void Unk7F1C7808(TINT a_iIndex) __asm__("fn_7F1C7808");
    void Unk7F1C796C() __asm__("fn_7F1C796C");
    static TBOOL IsSingletonCreated() { return ms_pSingleton != TNULL; }
    static TUnk80195D1C *ms_pSingleton __asm__("lbl_80195D1C");

    T2Array<TINT, 4> m_aiOld; // 0x4..0x13: copied to 0x14 by fn_7F1D6084
    TINT m_aiNew[4];      // 0x14..0x23: the current four controller words
};

#endif
