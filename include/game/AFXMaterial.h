#ifndef GAME_AFXMATERIAL_H
#define GAME_AFXMATERIAL_H

#include "toshi/TMaterial.h"

// The effects material (0x54 bytes): OpenBarnyard's without the texture array
// (TMaterial has its own here). The names of the new functions are
// OpenBarnyard's. Both Create functions are inline, emitted after the shader's
// inline functions in the order of their definitions below. The code is in
// src/game/AFXShader.cpp.
class AFXMaterial : public TMaterial {
    TDECLARE_CLASS();

public:
    typedef TINT BLENDMODE;
    // Named after how the shader mixes them; the other numbers it knows have no name yet.
    enum {
        BLENDMODE_DEFAULT = 0,
        BLENDMODE_TRANSLUCENT = 1,
        BLENDMODE_ADDITIVE = 4
    };

    AFXMaterial();
    virtual ~AFXMaterial();
    virtual TBOOL Create();
    virtual TBOOL Create(BLENDMODE a_eBlendMode);
    // Keeps the mode and sets FLAGS_BLENDING for any mode but the default.
    virtual void SetBlendMode(BLENDMODE a_eBlendMode);

    BLENDMODE m_eBlendMode; // 0x48
    TINT m_iFXFlag;          // 0x4C
    TINT m_iUnk50;          // 0x50
};

inline TBOOL AFXMaterial::Create(BLENDMODE a_eBlendMode)
{
    SetBlendMode(a_eBlendMode);
    return TMaterial::Create();
}

inline TBOOL AFXMaterial::Create()
{
    return TMaterial::Create();
}

#endif
