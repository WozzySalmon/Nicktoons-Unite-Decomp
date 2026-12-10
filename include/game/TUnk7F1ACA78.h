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
    TUnk7F1ACBStack(T2Allocator *a_pAllocator, TINT a_iBlockItems, TINT a_iItemSize) __asm__("__12TUnk7F299EC0P11T2Allocatorii");
    ~TUnk7F1ACBStack() { Clear(); }

    void Push() __asm__("Push__12TUnk7F299EC0");
    void Pop() __asm__("Pop__12TUnk7F299EC0");
    void *Back();
    void PushBack(const TString8 &a_rString);
    // Pops every string (in game/Unk7F1ABBCC.cpp, with the next two).
    void Clear();
    // Destroys the last string and pops it.
    void PopBack();
    TINT Size() const;
    TString8 *At(TINT a_iIndex);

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
    TBOOL Unk7F1ACB20(const TVector3 *a_pPoint);
    TUnk7F1ACBStack *GetNames();

    TUnk7F1ACBStack m_oNames; // 0x18
};

// A block stack of pointers (game/Unk7F299EC0.cpp's class, 0x24 bytes here
// with its vector); the texture library (game/Unk7F055728.cpp) keeps its
// records in one.
class TUnk7F05A510Node;
class TTextureStack {
public:
    TTextureStack(T2Allocator *a_pAllocator, TINT a_iBlockItems, TINT a_iItemSize) __asm__("__12TUnk7F299EC0P11T2Allocatorii");
    ~TTextureStack() { Clear(); }
    void Push() __asm__("Push__12TUnk7F299EC0");
    void Pop() __asm__("Pop__12TUnk7F299EC0");
    // Pops the last item, and pops every item (AApplication.cpp's copies).
    void PopBack() __asm__("fn_7F006284");
    void Clear() __asm__("fn_7F0062A4");

    void **Unk7F05A9BC();
    void Unk7F05A9F0(TUnk7F05A510Node *const *a_ppNode);
    TINT Unk7F05AA38();
    void **Unk7F05AA40(TINT a_iIndex);

    TINT m_iUnk00;
    TINT m_iItemSize;         // 0x4
    TINT m_iBlockItems;       // 0x8
    TINT m_iCount;            // 0xC
    TUnk7F1ACPtrVec m_vBlocks; // 0x10: the elements pointer is at 0x20

    void **Blocks() { return (void **)m_vBlocks.m_poElements; }
};

#endif
