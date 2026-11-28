#ifndef GAME_ASKINMESH_H
#define GAME_ASKINMESH_H

#include "toshi/TMesh.h"

// The skin mesh (0x20 bytes): the same code as AFXMesh
// (include/game/AFXMesh.h). Unlike OpenBarnyard's, it only overrides
// OnDestroy, which releases its three materials. The destructor stores
// only TMesh's vtable (as AStaticInstanceMesh's). The code is in
// src/game/ASkinShader.cpp.
class ASkinMesh : public TMesh {
    TDECLARE_CLASS();

public:
    ASkinMesh();
    virtual ~ASkinMesh();
    virtual void OnDestroy();

    TUINT32 m_uiUnk10;             // 0x10
    TMaterial *m_apMaterials[3];   // 0x14
};

#endif
