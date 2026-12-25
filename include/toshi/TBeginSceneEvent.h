#ifndef TOSHI_TBEGINSCENEEVENT_H
#define TOSHI_TBEGINSCENEEVENT_H

#include "toshi/Defines.h"

// The 8-byte stack object Unk06 (fn_7F2BA158) passes to TGenericEmitter::Throw.
struct TBeginSceneEvent {
    TUINT8 m_aUnk[8];
};

#endif
