#ifndef GAME_ANTWORLDMATERIAL_H
#define GAME_ANTWORLDMATERIAL_H

#include "toshi/TMaterial.h"

// The NT world material (0x5C bytes); the same code as
// AStaticInstanceMaterial (include/game/AStaticInstanceMaterial.h). The new
// functions keep their addresses' names (the names are OpenBarnyard's).
// Both Create functions are inline, emitted after the shader's inline
// functions in the order of their definitions below. The code is in
// src/game/ANTWorldShader.cpp.
class ANTWorldMaterial : public TMaterial {
    TDECLARE_CLASS();

public:
    typedef TINT BLENDMODE;
    enum {
        BLENDMODE_DEFAULT = 0,
    };

    virtual ~ANTWorldMaterial();
    virtual TBOOL Create();
    virtual TBOOL Create(BLENDMODE a_eBlendMode) __asm__("fn_7F0514D8");
    // Keeps the mode and sets FLAGS_BLENDING for any mode but the default.
    virtual void SetBlendMode(BLENDMODE a_eBlendMode) __asm__("fn_7F0512C0");

    TTexture *m_aTextures[4]; // 0x48
    BLENDMODE m_eBlendMode;   // 0x58
};

inline TBOOL ANTWorldMaterial::Create(BLENDMODE a_eBlendMode)
{
    SetBlendMode(a_eBlendMode);
    return TMaterial::Create();
}

inline TBOOL ANTWorldMaterial::Create()
{
    return TMaterial::Create();
}

#endif
