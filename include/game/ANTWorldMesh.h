#ifndef GAME_ANTWORLDMESH_H
#define GAME_ANTWORLDMESH_H

#include "toshi/TMesh.h"

// The NT world mesh (0x14 bytes): it only overrides OnDestroy, as
// AStaticInstanceMesh (include/game/AStaticInstanceMesh.h); the word at 0x10
// isn't used in its unit. The code is in src/game/ANTWorldShader.cpp.
class ANTWorldMesh : public TMesh {
    TDECLARE_CLASS();

public:
    virtual ~ANTWorldMesh();
    virtual void OnDestroy();

    TUINT32 m_uiUnk10; // 0x10
};

#endif
