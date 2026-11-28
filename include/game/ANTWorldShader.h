#ifndef GAME_ANTWORLDSHADER_H
#define GAME_ANTWORLDSHADER_H

#include "toshi/TShader.h"
#include "toshi/TSingleton.h"

class ANTWorldMaterial;
class ANTWorldMesh;

// The NT world shader (0x1C bytes); the same code as AGrassShader
// (include/game/AGrassShader.h), OpenBarnyard's AGrassShader. As with
// AStaticInstanceShader (include/game/AStaticInstanceShader.h), no code
// stores its vtable, its material's or its mesh's, and the file defines the
// shader first (the vtables come out in the reverse order). The linker
// removed the shader's constructor (nothing calls it), but its 0.5f stayed
// in .rodata, so it is TSTRIPPED (include/toshi/Defines.h). Its own
// functions are inline, emitted after the static initialiser in the order
// of their definitions below, and keep their addresses' names (the names
// are OpenBarnyard's). The code is in src/game/ANTWorldShader.cpp.
class ANTWorldShader : public TShader, public TSingleton<ANTWorldShader> {
    TDECLARE_CLASS();

public:
    ANTWorldShader() TSTRIPPED;
    virtual ~ANTWorldShader();
    virtual void EnableRenderEnvMap(TBOOL a_bEnable) __asm__("fn_7F0514A8");
    virtual TBOOL IsHighEndSkinning() __asm__("fn_7F0514AC");
    virtual void EnableHighEndSkinning(TBOOL a_bEnable) __asm__("fn_7F0514B4");
    virtual TBOOL IsCapableHighEndSkinning() __asm__("fn_7F0514B8");
    virtual TBOOL IsLightScattering() __asm__("fn_7F0514C0");
    virtual void SetLightScattering(TBOOL a_bEnable) __asm__("fn_7F0514C8");
    virtual TBOOL IsAlphaBlendMaterial() __asm__("fn_7F0514CC");
    virtual void SetAlphaBlendMaterial(TBOOL a_bIsAlphaBlendMaterial) __asm__("fn_7F0514D4");
    virtual ANTWorldMaterial *CreateMaterial(const TCHAR *a_szName) = 0;
    virtual ANTWorldMesh *CreateMesh(const TCHAR *a_szName) = 0;

    TUINT m_uiUnk10;  // 0x10
    TFLOAT m_fUnk14;  // 0x14
    TUINT m_uiUnk18;  // 0x18
};

inline void ANTWorldShader::EnableRenderEnvMap(TBOOL a_bEnable) {}
inline TBOOL ANTWorldShader::IsHighEndSkinning() { return TTRUE; }
inline void ANTWorldShader::EnableHighEndSkinning(TBOOL a_bEnable) {}
inline TBOOL ANTWorldShader::IsCapableHighEndSkinning() { return TTRUE; }
inline TBOOL ANTWorldShader::IsLightScattering() { return TFALSE; }
inline void ANTWorldShader::SetLightScattering(TBOOL a_bEnable) {}
inline TBOOL ANTWorldShader::IsAlphaBlendMaterial() { return TFALSE; }
inline void ANTWorldShader::SetAlphaBlendMaterial(TBOOL a_bIsAlphaBlendMaterial) {}

#endif
