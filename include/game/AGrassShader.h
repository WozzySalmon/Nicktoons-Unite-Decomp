#ifndef GAME_AGRASSSHADER_H
#define GAME_AGRASSSHADER_H

#include "toshi/TShader.h"
#include "toshi/TSingleton.h"

class AGrassMaterial;
class AGrassMesh;

// The grass shader (0x1C bytes), as in OpenBarnyard. As with
// AStaticInstanceShader (include/game/AStaticInstanceShader.h), no code
// stores its vtable, its material's or its mesh's, and the file defines the
// shader first (the vtables come out in the reverse order). The linker
// removed the shader's constructor (nothing calls it), but its 0.5f stayed
// in .rodata, so it is TSTRIPPED (include/toshi/Defines.h). Its own
// functions are inline, emitted after the static initialiser in the order
// of their definitions below, and keep their addresses' names (the names
// are OpenBarnyard's). The code is in src/game/AGrassShader.cpp.
class AGrassShader : public TShader, public TSingleton<AGrassShader> {
    TDECLARE_CLASS();

public:
    AGrassShader() TSTRIPPED;
    virtual ~AGrassShader();
    virtual void EnableRenderEnvMap(TBOOL a_bEnable) __asm__("fn_7F04F090");
    virtual TBOOL IsHighEndSkinning() __asm__("fn_7F04F094");
    virtual void EnableHighEndSkinning(TBOOL a_bEnable) __asm__("fn_7F04F09C");
    virtual TBOOL IsCapableHighEndSkinning() __asm__("fn_7F04F0A0");
    virtual TBOOL IsLightScattering() __asm__("fn_7F04F0A8");
    virtual void SetLightScattering(TBOOL a_bEnable) __asm__("fn_7F04F0B0");
    virtual TBOOL IsAlphaBlendMaterial() __asm__("fn_7F04F0B4");
    virtual void SetAlphaBlendMaterial(TBOOL a_bIsAlphaBlendMaterial) __asm__("fn_7F04F0BC");
    virtual AGrassMaterial *CreateMaterial(const TCHAR *a_szName) = 0;
    virtual AGrassMesh *CreateMesh(const TCHAR *a_szName) = 0;

    TUINT m_uiUnk10;  // 0x10
    TFLOAT m_fUnk14;  // 0x14
    TUINT m_uiUnk18;  // 0x18
};

inline void AGrassShader::EnableRenderEnvMap(TBOOL a_bEnable) {}
inline TBOOL AGrassShader::IsHighEndSkinning() { return TTRUE; }
inline void AGrassShader::EnableHighEndSkinning(TBOOL a_bEnable) {}
inline TBOOL AGrassShader::IsCapableHighEndSkinning() { return TTRUE; }
inline TBOOL AGrassShader::IsLightScattering() { return TFALSE; }
inline void AGrassShader::SetLightScattering(TBOOL a_bEnable) {}
inline TBOOL AGrassShader::IsAlphaBlendMaterial() { return TFALSE; }
inline void AGrassShader::SetAlphaBlendMaterial(TBOOL a_bIsAlphaBlendMaterial) {}

#endif
