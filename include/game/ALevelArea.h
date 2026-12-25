#ifndef GAME_ALEVELAREA_H
#define GAME_ALEVELAREA_H

#include "toshi/Defines.h"
#include "toshi/TString8.h"
#include "toshi/TBoundingBox.h"
#include "toshi/TVector3.h"
#include "toshi/T2Allocator.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/T2GlobalAllocator.h"

// The global allocator object, in toshi/TMemory.cpp.
extern T2GlobalAllocator g_oGlobalAllocator;

// The vector of block pointers inside a block stack (0x14 bytes). Its
// destructor is not virtual and is inline in every function that destroys a
// stack: ABlockPointerVector::Clear is the template's Clear (the elements are pointers).
class ABlockPointerVector : public T2GenericDynamicVector {
public:
    ~ABlockPointerVector()
    {
        Clear();
        if (m_pAllocator != TNULL)
            Reallocate(0, sizeof(void *));
        else
            m_poElements = TNULL;
    }

    void Clear();
};

// A block stack (game/T2GenericDynamicStack.cpp's class, 0x24 bytes) of TString8s.
// AStringStack::Back and AStringStack::PushBack are this unit's copies of the two functions
// that look at its last item and push a string.
class AStringStack {
public:
    AStringStack(T2Allocator *a_pAllocator, TINT a_iBlockItems, TINT a_iItemSize) __asm__("__21T2GenericDynamicStackP11T2Allocatorii");
    ~AStringStack() { Clear(); }

    void Push() __asm__("Push__21T2GenericDynamicStack");
    void Pop() __asm__("Pop__21T2GenericDynamicStack");
    void *Back();
    void PushBack(const TString8 &a_rString);
    // Pops every string (in game/ALevelPieceManager.cpp, with the next two).
    void Clear();
    // Destroys the last string and pops it.
    void PopBack();
    TINT Size() const;
    TString8 *At(TINT a_iIndex);

    TINT m_iUnk00;
    TINT m_iItemSize;        // 0x4
    TINT m_iBlockItems;      // 0x8
    TINT m_iCount;           // 0xC
    ABlockPointerVector m_vBlocks; // 0x10: the elements pointer is at 0x20

    void **Blocks() { return (void **)m_vBlocks.m_poElements; }
};

// A box (TBoundingBox: centre and half extents) with a list of names after
// it (code in game/AAIJumpTrajectory.cpp).
class ALevelArea : public TBoundingBox {
public:
    ALevelArea() : m_oNames(&g_oGlobalAllocator, 0x40, 0xC) {}

    void Init(const TVector3 *a_pCentre, const TVector3 *a_pHalfExtents, const TCHAR *const *a_ppNames,
              TINT a_iNumNames);
    TBOOL TouchesPoint(const TVector3 *a_pPoint);
    AStringStack *GetNames();

    AStringStack m_oNames; // 0x18
};

// A block stack of items (game/T2GenericDynamicStack.cpp's class T2GenericDynamicStack, 0x24
// bytes with its vector), as a class template: its functions are template
// instances that -frepo gave to whichever unit offered them first, so
// AApplication.cpp holds PopBack and Clear, and the texture records' unit
// (game/ATextureLibraryManager.cpp, a stack of record pointers in each library) the
// other four, between its T2DList instances in the order they are first
// needed.
// The non-template part (its code is in game/T2GenericDynamicStack.cpp).
class T2GenericDynamicStack {
public:
    T2GenericDynamicStack(T2Allocator *a_pAllocator, TINT a_iBlockItems, TINT a_iItemSize);
    void Push();
    void Pop();

    TINT m_iUnk00;
    TINT m_iItemSize;         // 0x4
    TINT m_iBlockItems;       // 0x8
    TINT m_iCount;            // 0xC
    ABlockPointerVector m_vBlocks; // 0x10: the elements pointer is at 0x20

    void **Blocks() { return (void **)m_vBlocks.m_poElements; }
};

template <class T>
class T2DynamicStack : public T2GenericDynamicStack {
public:
    T2DynamicStack(T2Allocator *a_pAllocator, TINT a_iBlockItems, TINT a_iItemSize)
        : T2GenericDynamicStack(a_pAllocator, a_iBlockItems, a_iItemSize)
    {
    }
    ~T2DynamicStack() { Clear(); }
    // Pops the last item, and pops every item.
    void PopBack();
    void Clear();

    // The last item's address.
    T *Top();
    // Pushes an item.
    void PushItem(const T *a_pItem);
    TINT Size();
    // The address of item a_iIndex.
    T *At(TINT a_iIndex);
};

template <class T>
void T2DynamicStack<T>::PopBack()
{
    Pop();
}

template <class T>
void T2DynamicStack<T>::Clear()
{
    while (m_iCount != 0)
        PopBack();
}

template <class T>
T *T2DynamicStack<T>::Top()
{
    return (T *)((TUINT8 *)Blocks()[(m_iCount - 1) / m_iBlockItems] + ((m_iCount - 1) % m_iBlockItems) * m_iItemSize);
}

template <class T>
void T2DynamicStack<T>::PushItem(const T *a_pItem)
{
    Push();
    T *pSlot = Top();
    if (pSlot != TNULL)
        *pSlot = *a_pItem;
}

template <class T>
TINT T2DynamicStack<T>::Size()
{
    return m_iCount;
}

template <class T>
T *T2DynamicStack<T>::At(TINT a_iIndex)
{
    return (T *)((TUINT8 *)Blocks()[a_iIndex / m_iBlockItems] + (a_iIndex % m_iBlockItems) * m_iItemSize);
}

class AT2TextureNode;
typedef T2DynamicStack<AT2TextureNode *> TTextureStack;

#endif
