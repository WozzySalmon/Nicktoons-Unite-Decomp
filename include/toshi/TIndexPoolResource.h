#ifndef TOSHI_TINDEXPOOLRESOURCE_H
#define TOSHI_TINDEXPOOLRESOURCE_H

#include "toshi/TIndexPoolResourceInterface.h"
#include "toshi/TUnk7F2B38EC.h"

// The GameCube index pool (0x3C bytes), as in OpenBarnyard's platform
// TIndexPoolResource: one index-data buffer object instead of the three
// fields its desktop versions keep at 0x38. The code is in
// toshi/TIndexPoolResource.cpp.
class TIndexPoolResource : public TIndexPoolResourceInterface {
    TDECLARE_CLASS();

public:
    TIndexPoolResource();
    virtual ~TIndexPoolResource();

    virtual TBOOL Validate();
    virtual void Invalidate();
    virtual void OnDestroy();
    virtual TBOOL Lock(LockBuffer *a_pLockBuffer);
    virtual void Unlock(TUINT16 a_uiNewNumIndices);
    virtual TBOOL Create(TIndexFactoryResourceInterface *a_pFactory, TUINT16 a_uiMaxIndices, TUINT16 a_uiFlags);

    void *Unk7F2B2CF4() __asm__("fn_7F2B2CF4");
    TIndexFactoryResourceInterface *Unk7F2B2D2C() const __asm__("fn_7F2B2D2C");

    TUnk7F2B38EC *m_pUnk38; // 0x38
};

#endif
