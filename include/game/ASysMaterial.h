#ifndef GAME_ASYSMATERIAL_H
#define GAME_ASYSMATERIAL_H

#include "toshi/TMaterial.h"
#include "toshi/TVector4.h"

// The material of ASysShader (0x70 bytes), as in OpenBarnyard. The names of the
// new functions are OpenBarnyard's. Both Create functions are inline, emitted
// after the static initialiser in the order of their definitions below; neither
// uses the blend mode. The code is in src/game/ASysShader.cpp.
class ASysMaterial : public TMaterial {
    TDECLARE_CLASS();

public:
    typedef TINT BLENDMODE;
    // The names are those of the particle files (AParticleManager::GetBlendMode). 5 and
    // 6 are used too; what they are for is not known.
    enum {
        BLENDMODE_DEFAULT = 0,
        BLENDMODE_TRANSLUCENT,
        BLENDMODE_MODULATE,
        BLENDMODE_ADDITIVE,
        BLENDMODE_SUBTRACTIVE
    };

    ASysMaterial();
    virtual ~ASysMaterial();
    virtual TBOOL Create();
    virtual TBOOL Create(BLENDMODE a_eBlendMode);
    virtual void SetBlendMode(BLENDMODE a_eBlendMode);

    TTextureResourceHAL *m_pTexture;   // 0x48
    TUINT m_uiUnk4C;        // 0x4C
    TUINT m_uiUnk50;        // 0x50
    TUINT m_uiUnk54;        // 0x54
    BLENDMODE m_eBlendMode; // 0x58
    TUINT m_uiUnk5C;        // 0x5C: the constructor doesn't set it
    TVector4 m_vUnk60;      // 0x60: (1, 1, 1, 1) at first
};

inline TBOOL ASysMaterial::Create(BLENDMODE a_eBlendMode)
{
    return TMaterial::Create();
}

inline TBOOL ASysMaterial::Create()
{
    return TMaterial::Create();
}

#endif
