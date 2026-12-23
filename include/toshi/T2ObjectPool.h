#ifndef TOSHI_T2OBJECTPOOL_H
#define TOSHI_T2OBJECTPOOL_H

#include "toshi/T2Allocator.h"

// OpenBarnyard's object pools: an allocator that hands out fixed-size
// objects from a free list. The free-list functions are out of line here,
// in game/Unk7F29A52C.cpp (its unnamed class TUnk7F29A52C is this one, and
// its vtable of pure virtual functions this class's). Unlike OpenBarnyard,
// the allocator functions are the template's: the game has a copy of each
// for every T.
class T2GenericObjectPool : public T2Allocator {
public:
    struct UnusedObject {
        UnusedObject *pNextObject; // 0x0
    };

    virtual TBOOL IsAddressInPool(const void *a_pAddress) const = 0;

    // Users test this, not the virtual CanAllocate (the sound manager's unit
    // has its CanAllocate copies among the unused virtuals').
    TBOOL HasFreeObjects() const { return m_pHead != TNULL; }
    TUINT GetNumFreeObjects() const __asm__("Count__C12TUnk7F29A52C");

protected:
    void Initialise(UnusedObject *a_pObjects, TUINT a_uiMaxNumber, TUINT a_uiObjectSize) __asm__("Init__12TUnk7F29A52CPvii");
    UnusedObject *GetObject() __asm__("Pop__12TUnk7F29A52C");
    void ReturnObject(UnusedObject *a_pObject) __asm__("Push__12TUnk7F29A52CPv");

    UnusedObject *m_pHead; // 0x4
};

// A pool of a_iMaxNumber objects of T, allocated from another allocator.
template <class T>
class T2DynamicObjectPool : public T2GenericObjectPool {
public:
    // The size can differ from T's: the sound manager's pools at 0x54 and
    // 0x6C share one vtable but hold 0x1C- and 0x10-byte objects.
    T2DynamicObjectPool(T2Allocator *a_pAllocator, TINT a_iMaxNumber, TUINT a_uiObjectSize = sizeof(T))
    {
        m_pAllocator = a_pAllocator;
        m_iMaxNumber = a_iMaxNumber;
        m_uiObjectSize = a_uiObjectSize;
        m_pData = m_pAllocator->Malloc(m_iMaxNumber * m_uiObjectSize, 4);
        Initialise((UnusedObject *)m_pData, m_iMaxNumber, m_uiObjectSize);
    }

    virtual ~T2DynamicObjectPool() { m_pAllocator->Free(m_pData); }

    virtual void *Malloc(TUINT a_uiSize) { return GetObject(); }
    virtual void *Malloc(TUINT a_uiSize, TUINT a_uiAlignment) { return TNULL; }
    virtual void Free(void *a_pMem) { ReturnObject((UnusedObject *)a_pMem); }
    virtual TBOOL CanAllocate(TUINT a_uiSize) const { return m_pHead != TNULL; }
    virtual void *TryMalloc(TUINT a_uiSize)
    {
        if (HasFreeObjects())
            return GetObject();
        return TNULL;
    }
    virtual void *TryMalloc(TUINT a_uiSize, TUINT a_uiAlignment) { return TNULL; }

    virtual TUINT GetUsedSize() const { return (m_iMaxNumber - GetNumFreeObjects()) * m_uiObjectSize; }
    virtual TUINT GetCapacity() const { return m_iMaxNumber * m_uiObjectSize; }
    virtual TBOOL IsAddressInPool(const void *a_pAddress) const
    {
        return (TUINT)a_pAddress >= (TUINT)m_pData && (TUINT)a_pAddress < (TUINT)m_pData + m_iMaxNumber * m_uiObjectSize;
    }

private:
    T2Allocator *m_pAllocator; // 0x8
    TINT m_iMaxNumber;         // 0xC
    TUINT m_uiObjectSize;      // 0x10
    void *m_pData;             // 0x14
};

// A pool of a_iMaxNumber objects of T kept inside the pool itself. The
// objects start 16-aligned, after 8 bytes of padding (the sound manager's
// index pool: IsAddressInPool checks this + 0x10 to this + 0x10 + the size).
template <class T, TINT MaxNumber>
class T2ObjectPool : public T2GenericObjectPool {
public:
    T2ObjectPool() { Initialise((UnusedObject *)m_aObjects, MaxNumber, sizeof(T)); }
    virtual ~T2ObjectPool() {}

    // OpenToshi's: constructs a T in an object from the pool (the Malloc call
    // is virtual, and the placement new tests its result).
    T *NewObject() { return new (Malloc(sizeof(T))) T(); }

    // OpenBarnyard's: destroys the object and gives it back (the Free call
    // is virtual; the release build drops the IsAddressInPool assert).
    void DeleteObject(T *a_pObject)
    {
        a_pObject->~T();
        Free(a_pObject);
    }

    virtual void *Malloc(TUINT a_uiSize) { return GetObject(); }
    virtual void *Malloc(TUINT a_uiSize, TUINT a_uiAlignment) { return TNULL; }
    virtual void Free(void *a_pMem) { ReturnObject((UnusedObject *)a_pMem); }
    virtual TBOOL CanAllocate(TUINT a_uiSize) const { return m_pHead != TNULL; }
    virtual void *TryMalloc(TUINT a_uiSize)
    {
        if (HasFreeObjects())
            return GetObject();
        return TNULL;
    }
    virtual void *TryMalloc(TUINT a_uiSize, TUINT a_uiAlignment) { return TNULL; }

    virtual TUINT GetUsedSize() const { return (MaxNumber - GetNumFreeObjects()) * sizeof(T); }
    virtual TUINT GetCapacity() const { return MaxNumber * sizeof(T); }
    virtual TBOOL IsAddressInPool(const void *a_pAddress) const
    {
        return (TUINT)a_pAddress >= (TUINT)m_aObjects && (TUINT)a_pAddress < (TUINT)m_aObjects + MaxNumber * sizeof(T);
    }

private:
    TUINT8 m_aObjects[MaxNumber * sizeof(T)] __attribute__((aligned(16)));
};

#endif
