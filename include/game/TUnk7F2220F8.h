#ifndef GAME_TUNK7F2220F8_H
#define GAME_TUNK7F2220F8_H

#include "game/TUnk7F221854.h"
#include "game/TUnkBlockTable.h"

// An array of up to ten pages of T, indexed as page[i >> shift][i & mask].
// The pages themselves are recycled through a pool shared by every array of
// the same kind (the template's static member; its construction is counted
// by a reference count, as GCC 2.95 does for template statics).
template <class T, class Size>
class TParticlePageArray {
public:
    TParticlePageArray() : m_oPages(4, 10) {}
    ~TParticlePageArray() { SetPageCountShrink(0); }

    // The pages a_iCount elements need.
    static TINT PagesFor(TINT a_iCount)
    {
        TINT iPages = a_iCount >> Size::sm_iShift;
        if ((a_iCount & Size::sm_iMask) != 0)
            iPages++;
        return iPages;
    }

    static void PushPage(TUnkBlockArray<T *> &a_rArray, T *const &a_rPage)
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
                PushPage(TUnkBlockTable<T>::sm_oPool, m_oPages[iCurrent - 1]);
                if (m_oPages.Size() > 0)
                    m_oPages.SetSize(m_oPages.Size() - 1);
                iCurrent = m_oPages.Size();
            } while (a_iPages < m_oPages.Size());
        } else {
            if (TUnkBlockTable<T>::sm_oPool.Size() <= 0)
                return TFALSE;
            for (TINT i = iSize; i < a_iPages; i++) {
                if (TUnkBlockTable<T>::sm_oPool.Size() <= 0)
                    return TFALSE;
                PushPage(m_oPages, TUnkBlockTable<T>::sm_oPool[TUnkBlockTable<T>::sm_oPool.Size() - 1]);
                if (TUnkBlockTable<T>::sm_oPool.Size() > 0)
                    TUnkBlockTable<T>::sm_oPool.SetSize(TUnkBlockTable<T>::sm_oPool.Size() - 1);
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
                PushPage(TUnkBlockTable<T>::sm_oPool, m_oPages[m_oPages.Size() - 1]);
                if (m_oPages.Size() > 0)
                    m_oPages.SetSize(m_oPages.Size() - 1);
            } while (a_iPages < m_oPages.Size());
        } else {
            if (TUnkBlockTable<T>::sm_oPool.Size() <= 0)
                return TFALSE;
            for (TINT i = m_oPages.Size(); i < a_iPages; i++) {
                if (TUnkBlockTable<T>::sm_oPool.Size() <= 0)
                    return TFALSE;
                PushPage(m_oPages, TUnkBlockTable<T>::sm_oPool[TUnkBlockTable<T>::sm_oPool.Size() - 1]);
                if (TUnkBlockTable<T>::sm_oPool.Size() > 0)
                    TUnkBlockTable<T>::sm_oPool.SetSize(TUnkBlockTable<T>::sm_oPool.Size() - 1);
            }
        }
        return TTRUE;
    }

    T &operator[](TINT a_iIndex) { return m_oPages[a_iIndex >> Size::sm_iShift][a_iIndex & Size::sm_iMask]; }

    TUnkBlockArray<T *> m_oPages; // 0x0
};

class TUnk7F2220F8 : public TUnk7F221854 {
public:
    TUnk7F2220F8();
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
    TParticlePageArray<TVector4, TUnkVec4PageSize> m_oPositions;  // 0x30
    TParticlePageArray<TFLOAT, TUnkFloatPageSize> m_oAges;        // 0x40
    TParticlePageArray<TUINT32, TUnkColourPageSize> m_oColours;  // 0x50
    TFLOAT m_fUnk60;                                                // 0x60
    TFLOAT m_fUnk64;                                                // 0x64
    TFLOAT m_fUnk68;                                                // 0x68
};

#endif
