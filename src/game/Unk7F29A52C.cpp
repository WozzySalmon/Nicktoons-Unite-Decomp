// Unit 0x7F29A52C-0x7F29A5A8: a singly linked free list of fixed-size
// items. Not in the other Toshi games: the names are unknown.
// Its .rodata is only the "bad_alloc" at 0x800AE678. The block before it
// (0x800AE610-0x800AE678) is another "bad_alloc" and a vtable of 9 pure
// virtual functions that nothing uses: a source file with no code of its
// own, whose class isn't known. A free list has no virtual functions, so
// the vtable is taken to be that other file's.

#include <new>
#include "toshi/T2ObjectPool.h"

void T2GenericObjectPool::Initialise(UnusedObject *a_pObjects, TUINT a_uiMaxNumber, TUINT a_uiObjectSize)
{
    m_pHead = a_pObjects;
    TUINT8 *pItem = (TUINT8 *)a_pObjects;
    if ((TINT)a_uiMaxNumber > 1) {
        TUINT8 *pNext = (TUINT8 *)(a_uiObjectSize + (TUINT)pItem);
        TINT i = a_uiMaxNumber - 1;
        do {
            ((UnusedObject *)pItem)->pNextObject = (UnusedObject *)pNext;
            pItem = pNext;
            pNext = pItem + a_uiObjectSize;
        } while (--i);
    }
    ((UnusedObject *)pItem)->pNextObject = TNULL;
}

TUINT T2GenericObjectPool::GetNumFreeObjects() const
{
    TINT iCount = 0;
    for (UnusedObject *pObject = m_pHead; pObject; pObject = pObject->pNextObject)
        iCount++;
    return iCount;
}

T2GenericObjectPool::UnusedObject *T2GenericObjectPool::GetObject()
{
    UnusedObject *pObject = m_pHead;
    m_pHead = pObject->pNextObject;
    return pObject;
}

void T2GenericObjectPool::ReturnObject(UnusedObject *a_pObject)
{
    a_pObject->pNextObject = m_pHead;
    m_pHead = a_pObject;
}
