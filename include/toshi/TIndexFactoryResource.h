#ifndef TOSHI_TINDEXFACTORYRESOURCE_H
#define TOSHI_TINDEXFACTORYRESOURCE_H

#include "toshi/TIndexFactoryResourceInterface.h"

// The GameCube index factory: it overrides Create and makes index pools
// through the renderer (as in OpenJPOG's and OpenBarnyard's Toshi). The code
// is in src/game/Unk7F2B1F6C.cpp.
class TIndexFactoryResource : public TIndexFactoryResourceInterface {
    TDECLARE_CLASS();

public:
    TIndexFactoryResource();
    virtual ~TIndexFactoryResource();

    virtual TBOOL Create(TIndexFactoryFormat *a_pIndexFormat, TUINT16 a_uiMaxStaticIndices, TUINT32 a_uiFlags);
    virtual TIndexPoolResourceInterface *CreatePoolResource(TUINT16 a_uiMaxStaticIndices, TUINT16 a_uiFlags);
};

#endif
