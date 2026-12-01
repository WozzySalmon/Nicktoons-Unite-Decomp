#ifndef TOSHI_T2OBJECTPOOL_H
#define TOSHI_T2OBJECTPOOL_H

#include "toshi/Defines.h"

// AAIBehaviour's fixed-size pool of five 0x18-byte enemies (0x88 bytes).
// It is a POD member: the original stores a vtable pointer at +0 and uses the
// pool's own functions below, which this unit defines; no constructor or
// destructor is generated in the units that contain it.
class TUnk7F1B9D9C {
public:
    void *Malloc(TUINT a_uiSize);
    void *Malloc(TUINT a_uiSize, TUINT a_uiAlignment);
    void Free(void *a_pPtr);
    TBOOL CanAllocate(TUINT a_uiSize) const;
    void *TryMalloc(TUINT a_uiSize);
    void *TryMalloc(TUINT a_uiSize, TUINT a_uiAlignment);
    TUINT GetUsedSize();
    TUINT GetCapacity() const;
    TBOOL IsAddressInPool(const void *a_pAddress) const;
    void Unk7F1B9D14(TINT a_iFlag);

    void Initialise(void *a_pObjects, TINT a_iCount, TINT a_iStride);
    TINT GetNumFreeObjects() const;
    void *GetObject();
    void ReturnObject(void *a_pObject);

    TUINT8 m_aUnk00[0x4];     // 0x0
    void **m_ppHead;          // 0x4
    TUINT8 m_aUnk08[0x8];     // 0x8
    TUINT8 m_aObjects[0x78];  // 0x10
};

#endif
