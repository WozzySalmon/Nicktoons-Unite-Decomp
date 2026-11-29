#ifndef TOSHI_TNULLSCENERESOURCE_H
#define TOSHI_TNULLSCENERESOURCE_H

#include "toshi/TSceneObject.h"

// A scene object with no model (OpenJPOG's TNullSceneResource).
class TNullSceneResource : public TSceneObject {
    TDECLARE_CLASS();

public:
    TNullSceneResource();
    virtual ~TNullSceneResource();
};

#endif
