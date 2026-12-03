#ifndef TOSHI_TBITFIELD_H
#define TOSHI_TBITFIELD_H

#include "toshi/Defines.h"

// Toshi's fixed-size set of bits (OpenBarnyard's TBitField). The word of a
// bit is a_iBitNum / 32: with a constant bit number GCC still keeps that
// index (0) in a register, so Set gives `li rN,0; lwzx; ori/rlwinm; stwx`.
template <TUINT NUM_BITS>
class TBitField {
public:
    enum { MIN_NUM_BITS = 8 * sizeof(TUINT32) };

    TBitField()
    {
        for (TINT i = 0; i < (TINT)(sizeof(m_Values) / sizeof(*m_Values)); i++)
            m_Values[i] = 0;
    }

    void Set(TINT a_iBitNum, TBOOL a_bSet)
    {
        TUINT uiBit = 1 << (a_iBitNum % NUM_BITS);

        if (a_bSet)
            m_Values[a_iBitNum / MIN_NUM_BITS] |= uiBit;
        else
            m_Values[a_iBitNum / MIN_NUM_BITS] &= ~uiBit;
    }

    TBOOL IsSet(TINT a_iBitNum) const
    {
        return (m_Values[a_iBitNum / MIN_NUM_BITS] & (1 << (a_iBitNum % NUM_BITS))) != 0;
    }

    TUINT32 m_Values[(NUM_BITS + MIN_NUM_BITS - 1) / MIN_NUM_BITS];
};

#endif
