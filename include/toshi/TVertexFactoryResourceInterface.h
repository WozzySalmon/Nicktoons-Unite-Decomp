#ifndef TOSHI_TVERTEXFACTORYRESOURCEINTERFACE_H
#define TOSHI_TVERTEXFACTORYRESOURCEINTERFACE_H

#include "toshi/TResource.h"

class TVertexPoolResourceInterface;

// One vertex stream of a factory's format (OpenBarnyard's). The
// constructor matched only with one zero for both stores, written as a local.
struct TVertexStreamFormat {
    TVertexStreamFormat() { TUINT32 uiZero = 0; m_uiVertexSize = uiZero; m_Unk = uiZero; }

    TUINT16 m_uiVertexSize; // 0x0
    TUINT32 m_Unk;          // 0x4
};

// What kind of vertices a factory makes (0x44 bytes, OpenBarnyard's).
struct TVertexFactoryFormat {
    TVertexFactoryFormat() : m_uiNumStreams(0) {}

    // de Blob's (OpenToshi), without its asserts.
    void SetNumStreams(TUINT a_uiNumStreams) { m_uiNumStreams = a_uiNumStreams; }
    TVertexStreamFormat *GetStreamFormat(TUINT a_uiStream) { return &m_aStreamFormats[a_uiStream]; }

    TUINT m_uiNumStreams;                      // 0x0
    TVertexStreamFormat m_aStreamFormats[8];   // 0x4
};

// The base of the renderer's vertex buffer factories (0x7C bytes), as in
// OpenBarnyard. The code is in src/toshi/TVertexFactoryResourceInterface.cpp.
class TVertexFactoryResourceInterface : public TResource {
    TDECLARE_CLASS();

public:
    TVertexFactoryResourceInterface();
    virtual ~TVertexFactoryResourceInterface();

    virtual TBOOL Create(TVertexFactoryFormat *a_pVertexFormat, TUINT16 a_uiMaxStaticVertices, TUINT32 a_uiFlags);
    virtual TVertexPoolResourceInterface *CreatePoolResource(TUINT16 a_uiMaxStaticVertices, TUINT16 a_uiFlags) = 0;

    // Counts the pool; the derived class makes it.
    TVertexPoolResourceInterface *CreatePool(TUINT16 a_uiMaxStaticVertices, TUINT32 a_uiFlags);

    TUINT m_uiNumPools;                  // 0x2C
    TVertexFactoryFormat m_VertexFormat; // 0x30
    TUINT16 m_uiMaxStaticVertices;       // 0x74
    TUINT32 m_uiFlags;                   // 0x78
};

#endif
