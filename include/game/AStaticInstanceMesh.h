#ifndef GAME_ASTATICINSTANCEMESH_H
#define GAME_ASTATICINSTANCEMESH_H

#include "toshi/TMesh.h"

// The mesh of the static instance shader (0x14 bytes). Unlike OpenBarnyard's,
// it only overrides OnDestroy; the word at 0x10 isn't used in its unit. The
// code is in src/game/AStaticInstanceShader.cpp.
class AStaticInstanceMesh : public TMesh {
    TDECLARE_CLASS();

public:
    virtual ~AStaticInstanceMesh();
    virtual void OnDestroy();

    TUINT32 m_uiUnk10; // 0x10
};

#endif
