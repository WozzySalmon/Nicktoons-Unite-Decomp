#ifndef GAME_TUNK7F1ACA78_H
#define GAME_TUNK7F1ACA78_H

#include "toshi/Defines.h"
#include "toshi/TString8.h"
#include "toshi/TUnk7F28DF4C.h"
#include "toshi/TVector3.h"
#include "toshi/T2Allocator.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/T2GlobalAllocator.h"

// The global allocator object, in toshi/TMemory.cpp.
extern T2GlobalAllocator lbl_80197624;

// The vector of block pointers inside a block stack (0x14 bytes). Its
// destructor is not virtual and is inline in every function that destroys a
// stack: fn_7F006264 is the template's Clear (the elements are pointers).
class TUnk7F1ACPtrVec : public T2GenericDynamicVector {
public:
    ~TUnk7F1ACPtrVec()
    {
        Clear();
        if (m_pAllocator != TNULL)
            Reallocate(0, sizeof(void *));
        else
            m_poElements = TNULL;
    }

    void Clear() __asm__("fn_7F006264");
};

// A block stack (game/Unk7F299EC0.cpp's class, 0x24 bytes) of TString8s.
// fn_7F1ACB80 and fn_7F1ACBB4 are this unit's copies of the two functions
// that look at its last item and push a string.
class TUnk7F1ACBStack {
public:
    TUnk7F1ACBStack(T2Allocator *a_pAllocator, TINT a_iBlockItems, TINT a_iItemSize) __asm__("fn_7F299EC0");
    ~TUnk7F1ACBStack() { Clear(); }

    void Push() __asm__("fn_7F299F38");
    void Pop() __asm__("fn_7F299FB8");
    void *Back() __asm__("fn_7F1ACB80");
    void PushBack(const TString8 &a_rString) __asm__("fn_7F1ACBB4");
    // Pops every string (in game/Unk7F1ABBCC.cpp, with the next two).
    void Clear() __asm__("fn_7F1AC750");
    // Destroys the last string and pops it.
    void PopBack() __asm__("fn_7F1AC6E8");
    TINT Size() const __asm__("fn_7F1AC944");
    TString8 *At(TINT a_iIndex) __asm__("fn_7F1AC94C");

    TINT m_iUnk00;
    TINT m_iItemSize;        // 0x4
    TINT m_iBlockItems;      // 0x8
    TINT m_iCount;           // 0xC
    TUnk7F1ACPtrVec m_vBlocks; // 0x10: the elements pointer is at 0x20

    void **Blocks() { return (void **)m_vBlocks.m_poElements; }
};

// A box (TUnk7F28DF4C: centre and half extents) with a list of names after
// it (code in game/Unk7F1ACA78.cpp).
class TUnk7F1ACA78 : public TUnk7F28DF4C {
public:
    TUnk7F1ACA78() : m_oNames(&lbl_80197624, 0x40, 0xC) {}

    void Init(const TVector3 *a_pCentre, const TVector3 *a_pHalfExtents, const TCHAR *const *a_ppNames,
              TINT a_iNumNames) __asm__("fn_7F1ACA78");
    TBOOL Unk7F1ACB20(const TVector3 *a_pPoint) __asm__("fn_7F1ACB20");
    TUnk7F1ACBStack *GetNames() __asm__("fn_7F1ACB78");

    TUnk7F1ACBStack m_oNames; // 0x18
};

#endif
