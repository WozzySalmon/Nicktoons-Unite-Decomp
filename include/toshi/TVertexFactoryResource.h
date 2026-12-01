#ifndef TOSHI_TVERTEXFACTORYRESOURCE_H
#define TOSHI_TVERTEXFACTORYRESOURCE_H

#include "toshi/TVertexFactoryResourceInterface.h"

// The GameCube vertex factory: it overrides Create and makes vertex pools
// through the renderer, as OpenBarnyard's and OpenJPOG's platform factories
// do. The code is in game/Unk7F2B38EC.cpp.
class TVertexFactoryResource : public TVertexFactoryResourceInterface {
    TDECLARE_CLASS();

public:
    TVertexFactoryResource();
    virtual ~TVertexFactoryResource();

    virtual TBOOL Create(TVertexFactoryFormat *a_pVertexFormat, TUINT16 a_uiMaxStaticVertices, TUINT32 a_uiFlags);
    virtual TVertexPoolResourceInterface *CreatePoolResource(TUINT16 a_uiMaxStaticVertices, TUINT16 a_uiFlags);
};

#endif
