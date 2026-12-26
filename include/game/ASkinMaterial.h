#ifndef GAME_ASKINMATERIAL_H
#define GAME_ASKINMATERIAL_H

#include "toshi/TMaterial.h"

class ASkinMeshHAL;
class ASkinMeshData;

// The skin material (0x58 bytes): as AFXMaterial (include/game/AFXMaterial.h),
// with one more word. The names of the new functions are OpenBarnyard's. Both
// Create functions are inline, emitted after the shader's inline functions in
// the order of their definitions below. The code is in
// src/game/ASkinShader.cpp.
class ASkinMaterial : public TMaterial {
    TDECLARE_CLASS();

public:
    typedef TINT BLENDMODE;
    // Named after how the shader mixes them; the other numbers it knows have no name yet.
    enum {
        BLENDMODE_DEFAULT = 0,
        BLENDMODE_TRANSLUCENT = 1,
        BLENDMODE_ADDITIVE = 5
    };

    ASkinMaterial();
    virtual ~ASkinMaterial();
    virtual TBOOL Create();
    virtual TBOOL Create(BLENDMODE a_eBlendMode);
    // Keeps the mode and sets FLAGS_BLENDING for any mode but the default.
    virtual void SetBlendMode(BLENDMODE a_eBlendMode);

    BLENDMODE m_eBlendMode; // 0x48
    TINT m_iUnk4C;          // 0x4C
    ASkinMeshData *m_pSkinData; // 0x50: the skin data
    ASkinMeshHAL *m_pMesh;    // 0x54: the mesh
};

inline TBOOL ASkinMaterial::Create(BLENDMODE a_eBlendMode)
{
    SetBlendMode(a_eBlendMode);
    return TMaterial::Create();
}

inline TBOOL ASkinMaterial::Create()
{
    return TMaterial::Create();
}

#endif
