#ifndef GAME_AWORLDMESH_H
#define GAME_AWORLDMESH_H

#include "toshi/TMesh.h"

// The world mesh (0x14 bytes). Unlike OpenBarnyard's, it only overrides
// OnDestroy, as AStaticInstanceMesh (include/game/AStaticInstanceMesh.h);
// the word at 0x10 is only set to 0 in its unit. The code is in src/game/AWorldShader.cpp.
class AWorldMesh : public TMesh {
    TDECLARE_CLASS();

public:
    AWorldMesh();
    virtual ~AWorldMesh();
    virtual void OnDestroy();

    TUINT32 m_uiUnk10; // 0x10
};

#endif
