#ifndef GAME_TPAGEDARRAYBLOCKS_H
#define GAME_TPAGEDARRAYBLOCKS_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"

// The paged arrays of the particle systems (.vmtext 0x7F221854-0x7F22C128):
// a table of up to 10 blocks, every block a power-of-two number of elements.
// When a table gives blocks back they go to a pool shared by every table of
// the same element type (the original's _t17TPagedArrayBlocks1Z<T>.sm_oPool),
// and new blocks come from there.

// A growable array of block pointers (0x10 bytes, laid out like TArray).
// Push stores the new count before it reads the element.
template <class T>
class TBlockPointerArray {
public:
    TBlockPointerArray(TINT a_iGrowSize, TINT a_iSize)
    {
        m_iNumElements = 0;
        m_iGrowSize = a_iGrowSize;
        m_iNumAllocElements = a_iSize;
        if (m_iNumAllocElements > 0)
            m_pData = new T[m_iNumAllocElements];
        else
            m_pData = TNULL;
    }
    ~TBlockPointerArray()
    {
        if (m_pData)
            delete[] m_pData;
    }

    TINT Size() const { return m_iNumElements; }
    void SetSize(TINT a_iSize) { m_iNumElements = a_iSize; }
    // TArray's: grows the buffer to exactly a_iCount when it is too small
    // (the particle manager's start-up fills the pools with it).
    void SetNumElements(TINT a_iCount)
    {
        if (a_iCount > m_iNumAllocElements)
            Resize(a_iCount);
        m_iNumElements = a_iCount;
    }
    T &operator[](TINT a_iIndex) { return m_pData[a_iIndex]; }

    void Push(const T &a_rElement)
    {
        if (m_iNumElements + 1 > m_iNumAllocElements)
            Resize(Max(m_iNumAllocElements + m_iGrowSize, m_iNumElements + 1));
        TINT iIndex = m_iNumElements;
        m_iNumElements = iIndex + 1;
        T *pSlot = &m_pData[iIndex];
        *pSlot = a_rElement;
    }

    // TArray's: frees the buffer (the particle manager's Shutdown).
    void FreeData()
    {
        if (m_pData)
            delete[] m_pData;
        m_pData = TNULL;
        m_iNumAllocElements = 0;
        m_iNumElements = 0;
    }

    void Resize(TINT a_iNewSize)
    {
        if (a_iNewSize == 0) {
            FreeData();
        } else {
            T *pNewBuffer = new T[a_iNewSize];
            TINT iCopySize = Min(m_iNumElements, a_iNewSize);
            for (TINT i = 0; i < iCopySize; i++)
                pNewBuffer[i] = m_pData[i];
            m_iNumAllocElements = a_iNewSize;
            if (m_pData)
                delete[] m_pData;
            m_pData = pNewBuffer;
        }
    }

    static const TINT &Min(const TINT &a_rA, const TINT &a_rB)
    {
        return a_rA <= a_rB ? a_rA : a_rB;
    }

    static const TINT &Max(const TINT &a_rA, const TINT &a_rB)
    {
        return a_rA >= a_rB ? a_rA : a_rB;
    }

    TINT m_iGrowSize;         // 0x0
    TINT m_iNumElements;      // 0x4
    TINT m_iNumAllocElements; // 0x8
    T *m_pData;               // 0xC
};

// The table of blocks of a paged array (0x10 bytes) and the shared pool of
// free blocks of its element type.
template <class T>
class TPagedArrayBlocks {
public:
    TPagedArrayBlocks(TINT a_iGrowSize, TINT a_iSize) : m_oBlocks(a_iGrowSize, a_iSize) {}
    ~TPagedArrayBlocks() { Clear(); }

    // Gives every block back to the pool: the destructor's and Reset's copy
    // of the code, which has no limit of 10 blocks and no result.
    void Clear() { MoveBlocks(0); }

    void MoveBlocks(TINT a_iBlocks)
    {
        TINT iBlocks = m_oBlocks.m_iNumElements;
        TBOOL bDone;
        if (a_iBlocks == iBlocks) {
            bDone = TTRUE;
        } else if (a_iBlocks > 10) {
            bDone = TFALSE;
        } else if (a_iBlocks < iBlocks) {
            while (a_iBlocks < m_oBlocks.m_iNumElements) {
                TINT iLast = m_oBlocks.m_iNumElements - 1;
                T **ppBlock = m_oBlocks.m_pData + iLast;
                sm_oPool.Push(*ppBlock);
                if (m_oBlocks.m_iNumElements > 0)
                    m_oBlocks.m_iNumElements--;
            }
            bDone = TTRUE;
        } else {
            bDone = TFALSE;
            if (sm_oPool.m_iNumElements > 0) {
                TINT i = iBlocks;
                while (i < a_iBlocks) {
                    if (sm_oPool.m_iNumElements <= 0)
                        goto out;
                    TINT iLast = sm_oPool.m_iNumElements - 1;
                    T **ppBlock = sm_oPool.m_pData + iLast;
                    m_oBlocks.Push(*ppBlock);
                    if (sm_oPool.m_iNumElements > 0)
                        sm_oPool.m_iNumElements--;
                    i++;
                }
                bDone = TTRUE;
            }
        }
    out:
        return;
    }

