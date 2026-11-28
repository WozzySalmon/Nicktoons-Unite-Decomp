#ifndef GAME_AWORLDMATERIAL_H
#define GAME_AWORLDMATERIAL_H

#include "toshi/TMaterial.h"

// The world material (0x5C bytes), as in OpenBarnyard; the same code as
// AStaticInstanceMaterial (include/game/AStaticInstanceMaterial.h), with a
// constructor. The new
// functions keep their addresses' names (the names are OpenBarnyard's).
// Both Create functions are inline, emitted after the shader's inline
// functions in the order of their definitions below. The code is in
// src/game/AWorldShader.cpp.
class AWorldMaterial : public TMaterial {
    TDECLARE_CLASS();

public:
    typedef TINT BLENDMODE;
    enum {
        BLENDMODE_DEFAULT = 0,
    };

    AWorldMaterial();
    virtual ~AWorldMaterial();
    virtual TBOOL Create();
    virtual TBOOL Create(BLENDMODE a_eBlendMode) __asm__("fn_7F04D574");
    // Keeps the mode and sets FLAGS_BLENDING for any mode but the default.
    virtual void SetBlendMode(BLENDMODE a_eBlendMode) __asm__("fn_7F04D30C");

    TTexture *m_aTextures[4]; // 0x48
    BLENDMODE m_eBlendMode;   // 0x58
};

inline TBOOL AWorldMaterial::Create(BLENDMODE a_eBlendMode)
{
    SetBlendMode(a_eBlendMode);
    return TMaterial::Create();
}

inline TBOOL AWorldMaterial::Create()
{
    return TMaterial::Create();
}

#endif
