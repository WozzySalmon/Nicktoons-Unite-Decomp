#ifndef GAME_ASKINMESHHAL_H
#define GAME_ASKINMESHHAL_H

#include "game/ASkinMesh.h"
#include "toshi/TTextureResourceHAL.h"

class ASkinMeshData;

// The GameCube skin mesh (0x28 bytes), the platform implementation of
// OpenBarnyard's ASkinMeshHAL. Only the first word after ASkinMesh is set
// by the constructor. The code is in src/game/ASkinShaderHAL.cpp.
class ASkinMeshHAL : public ASkinMesh {
    TDECLARE_CLASS();

public:
    ASkinMeshHAL();

    virtual TBOOL Render();
    virtual void OnDestroy();

    // Takes the mesh's data (a TRB symbol), flushes each part's buffer out
    // of the data cache and marks the mesh created.
    TBOOL Create(ASkinMeshData *a_pData);

    ASkinMeshData *m_pMeshData; // 0x20: the mesh data
    TINT m_iUnk24; // 0x24, not set by the constructor
};

#endif
