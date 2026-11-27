#ifndef TOSHI_TINDEXFACTORYRESOURCEINTERFACE_H
#define TOSHI_TINDEXFACTORYRESOURCEINTERFACE_H

#include "toshi/TResource.h"

class TIndexPoolResourceInterface;

// What kind of indices a factory makes (OpenBarnyard's).
struct TIndexFactoryFormat {
    TUINT32 m_uiIndexSize;
};

// The base of the renderer's index buffer factories (0x3C bytes), as in
// OpenBarnyard. The code is in src/toshi/TIndexFactoryResourceInterface.cpp.
class TIndexFactoryResourceInterface : public TResource {
    TDECLARE_CLASS();

public:
    TIndexFactoryResourceInterface();
    virtual ~TIndexFactoryResourceInterface();

    virtual TBOOL Create(TIndexFactoryFormat *a_pIndexFormat, TUINT16 a_uiMaxStaticIndices, TUINT32 a_uiFlags);
    virtual TIndexPoolResourceInterface *CreatePoolResource(TUINT16 a_uiMaxStaticIndices, TUINT16 a_uiFlags) = 0;

    // Counts the pool; the derived class makes it.
    TIndexPoolResourceInterface *CreatePool(TUINT16 a_uiMaxStaticIndices, TUINT32 a_uiFlags);

    TUINT m_uiNumPools;                 // 0x2C
    TIndexFactoryFormat m_IndexFormat;  // 0x30
    TUINT16 m_uiMaxStaticIndices;       // 0x34
    TUINT32 m_uiFlags;                  // 0x38
};

#endif
