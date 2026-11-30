#ifndef GAME_ASKINMESHHAL_H
#define GAME_ASKINMESHHAL_H

#include "game/ASkinMesh.h"
#include "toshi/TTexture.h"

// The GameCube skin mesh (0x28 bytes), the platform implementation of
// OpenBarnyard's ASkinMeshHAL. Only the first word after ASkinMesh is set
// by the constructor. The code is in src/game/ASkinShaderHAL.cpp.
class ASkinMeshHAL : public ASkinMesh {
    TDECLARE_CLASS();

public:
    ASkinMeshHAL();

    virtual TBOOL Render();
    virtual void OnDestroy();

    TINT m_iUnk20; // 0x20
    TINT m_iUnk24; // 0x24, not set by the constructor
};

#endif
