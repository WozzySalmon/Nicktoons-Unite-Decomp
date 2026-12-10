#ifndef GAME_TUNK80195D1C_H
#define GAME_TUNK80195D1C_H

#include "toshi/Defines.h"
#include "game/TUnkSingletonBase.h"
#include "toshi/T2Array.h"

class TUnk80195D1C : public TUnkSingletonBase<TUnk80195D1C> { // 0x28 bytes, vtable at 0x24
public:
    TUnk80195D1C();
    virtual ~TUnk80195D1C();

    TINT Unk7F1C77F8(TINT a_iIndex);
    void Unk7F1C779C(TINT a_iIndex, TINT a_iAmount);
    void Unk7F1C7740(TINT a_iIndex, TINT a_iDelta);
    // Stores the 16-bit sum of the four counters in g_oTheApp's 0x6C object.
    void Unk7F1C7934();
    // Shares counter a_iIndex out between the players that are there, then clears it.
    void Unk7F1C7808(TINT a_iIndex);
    void Unk7F1C796C();
    // Inline: Unk7F1C7934's sum loads the whole word through it (a direct
    // m_aiOld[i] is narrowed to an lhz before inlining).
    TINT GetOld(TINT a_iIndex) const TSTRIPPED;
    static TBOOL IsSingletonCreated() TSTRIPPED;
    static TUnk80195D1C *ms_pSingleton __asm__("lbl_80195D1C");

    T2Array<TINT, 4> m_aiOld; // 0x4..0x13: copied to 0x14 by fn_7F1D6084
    T2Array<TINT, 4> m_aiNew; // 0x14..0x23: the current four controller words
};

inline TINT TUnk80195D1C::GetOld(TINT a_iIndex) const
{
    return m_aiOld[a_iIndex];
}

inline TBOOL TUnk80195D1C::IsSingletonCreated()
{
    return ms_pSingleton != TNULL;
}

#endif
