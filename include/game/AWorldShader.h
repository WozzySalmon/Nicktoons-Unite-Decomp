#ifndef GAME_AWORLDSHADER_H
#define GAME_AWORLDSHADER_H

#include "toshi/TShader.h"
#include "toshi/TSingleton.h"

class AWorldMaterial;
class AWorldMesh;

// The world shader (0x1C bytes), as in OpenBarnyard; the same code as
// AGrassShader (include/game/AGrassShader.h). The platform's classes derive
// from the three classes in another unit, so they have constructors here.
// The file defines the shader first (the vtables come out in the reverse
// order). Its own functions are inline, emitted after the static
// initialiser in the order of their definitions below, and keep their
// addresses' names (the names are OpenBarnyard's). The code is in
// src/game/AWorldShader.cpp.
class AWorldShader : public TShader, public TSingleton<AWorldShader> {
    TDECLARE_CLASS();

public:
    AWorldShader();
    virtual ~AWorldShader();
    virtual void EnableRenderEnvMap(TBOOL a_bEnable);
    virtual TBOOL IsHighEndSkinning();
    virtual void EnableHighEndSkinning(TBOOL a_bEnable);
    virtual TBOOL IsCapableHighEndSkinning();
    virtual TBOOL IsLightScattering();
    virtual void SetLightScattering(TBOOL a_bEnable);
    virtual TBOOL IsAlphaBlendMaterial();
    virtual void SetAlphaBlendMaterial(TBOOL a_bIsAlphaBlendMaterial);
    virtual AWorldMaterial *CreateMaterial(const TCHAR *a_szName) = 0;
    virtual AWorldMesh *CreateMesh(const TCHAR *a_szName) = 0;

    TUINT m_uiUnk10;  // 0x10
    TFLOAT m_fUnk14;  // 0x14
    TUINT m_uiUnk18;  // 0x18
};

inline void AWorldShader::EnableRenderEnvMap(TBOOL a_bEnable) {}
inline TBOOL AWorldShader::IsHighEndSkinning() { return TTRUE; }
inline void AWorldShader::EnableHighEndSkinning(TBOOL a_bEnable) {}
inline TBOOL AWorldShader::IsCapableHighEndSkinning() { return TTRUE; }
inline TBOOL AWorldShader::IsLightScattering() { return TFALSE; }
inline void AWorldShader::SetLightScattering(TBOOL a_bEnable) {}
inline TBOOL AWorldShader::IsAlphaBlendMaterial() { return TFALSE; }
inline void AWorldShader::SetAlphaBlendMaterial(TBOOL a_bIsAlphaBlendMaterial) {}

#endif
