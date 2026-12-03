#ifndef GAME_TUNK7F2220F8_H
#define GAME_TUNK7F2220F8_H

#include "game/TUnk7F221854.h"

// The page size of each paged array: set at start-up by code outside this
// unit (shift = log2 of the elements per page, mask = that count - 1).
extern TINT g_iPageShiftFloat __asm__("lbl_80195E0C");
extern TINT g_iPageMaskFloat __asm__("lbl_80195E10");
extern TINT g_iPageShiftVec4 __asm__("lbl_80195E1C");
extern TINT g_iPageMaskVec4 __asm__("lbl_80195E20");
extern TINT g_iPageShiftColour __asm__("lbl_80195E3C");
extern TINT g_iPageMaskColour __asm__("lbl_80195E40");

struct TParticlePagesVec4 {
    static TINT Shift() { return g_iPageShiftVec4; }
    static TINT Mask() { return g_iPageMaskVec4; }
};
struct TParticlePagesFloat {
    static TINT Shift() { return g_iPageShiftFloat; }
    static TINT Mask() { return g_iPageMaskFloat; }
};
struct TParticlePagesColour {
    static TINT Shift() { return g_iPageShiftColour; }
    static TINT Mask() { return g_iPageMaskColour; }
};

// The array of page pointers (0x10 bytes, laid out like TArray). Its Resize
// takes the minimum as `a <= b ? a : b` (TArray's pointer form swaps two
// registers) and Push stores the new count before it reads the element.
template <class T>
class TParticleBlockArray {
public:
    TParticleBlockArray(TINT a_iGrowSize, TINT a_iSize)
    {
        m_iNumElements = 0;
        m_iGrowSize = a_iGrowSize;
        m_iNumAllocElements = a_iSize;
        if (m_iNumAllocElements > 0)
            m_pData = new T[m_iNumAllocElements];
        else
            m_pData = TNULL;
    }
    ~TParticleBlockArray()
    {
        if (m_pData)
            delete[] m_pData;
    }

    TINT Size() const { return m_iNumElements; }
    void SetSize(TINT a_iSize) { m_iNumElements = a_iSize; }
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

    static const TINT &Min(const TINT &a_rA, const TINT &a_rB) { return a_rA <= a_rB ? a_rA : a_rB; }
    static const TINT &Max(const TINT &a_rA, const TINT &a_rB) { return a_rA >= a_rB ? a_rA : a_rB; }

    TINT m_iGrowSize;         // 0x0
    TINT m_iNumElements;      // 0x4
    TINT m_iNumAllocElements; // 0x8
    T *m_pData;               // 0xC
};

// An array of up to ten pages of T, indexed as page[i >> shift][i & mask].
// The pages themselves are recycled through a pool shared by every array of
// the same kind (the template's static member; its construction is counted
// by a reference count, as GCC 2.95 does for template statics).
template <class T, class Pages>
class TParticlePageArray {
public:
    TParticlePageArray() : m_oPages(4, 10) {}
    ~TParticlePageArray() { SetPageCountShrink(0); }

    // The pages a_iCount elements need.
    static TINT PagesFor(TINT a_iCount)
    {
        TINT iPages = a_iCount >> Pages::Shift();
        if ((a_iCount & Pages::Mask()) != 0)
            iPages++;
        return iPages;
    }

    static void PushPage(TParticleBlockArray<T *> &a_rArray, T *const &a_rPage)
    {
        a_rArray.Push(a_rPage);
    }

    // Moves pages between the array and the pool until it has a_iPages.
    TBOOL SetPageCount(TINT a_iPages)
    {
        TINT iSize = m_oPages.Size();
        TINT iCurrent = iSize;
        if (a_iPages == iSize)
            return TTRUE;
        if (a_iPages > 10)
            return TFALSE;
        if (a_iPages < iSize) {
            do {
                PushPage(ms_oPool, m_oPages[iCurrent - 1]);
                if (m_oPages.Size() > 0)
                    m_oPages.SetSize(m_oPages.Size() - 1);
                iCurrent = m_oPages.Size();
            } while (a_iPages < m_oPages.Size());
        } else {
            if (ms_oPool.Size() <= 0)
                return TFALSE;
            for (TINT i = iSize; i < a_iPages; i++) {
                if (ms_oPool.Size() <= 0)
                    return TFALSE;
                PushPage(m_oPages, ms_oPool[ms_oPool.Size() - 1]);
                if (ms_oPool.Size() > 0)
                    ms_oPool.SetSize(ms_oPool.Size() - 1);
            }
        }
        return TTRUE;
    }

    // The same as SetPageCount, as the destructor has it (the original keeps
    // the page count in a register there only in SetPageCount).
    TBOOL SetPageCountShrink(TINT a_iPages)
    {
        if (a_iPages == m_oPages.Size())
            return TTRUE;
        if (a_iPages > 10)
            return TFALSE;
        if (a_iPages < m_oPages.Size()) {
            do {
                PushPage(ms_oPool, m_oPages[m_oPages.Size() - 1]);
                if (m_oPages.Size() > 0)
                    m_oPages.SetSize(m_oPages.Size() - 1);
            } while (a_iPages < m_oPages.Size());
        } else {
            if (ms_oPool.Size() <= 0)
                return TFALSE;
            for (TINT i = m_oPages.Size(); i < a_iPages; i++) {
                if (ms_oPool.Size() <= 0)
                    return TFALSE;
                PushPage(m_oPages, ms_oPool[ms_oPool.Size() - 1]);
                if (ms_oPool.Size() > 0)
                    ms_oPool.SetSize(ms_oPool.Size() - 1);
            }
        }
        return TTRUE;
    }

    T &operator[](TINT a_iIndex) { return m_oPages[a_iIndex >> Pages::Shift()][a_iIndex & Pages::Mask()]; }

    TParticleBlockArray<T *> m_oPages; // 0x0
    static TParticleBlockArray<T *> ms_oPool;
};

class TUnk7F2220F8 : public TUnk7F221854 {
public:
    TUnk7F2220F8() __asm__("fn_7F2220F8");
    virtual ~TUnk7F2220F8();
    virtual void SetCount(TINT a_iCount);   // slot 6
    virtual void Unk7F2220E0(TFLOAT a_fA, TFLOAT a_fB); // slot 8
    virtual void Unk12();                  // slot 12: pure in the base
    virtual void Reset();                   // slot 13
    virtual TBOOL Unk14();
    virtual void Unk15();

private:
    void AllocatePages() TSTRIPPED;

public:
    TParticlePageArray<TVector4, TParticlePagesVec4> m_oPositions;  // 0x30
    TParticlePageArray<TFLOAT, TParticlePagesFloat> m_oAges;        // 0x40
    TParticlePageArray<TUINT, TParticlePagesColour> m_oColours;     // 0x50
    TFLOAT m_fUnk60;                                                // 0x60
    TFLOAT m_fUnk64;                                                // 0x64
    TFLOAT m_fUnk68;                                                // 0x68
};

#endif
