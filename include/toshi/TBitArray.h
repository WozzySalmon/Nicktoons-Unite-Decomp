#ifndef TOSHI_TBITARRAY_H
#define TOSHI_TBITARRAY_H

#include "toshi/Defines.h"

// Toshi's bit array (as in OpenBarnyard, 0xC bytes). The code is in
// src/toshi/TBitArray.cpp. Here Create returns TTRUE, and the game has no
// out-of-line constructor or destructor (the sound definitions' inline
// constructor clears the fields, then calls Create).
class TBitArray {
public:
    TBitArray() : m_pBuffer(TNULL), m_iSize(0), m_uiInitialisedWith(0) {}

    TBOOL Create(TINT a_iNumBits, TINT a_iInitialiseWith);
    void Destroy();
    // Sets every word to the initial value.
    void Reset();
    void SetBit(TINT a_iIndex, TINT a_iValue);
    TINT GetBit(TINT a_iIndex) const { return (m_pBuffer[a_iIndex >> 5] >> (a_iIndex & 31)) & 1; }

    TUINT32 *m_pBuffer;         // 0x0
    TINT m_iSize;               // 0x4
    TUINT m_uiInitialisedWith;  // 0x8
};

#endif