    // Makes the table a_iBlocks long, moving blocks to or from the pool.
    // TFALSE when it can't (more than 10 blocks, or the pool is empty).
    TBOOL SetBlockCount(TINT a_iBlocks)
    {
        if (a_iBlocks == m_oBlocks.m_iNumElements)
            return TTRUE;
        if (a_iBlocks > 10)
            return TFALSE;
        if (a_iBlocks < m_oBlocks.m_iNumElements) {
            while (a_iBlocks < m_oBlocks.m_iNumElements) {
                TINT iLast = m_oBlocks.m_iNumElements - 1;
                T **ppBlock = m_oBlocks.m_pData + iLast;
                sm_oPool.Push(*ppBlock);
                if (m_oBlocks.m_iNumElements > 0)
                    m_oBlocks.m_iNumElements--;
            }
            return TTRUE;
        }
        if (sm_oPool.m_iNumElements <= 0)
            return TFALSE;
        for (TINT i = m_oBlocks.m_iNumElements; i < a_iBlocks; i++) {
            if (sm_oPool.m_iNumElements <= 0)
                return TFALSE;
            TINT iLast = sm_oPool.m_iNumElements - 1;
            T **ppBlock = sm_oPool.m_pData + iLast;
            m_oBlocks.Push(*ppBlock);
            if (sm_oPool.m_iNumElements > 0)
                sm_oPool.m_iNumElements--;
        }
        return TTRUE;
    }

    TBlockPointerArray<T *> m_oBlocks; // 0x0
    static TBlockPointerArray<T *> sm_oPool;
};

template <class T>
TBlockPointerArray<T *> TPagedArrayBlocks<T>::sm_oPool(10, 0);

// The kinds of paged array. The block size (a shift and a mask) is set
// when the particle manager starts (AGUIMessagePrompt.cpp's unit), one pair for
// each kind. The arrays are one template: a unit only sets up the pools of
// the kinds whose SetCount it uses (a plain class's inline SetCount would
// make GCC instantiate every kind's pool in every unit that includes this).
struct TVec4PageSize {
    static TINT sm_iShift __asm__("_13TVec4PageSize.sm_iShift");
    static TINT sm_iMask __asm__("_13TVec4PageSize.sm_iMask");
};
struct TColourPageSize {
    static TINT sm_iShift __asm__("_15TColourPageSize.sm_iShift");
    static TINT sm_iMask __asm__("_15TColourPageSize.sm_iMask");
};
struct TFloatPageSize {
    static TINT sm_iShift __asm__("_14TFloatPageSize.sm_iShift");
    static TINT sm_iMask __asm__("_14TFloatPageSize.sm_iMask");
};
// Byte pages: 0x20 bytes a block.
struct TBytePageSize {
    static TINT sm_iShift __asm__("_13TBytePageSize.sm_iShift");
    static TINT sm_iMask __asm__("_13TBytePageSize.sm_iMask");
};

template <class T, class Size>
class TPagedArray : public TPagedArrayBlocks<T> {
public:
    TPagedArray(TINT a_iGrowSize, TINT a_iSize) : TPagedArrayBlocks<T>(a_iGrowSize, a_iSize) {}
    ~TPagedArray() {}

    // Makes the table long enough for a_uiCount elements; TFALSE when it
    // can't (the table then holds as many blocks as it got).
    TBOOL SetCount(TINT a_iCount)
    {
        TINT iBlocks = a_iCount >> Size::sm_iShift;
        if ((a_iCount & Size::sm_iMask) > 0)
            iBlocks++;
        return SetBlockCount(iBlocks);
    }
    // The number of elements the blocks hold.
    TUINT GetCapacity() { return m_oBlocks.m_iNumElements << Size::sm_iShift; }

    T &At(TUINT a_uiIndex) { return m_oBlocks.m_pData[(TINT)a_uiIndex >> Size::sm_iShift][a_uiIndex & Size::sm_iMask]; }
    // The same element through the table's operator[] (a different register
    // order for the block load).
    T &operator[](TINT a_iIndex)
    {
        TINT iBlock = a_iIndex >> Size::sm_iShift;
        TINT iElement = a_iIndex & Size::sm_iMask;
        return m_oBlocks[iBlock][iElement];
    }
};

typedef TPagedArray<TVector4, TVec4PageSize> TUnkVec4Pages;
typedef TPagedArray<TUINT32, TColourPageSize> TUnkColourPages;
typedef TPagedArray<TFLOAT, TFloatPageSize> TUnkFloatPages;
typedef TPagedArray<TUINT8, TBytePageSize> TUnkBytePages;

#endif
