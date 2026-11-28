#ifndef GAME_AFXMESH_H
#define GAME_AFXMESH_H

#include "toshi/TMesh.h"

// The effects mesh (0x20 bytes). Unlike OpenBarnyard's, it only overrides
// OnDestroy, which releases its three materials. The destructor stores
// only TMesh's vtable (as AStaticInstanceMesh's). The code is in
// src/game/AFXShader.cpp.
class AFXMesh : public TMesh {
    TDECLARE_CLASS();

public:
    AFXMesh();
    virtual ~AFXMesh();
    virtual void OnDestroy();

    TUINT32 m_uiUnk10;             // 0x10
    TMaterial *m_apMaterials[3];   // 0x14
};

#endif
