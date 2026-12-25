#ifndef TOSHI_TENDSCENEEVENT_H
#define TOSHI_TENDSCENEEVENT_H

#include "toshi/Defines.h"

// The 8-byte stack object Unk07 (TRenderGCInterface::EndScene) passes to TGenericEmitter::Throw.
struct TEndSceneEvent {
    TUINT8 m_aUnk[8];
};

#endif
