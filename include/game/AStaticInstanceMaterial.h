#ifndef GAME_ASTATICINSTANCEMATERIAL_H
#define GAME_ASTATICINSTANCEMATERIAL_H

#include "toshi/TMaterial.h"

// The material of the static instance meshes (0x5C bytes), as in
// OpenBarnyard with the same 4 textures. The new functions keep their
// addresses' names (the names are OpenBarnyard's). Both Create functions are
// inline, emitted after the static initialiser in the order of their
// definitions below. The code is in src/game/AStaticInstanceShader.cpp.
class AStaticInstanceMaterial : public TMaterial {
    TDECLARE_CLASS();

public:
    typedef TINT BLENDMODE;
    enum {
        BLENDMODE_DEFAULT = 0,
    };

    virtual ~AStaticInstanceMaterial();
    virtual TBOOL Create();
    virtual TBOOL Create(BLENDMODE a_eBlendMode) __asm__("fn_7F04F438");
    // Keeps the mode and sets FLAGS_BLENDING for any mode but the default.
    virtual void SetBlendMode(BLENDMODE a_eBlendMode) __asm__("fn_7F04F250");

    TTexture *m_aTextures[4]; // 0x48
    BLENDMODE m_eBlendMode;   // 0x58
};

inline TBOOL AStaticInstanceMaterial::Create(BLENDMODE a_eBlendMode)
{
    SetBlendMode(a_eBlendMode);
    return TMaterial::Create();
}

inline TBOOL AStaticInstanceMaterial::Create()
{
    return TMaterial::Create();
}

#endif
