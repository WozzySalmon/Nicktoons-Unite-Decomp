// Unit 0x7F29A52C-0x7F29A5A8: a singly linked free list of fixed-size
// items. Not in the other Toshi games: the names are unknown.
// Its .rodata is only the "bad_alloc" at 0x800AE678. The block before it
// (0x800AE610-0x800AE678) is another "bad_alloc" and a vtable of 9 pure
// virtual functions that nothing uses: a source file with no code of its
// own, whose class isn't known. A free list has no virtual functions, so
// the vtable is taken to be that other file's.

#include <new>
#include "toshi/Defines.h"

// Init links a_iCount items of a_iStride bytes; Pop and Push take and give
// back one item.
class TUnk7F29A52C {
public:
    void Init(void *a_pMem, TINT a_iCount, TINT a_iStride) __asm__("fn_7F29A52C");
    TINT Count() const __asm__("fn_7F29A560");
    void *Pop() __asm__("fn_7F29A584");
    void Push(void *a_pItem) __asm__("fn_7F29A598");

    TINT m_iUnk00;     // 0x0
    void **m_ppHead;   // 0x4
};

void TUnk7F29A52C::Init(void *a_pMem, TINT a_iCount, TINT a_iStride)
{
    m_ppHead = (void **)a_pMem;
    TUINT8 *pItem = (TUINT8 *)a_pMem;
    if (a_iCount > 1) {
        TUINT8 *pNext = (TUINT8 *)(a_iStride + (TUINT)pItem);
        TINT i = a_iCount - 1;
        do {
            *(void **)pItem = pNext;
            pItem = pNext;
            pNext = pItem + a_iStride;
        } while (--i);
    }
    *(void **)pItem = TNULL;
}

TINT TUnk7F29A52C::Count() const
{
    TINT iCount = 0;
    for (void **ppItem = m_ppHead; ppItem; ppItem = (void **)*ppItem)
        iCount++;
    return iCount;
}

void *TUnk7F29A52C::Pop()
{
    void **ppItem = m_ppHead;
    m_ppHead = (void **)*ppItem;
    return ppItem;
}

void TUnk7F29A52C::Push(void *a_pItem)
{
    *(void **)a_pItem = m_ppHead;
    m_ppHead = (void **)a_pItem;
}
