// Unit 0x7F28E3DC-0x7F28E518 (split from game/Unk7F28E3DC.cpp): Toshi's bit
// array, as in OpenBarnyard.

#include <new>
#include "toshi/TBitArray.h"
#include "toshi/TMemory.h"

#define MIN_NUM_BITS (8 * sizeof(TUINT32))
#define BIT_SUBNUM_MASK (MIN_NUM_BITS - 1)

TBOOL TBitArray::Create(TINT a_iNumBits, TINT a_iInitialiseWith)
{
    m_iSize = a_iNumBits;
    m_uiInitialisedWith = (a_iInitialiseWith == 0) ? 0 : 0xFFFFFFFF;
    m_pBuffer = (TUINT32 *)TMalloc(((m_iSize + 31) >> 5) * sizeof(TUINT32), TNULL, TNULL, -1);
    Reset();
    return TTRUE;
}

void TBitArray::Destroy()
{
    if (m_pBuffer) {
        TFree(m_pBuffer);
        m_pBuffer = TNULL;
    }
}

void TBitArray::Reset()
{
    TINT iNumWords = (m_iSize + 31) >> 5;
    for (TINT i = 0; i < iNumWords; i++)
        m_pBuffer[i] = m_uiInitialisedWith;
}

void TBitArray::SetBit(TINT a_iIndex, TINT a_iValue)
{
    if (a_iValue == 0)
        m_pBuffer[a_iIndex >> 5] &= ~(1 << (a_iIndex & 31));
    else
        m_pBuffer[a_iIndex >> 5] |= 1 << (a_iIndex & 31);
}
