#ifndef TOSHI_TVERTEXPOOLRESOURCE_H
#define TOSHI_TVERTEXPOOLRESOURCE_H

#include "toshi/TVertexPoolResourceInterface.h"
#include "toshi/TUnk7F2B38EC.h"

// The GameCube vertex pool (0x60 bytes). Like OpenBarnyard's platform
// TVertexPoolResource it keeps the eight stream offsets at 0x3C, but here
// they are relative to the buffer object at 0x5C (the three GameCube
// vertex-data buffers of game/Unk7F2B38EC.cpp). The code is in
// toshi/TVertexPoolResource.cpp.
class TVertexPoolResource : public TVertexPoolResourceInterface {
    TDECLARE_CLASS();

public:
    TVertexPoolResource();
    virtual ~TVertexPoolResource();

    virtual TBOOL Validate();
    virtual void Invalidate();
    virtual void OnDestroy();
    virtual TBOOL Lock(LockBuffer *a_pLockBuffer);
    virtual void Unlock(TUINT16 a_uiNewNumVertices);
    virtual TBOOL Create(TVertexFactoryResourceInterface *a_pFactory, TUINT16 a_uiMaxVertices, TUINT16 a_uiFlags);

    TUINT8 *Unk7F2B5FD0(TUINT a_uiStream) __asm__("fn_7F2B5FD0");
    TVertexFactoryResourceInterface *Unk7F2B6028() const __asm__("fn_7F2B6028");

    TUINT8 m_aUnk38[4];          // 0x38
    TUINT32 m_aUnk3C[8];         // 0x3C: offsets into the vertex buffer
    TUnk7F2B38EC *m_pUnk5C;      // 0x5C
};

#endif
