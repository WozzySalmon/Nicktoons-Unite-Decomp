#ifndef TOSHI_TBEGINSCENEEVENT_H
#define TOSHI_TBEGINSCENEEVENT_H

#include "toshi/Defines.h"

// The 8-byte stack object Unk06 (TRenderGCInterface::BeginScene) passes to TGenericEmitter::Throw.
struct TBeginSceneEvent {
    TUINT8 m_aUnk[8];
};

#endif
