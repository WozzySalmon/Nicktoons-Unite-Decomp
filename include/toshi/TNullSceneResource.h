#ifndef TOSHI_TNULLSCENERESOURCE_H
#define TOSHI_TNULLSCENERESOURCE_H

#include "toshi/TResource.h"

// A scene's root "Viewports" resource (as in OpenJPOG). Its code is in
// game/Unk7F2B1AA0.cpp, not decompiled yet; only its class is needed here.
class TNullSceneResource : public TResource {
public:
    static TClass ms_oClass __asm__("_18TNullSceneResource.ms_oClass");
};

#endif
