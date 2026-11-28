#ifndef GAME_ASkinMATERIAL_H
#define GAME_ASkinMATERIAL_H

#include "toshi/TMaterial.h"

// The skin material (0x58 bytes): as AFXMaterial
// (include/game/AFXMaterial.h), with one more word. The new functions keep
// their addresses' names (the names are OpenBarnyard's). Both Create
// functions are inline, emitted after the shader's inline functions in the
// order of their definitions below. The code is in
// src/game/ASkinShader.cpp.
class ASkinMaterial : public TMaterial {
    TDECLARE_CLASS();

public:
    typedef TINT BLENDMODE;
    enum {
        BLENDMODE_DEFAULT = 0,
    };

    ASkinMaterial();
    virtual ~ASkinMaterial();
    virtual TBOOL Create();
    virtual TBOOL Create(BLENDMODE a_eBlendMode) __asm__("fn_7F048914");
    // Keeps the mode and sets FLAGS_BLENDING for any mode but the default.
    virtual void SetBlendMode(BLENDMODE a_eBlendMode) __asm__("fn_7F048664");

    BLENDMODE m_eBlendMode; // 0x48
    TINT m_iUnk4C;          // 0x4C
    TINT m_iUnk50;          // 0x50
    TINT m_iUnk54;          // 0x54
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
