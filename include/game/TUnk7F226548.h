#ifndef GAME_TUNK7F226548_H
#define GAME_TUNK7F226548_H

#include "toshi/Defines.h"
#include "toshi/TArray.h"
#include "toshi/TVector4.h"
#include "toshi/TString8.h"
#include "toshi/TVector2.h"
#include "game/TUnk7F221854Batch.h"

// A family of particle-system classes in .vmtext 0x7F221854-0x7F22C128: no
// TClass, no RTTI strings, a vtable pointer after the data (0x2C bytes in the
// base). The particles live in "paged" arrays: a table of up to 10 blocks,
// every block a power-of-two number of elements. When a table gives blocks
// back they go to a pool shared by every table of the same element type, and
// new blocks come from there. All names are address names.

// A growable array of block pointers (0x10 bytes, laid out like TArray).
// Push stores the new count before it reads the element.
template <class T>
class TUnkBlockArray {
public:
    TUnkBlockArray(TINT a_iGrowSize, TINT a_iSize)
    {
        m_iNumElements = 0;
        m_iGrowSize = a_iGrowSize;
        m_iNumAllocElements = a_iSize;
        if (m_iNumAllocElements > 0)
            m_pData = new T[m_iNumAllocElements];
        else
            m_pData = TNULL;
    }
    ~TUnkBlockArray()
    {
        if (m_pData)
            delete[] m_pData;
    }

    void Push(const T &a_rElement)
    {
        if (m_iNumElements + 1 > m_iNumAllocElements)
            Resize(Max(m_iNumAllocElements + m_iGrowSize, m_iNumElements + 1));
        TINT iIndex = m_iNumElements;
        m_iNumElements = iIndex + 1;
        T *pSlot = &m_pData[iIndex];
        *pSlot = a_rElement;
    }

