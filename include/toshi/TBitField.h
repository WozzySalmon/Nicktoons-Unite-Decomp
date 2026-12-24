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

    // Clears every bit: the same loop as the constructor (OpenToshi's
    // T2_FOREACH_ARRAY). Where it is inlined decides the shape: in a
    // constructor body after the member initialisers (AProjectileDoodleBob,
    // AAIBehaviour::ResetComponent) it counts the index down with `subic.`, loading the
    // stored 0 before the count; elsewhere (AEnemy's constructor) loop.c
    // turns it into a pointer compare.
    void Clear()
    {
        for (TINT i = 0; i < (TINT)(sizeof(m_Values) / sizeof(*m_Values)); i++)
            m_Values[i] = 0;
    }
    TBOOL IsSet(TINT a_iBitNum) const
    {
        return (m_Values[a_iBitNum / MIN_NUM_BITS] & (1 << (a_iBitNum % NUM_BITS))) != 0;
    }

    // The word a bit is in, and its mask in that word. A one-word field needs
    // no division. Names made up.
    static TINT WordIndex(TINT a_iBitNum) { return NUM_BITS <= MIN_NUM_BITS ? 0 : a_iBitNum / MIN_NUM_BITS; }
    static TUINT BitMask(TINT a_iBitNum) { return 1U << (NUM_BITS <= MIN_NUM_BITS ? a_iBitNum : a_iBitNum % MIN_NUM_BITS); }

    // A second form of Set and IsSet, for one-word fields: the word index
    // is a local 0 and the bit number is not reduced. With a variable bit
    // the index then folds away, except on Set's clear path, where GCC
    // reuses the register known to hold the TFALSE (`lwzx rA,rB,rFlag`).
    // The entity slot-6 copies in ACalamitous and ACrocker store their
    // component flags with it (TBitField's own forms divide the bit number).
    void SetBit(TINT a_iBitNum, TBOOL a_bSet)
    {
        TINT iIndex = WordIndex(a_iBitNum);
        TUINT uiBit = BitMask(a_iBitNum);

        if (a_bSet)
            m_Values[iIndex] |= uiBit;
        else
            m_Values[iIndex] &= ~uiBit;
    }

    // Flips one bit, written like Set and IsSet (AGhost's slot 106).
    void Toggle(TINT a_iBitNum)
    {
        TUINT uiBit = 1 << (a_iBitNum % NUM_BITS);
        if (m_Values[a_iBitNum / MIN_NUM_BITS] & uiBit)
            m_Values[a_iBitNum / MIN_NUM_BITS] &= ~uiBit;
        else
            m_Values[a_iBitNum / MIN_NUM_BITS] |= uiBit;
    }

    TBOOL IsBitSet(TINT a_iBitNum) const
    {
        return (m_Values[WordIndex(a_iBitNum)] & BitMask(a_iBitNum)) != 0;
    }

    TUINT32 m_Values[(NUM_BITS + MIN_NUM_BITS - 1) / MIN_NUM_BITS];
};

#endif
