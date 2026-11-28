#ifndef GAME_ASYSMATERIAL_H
#define GAME_ASYSMATERIAL_H

#include "toshi/TMaterial.h"
#include "toshi/TVector4.h"

// The material of ASysShader (0x70 bytes), as in OpenBarnyard. The new
// functions keep their addresses' names (the names are OpenBarnyard's).
// Both Create functions are inline, emitted after the static initialiser
// in the order of their definitions below; neither uses the blend mode.
// The code is in src/game/ASysShader.cpp.
class ASysMaterial : public TMaterial {
    TDECLARE_CLASS();

public:
    typedef TINT BLENDMODE;
    enum {
        BLENDMODE_DEFAULT = 0,
    };

    ASysMaterial();
    virtual ~ASysMaterial();
    virtual TBOOL Create();
    virtual TBOOL Create(BLENDMODE a_eBlendMode) __asm__("fn_7F04749C");
    virtual void SetBlendMode(BLENDMODE a_eBlendMode) __asm__("fn_7F046DE8");

    TTexture *m_pTexture;   // 0x48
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