    void Resize(TINT a_iNewSize)
    {
        if (a_iNewSize == 0) {
            if (m_pData)
                delete[] m_pData;
            m_pData = TNULL;
            m_iNumAllocElements = 0;
            m_iNumElements = 0;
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
class TUnkBlockTable {
public:
    TUnkBlockTable(TINT a_iGrowSize, TINT a_iSize) : m_oBlocks(a_iGrowSize, a_iSize) {}
    ~TUnkBlockTable() { Clear(); }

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

    TUnkBlockArray<T *> m_oBlocks; // 0x0
    static TUnkBlockArray<T *> sm_oPool;
};

template <class T>
TUnkBlockArray<T *> TUnkBlockTable<T>::sm_oPool(10, 0);

// The three kinds of paged array. The block size (a shift and a mask) is set
// when the particle manager starts (Unk7F21863C.cpp's unit), one pair for
// each kind.
class TUnkVec4Pages : public TUnkBlockTable<TVector4> {
public:
    TUnkVec4Pages(TINT a_iGrowSize, TINT a_iSize) : TUnkBlockTable<TVector4>(a_iGrowSize, a_iSize) {}
    ~TUnkVec4Pages() {}

    // Makes the table long enough for a_uiCount elements; TFALSE when it
    // can't (the table then holds as many blocks as it got).
    TBOOL SetCount(TUINT a_uiCount)
    {
        TINT iBlocks = (TINT)a_uiCount >> sm_iShift;
        if (a_uiCount & sm_iMask)
            iBlocks++;
        return SetBlockCount(iBlocks);
    }
    // The number of elements the blocks hold.
    TUINT GetCapacity() { return m_oBlocks.m_iNumElements << sm_iShift; }

    TVector4 &At(TUINT a_uiIndex) { return m_oBlocks.m_pData[(TINT)a_uiIndex >> sm_iShift][a_uiIndex & sm_iMask]; }

    static TINT sm_iShift __asm__("lbl_80195E1C");
    static TINT sm_iMask __asm__("lbl_80195E20");
};

class TUnkColourPages : public TUnkBlockTable<TUINT32> {
public:
    TUnkColourPages(TINT a_iGrowSize, TINT a_iSize) : TUnkBlockTable<TUINT32>(a_iGrowSize, a_iSize) {}
    ~TUnkColourPages() {}

    // Makes the table long enough for a_uiCount elements; TFALSE when it
    // can't (the table then holds as many blocks as it got).
    TBOOL SetCount(TUINT a_uiCount)
    {
        TINT iBlocks = (TINT)a_uiCount >> sm_iShift;
        if (a_uiCount & sm_iMask)
            iBlocks++;
        return SetBlockCount(iBlocks);
    }
    // The number of elements the blocks hold.
    TUINT GetCapacity() { return m_oBlocks.m_iNumElements << sm_iShift; }

    TUINT32 &At(TUINT a_uiIndex) { return m_oBlocks.m_pData[(TINT)a_uiIndex >> sm_iShift][a_uiIndex & sm_iMask]; }

    static TINT sm_iShift __asm__("lbl_80195E3C");
    static TINT sm_iMask __asm__("lbl_80195E40");
};

class TUnkFloatPages : public TUnkBlockTable<TFLOAT> {
public:
    TUnkFloatPages(TINT a_iGrowSize, TINT a_iSize) : TUnkBlockTable<TFLOAT>(a_iGrowSize, a_iSize) {}
    ~TUnkFloatPages() {}

    // Makes the table long enough for a_uiCount elements; TFALSE when it
    // can't (the table then holds as many blocks as it got).
    TBOOL SetCount(TUINT a_uiCount)
    {
        TINT iBlocks = (TINT)a_uiCount >> sm_iShift;
        if (a_uiCount & sm_iMask)
            iBlocks++;
        return SetBlockCount(iBlocks);
    }
    // The number of elements the blocks hold.
    TUINT GetCapacity() { return m_oBlocks.m_iNumElements << sm_iShift; }

    TFLOAT &At(TUINT a_uiIndex) { return m_oBlocks.m_pData[(TINT)a_uiIndex >> sm_iShift][a_uiIndex & sm_iMask]; }

    static TINT sm_iShift __asm__("lbl_80195E0C");
    static TINT sm_iMask __asm__("lbl_80195E10");
};

// The base (constructor fn_7F221854, vtable lbl_800A5958, 20 slots; the
// slots without a body here are pure virtual).
class TUnk7F221854 {
public:
    TUnk7F221854() __asm__("fn_7F221854");
    virtual ~TUnk7F221854();

    virtual TINT Unk1(TINT a_iUnk) __asm__("Unk7F2220B4__12TUnk7F221854i");           // slot 1: a_iUnk * 4
    virtual TUINT16 GetCount() __asm__("GetCount__12TUnk7F221854");               // slot 2
    virtual TINT Unk3() __asm__("Unk7F2220C4__12TUnk7F221854");                      // slot 3: 0
    virtual void SetUnk2(TUINT16 a_usUnk) __asm__("SetUnk2__12TUnk7F221854Us");    // slot 4
    virtual void SetCapacity(TINT a_iCount) __asm__("SetCount__12TUnk7F221854i");  // slot 5
    virtual TFLOAT Unk6() __asm__("Unk7F2220D4__12TUnk7F221854");                    // slot 6
    virtual void Unk7(TFLOAT a_fUnk1, TFLOAT a_fUnk2) __asm__("Unk7F2220E0__12TUnk7F221854ff"); // slot 7
    virtual TBOOL IsVisible() __asm__("Unk7F222014__12TUnk7F221854");                // slot 8
    virtual void Unk9(TINT a_iUnk) __asm__("SetUnk24__12TUnk7F221854i");           // slot 9
    virtual TINT Unk10() __asm__("Unk7F2220E4__12TUnk7F221854");                     // slot 10: 0
    virtual void Unk11() = 0;                                        // slot 11
    virtual void Unk12() __asm__("Reset__12TUnk7F221854");                     // slot 12
    virtual TBOOL Unk13(TFLOAT a_fDelta) = 0;                       // slot 13
    virtual void Unk14() = 0;                                        // slot 14
    virtual TBOOL IsType(const TString8 &a_rName) = 0;               // slot 15
    virtual TUnk7F221854 *Create() = 0;                              // slot 16
    virtual TINT GetType() = 0;                                      // slot 17
    virtual void *Unk18() __asm__("Unk7F2220EC__12TUnk7F221854");                    // slot 18: 0 (the effect classes return a list node)
    virtual void Unk19(void *a_pNode) __asm__("Unk7F2220F4__12TUnk7F221854");          // slot 19: ignores its argument (the effect classes take the list node)

    // Tests the sphere of radius a_fRadius round a_pvPosition against the
    // camera's frustum planes.
    TBOOL Unk7F222040(TFLOAT a_fRadius, const TVector4 *a_pvPosition) __asm__("fn_7F222040");

    // Texture coordinates of frame a_uiFrame of a sprite sheet laid out as
    // a_iLayout, into four corners (TUnk7F221854.h declares it too).
    void GetFrameUVs(TVector2 *a_pUV0, TVector2 *a_pUV1, TVector2 *a_pUV2, TVector2 *a_pUV3, TUINT a_uiFrame, TINT a_iLayout) __asm__("fn_7F22190C");

    TUINT16 m_usCount;     // 0x0
    TUINT16 m_usUnk2;      // 0x2
    TUINT8 m_aUnk4[0xC];   // 0x4
    TVector4 m_vPosition;  // 0x10
    TINT m_iUnk20;         // 0x20
    TINT m_iUnk24;         // 0x24
    TINT m_iUnk28;         // 0x28
};

// The middle class (constructor fn_7F2220F8, destructor fn_7F2221C4, vtable
// lbl_800A5AD8): three paged arrays, for the positions, the ages and the
// colours of the particles.
class TUnk7F2220F8 : public TUnk7F221854 {
public:
    TUnk7F2220F8() __asm__("fn_7F2220F8");
    virtual ~TUnk7F2220F8();

    virtual void SetCapacity(TINT a_iCount) __asm__("fn_7F222A3C");        // slot 5
    virtual void Unk7(TFLOAT a_fUnk1, TFLOAT a_fUnk2) __asm__("fn_7F22474C"); // slot 7
    virtual void Unk11() __asm__("fn_7F223528");                           // slot 11
    virtual void Unk12() __asm__("fn_7F223FC4");                           // slot 12
    virtual TBOOL Unk13(TFLOAT a_fDelta) __asm__("fn_7F22338C");         // slot 13
    virtual void Unk14() __asm__("fn_7F22403C");                           // slot 14

    TUnkVec4Pages m_oPositions;   // 0x30
    TUnkFloatPages m_oAges;       // 0x40
    TUnkColourPages m_oColours;   // 0x50
    TFLOAT m_fUnk60;              // 0x60
    TFLOAT m_fUnk64;              // 0x64
    TFLOAT m_fUnk68;              // 0x68
    TINT m_iUnk6C;                // 0x6C
};

// The class of this unit (constructor fn_7F226548, vtable lbl_800A5E38, 28
// slots; "splash_particles"), 0x120 bytes.
class TUnk7F226548 : public TUnk7F2220F8 {
public:
    TUnk7F226548();
    virtual ~TUnk7F226548();

    virtual void SetCapacity(TINT a_iCount);              // slot 5
    virtual TBOOL IsVisible();                            // slot 8
    virtual void Unk11() __asm__("fn_7F226908");          // slot 11
    virtual void Unk12() __asm__("fn_7F227158");          // slot 12
    virtual TBOOL Unk13(TFLOAT a_fDelta) __asm__("fn_7F228200"); // slot 13
    virtual TBOOL IsType(const TString8 &a_rName);        // slot 15
    virtual TUnk7F221854 *Create();                       // slot 16
    virtual TINT GetType();                               // slot 17
    virtual void SetUnk98(TFLOAT a_fUnk);                 // slot 20
    virtual void SetColourStart(const TVector4 &a_rColour); // slot 21
    virtual void SetColourEnd(const TVector4 &a_rColour); // slot 22
    virtual void SetFlag8(TBOOL a_bSet);                  // slot 23
    virtual void SetFlag(TUINT16 a_usFlag, TBOOL a_bSet); // slot 24
    virtual void SetFlag10(TBOOL a_bSet);                 // slot 25
    virtual void SetFlag20(TBOOL a_bSet);                 // slot 26
    virtual void SetUnkC0(TFLOAT a_fUnk);                 // slot 27

    void Spawn(TUINT a_uiFrom, TUINT a_uiTo) __asm__("fn_7F226A8C");
    TBOOL IsFlagSet(TUINT16 a_usFlag) { return (m_usFlags & a_usFlag) != 0; }

    TUnkVec4Pages m_oVelocities;  // 0x70
    TVector4 m_vDirection;        // 0x80
    TFLOAT m_fUnk90;              // 0x90
    TFLOAT m_fUnk94;              // 0x94
    TFLOAT m_fUnk98;              // 0x98
    TINT m_iUnk9C;                // 0x9C
    TVector4 m_vColourStart;      // 0xA0
    TVector4 m_vColourEnd;        // 0xB0
    TFLOAT m_fUnkC0;              // 0xC0
    TINT m_iUnkC4;                // 0xC4
    TFLOAT m_fUnkC8;              // 0xC8
    TUINT16 m_usUnkCC;            // 0xCC
    TUINT16 m_usUnkCE;            // 0xCE
    TFLOAT m_fUnkD0;              // 0xD0
    TFLOAT m_fUnkD4;              // 0xD4
    TFLOAT m_fUnkD8;              // 0xD8
    TFLOAT m_fUnkDC;              // 0xDC
    TFLOAT m_fUnkE0;              // 0xE0
    TFLOAT m_fUnkE4;              // 0xE4
    TFLOAT m_fUnkE8;              // 0xE8
    TINT m_iUnkEC;                // 0xEC
    TVector4 m_vUnkF0;            // 0xF0
    TVector4 m_vUnk100;           // 0x100
    TFLOAT m_fUnk110;             // 0x110
    TUINT16 m_usFlags;            // 0x114
    TUINT8 m_aUnk116[0xA];        // 0x116
};

#endif
