#ifndef GAME_AGRASSMATERIAL_H
#define GAME_AGRASSMATERIAL_H

#include "toshi/TMaterial.h"

// The grass material (0x5C bytes), as in OpenBarnyard; the same code as
// AStaticInstanceMaterial (include/game/AStaticInstanceMaterial.h). The new
// functions keep their addresses' names (the names are OpenBarnyard's).
// Both Create functions are inline, emitted after the shader's inline
// functions in the order of their definitions below. The code is in
// src/game/AGrassShader.cpp.
class AGrassMaterial : public TMaterial {
    TDECLARE_CLASS();

public:
    typedef TINT BLENDMODE;
    enum {
        BLENDMODE_DEFAULT = 0,
    };

    virtual ~AGrassMaterial();
    virtual TBOOL Create();
    virtual TBOOL Create(BLENDMODE a_eBlendMode) __asm__("fn_7F04F0C0");
    // Keeps the mode and sets FLAGS_BLENDING for any mode but the default.
    virtual void SetBlendMode(BLENDMODE a_eBlendMode) __asm__("fn_7F04EEC0");

    TTexture *m_aTextures[4]; // 0x48
    BLENDMODE m_eBlendMode;   // 0x58
};

inline TBOOL AGrassMaterial::Create(BLENDMODE a_eBlendMode)
{
    SetBlendMode(a_eBlendMode);
    return TMaterial::Create();
}

inline TBOOL AGrassMaterial::Create()
{
    return TMaterial::Create();
}

#endif
