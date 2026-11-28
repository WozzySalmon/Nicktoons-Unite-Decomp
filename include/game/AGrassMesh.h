#ifndef GAME_AGRASSMESH_H
#define GAME_AGRASSMESH_H

#include "toshi/TMesh.h"

// The grass mesh (0x14 bytes). Unlike OpenBarnyard's, it only overrides
// OnDestroy, which doesn't call TMesh's; the word at 0x10 isn't used in its
// unit. The code is in src/game/AGrassShader.cpp.
class AGrassMesh : public TMesh {
    TDECLARE_CLASS();

public:
    virtual ~AGrassMesh();
    virtual void OnDestroy();

    TUINT32 m_uiUnk10; // 0x10
};

#endif
