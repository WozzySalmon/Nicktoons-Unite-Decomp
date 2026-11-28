#ifndef GAME_ASKINSHADER_H
#define GAME_ASKINSHADER_H

#include "toshi/TShader.h"
#include "toshi/TSingleton.h"
#include "toshi/TVector4.h"

class TVector3;
class ASkinMaterial;
class ASkinMesh;

// The skin shader (0x30 bytes), as in OpenBarnyard; the same code as
// AFXShader (include/game/AFXShader.h). Its members are 4 bytes further on,
// after the singleton's 4 bytes. The platform's shader
// derives from it in another unit, so it has a constructor here. The file
// defines the shader first (the vtables come out in the reverse order). Its
// own functions are inline, emitted after the static initialiser in the
// order of their definitions below, and keep their addresses' names (the
// names are OpenBarnyard's). The code is in src/game/ASkinShader.cpp.
class ASkinShader : public TShader, public TSingleton<ASkinShader> {
    TDECLARE_CLASS();

public:
    ASkinShader();
    virtual ~ASkinShader();

    virtual void EnableRenderEnvMap(TBOOL a_bEnable) __asm__("fn_7F0488C4");
    virtual TBOOL IsHighEndSkinning() __asm__("fn_7F0488C8");
    virtual void EnableHighEndSkinning(TBOOL a_bEnable) __asm__("fn_7F0488D0");
    virtual TBOOL IsCapableHighEndSkinning() __asm__("fn_7F0488D4");
    virtual TBOOL IsLightScattering() __asm__("fn_7F0488DC");
    virtual void SetLightScattering(TBOOL a_bEnable) __asm__("fn_7F0488E4");
    virtual TBOOL IsAlphaBlendMaterial() __asm__("fn_7F0488E8");
    virtual void SetAlphaBlendMaterial(TBOOL a_bIsAlphaBlendMaterial) __asm__("fn_7F0488F0");
    virtual ASkinMaterial *CreateMaterial(const TCHAR *a_szName) = 0;
    virtual ASkinMesh *CreateMesh(const TCHAR *a_szName) = 0;
    virtual TINT AddLight(const TVector3 &a_rPosition, TFLOAT a_fIntensity) = 0;
    virtual void SetLight(TINT a_iIndex, const TVector3 &a_rPosition, TFLOAT a_fIntensity) = 0;
    virtual void RemoveLight(TINT a_iIndex) = 0;
    // Two more pure slots than OpenBarnyard's. In the platform shader
    // (ASkinShaderHAL) AddLight returns -1, the next three do nothing and
    // the last returns 0.0f, so only the order of the three empty ones
    // can't be seen.
    virtual void Unk24() = 0;
    virtual TFLOAT Unk25() = 0;
    virtual void EnableClouds(TBOOL a_bEnabled) __asm__("fn_7F0488F4");
    virtual TBOOL IsEnabledClouds() __asm__("fn_7F0488F8");
    virtual TBOOL IsCapablePointLights() __asm__("fn_7F048900");
    virtual void SetPointLights(TBOOL a_bEnabled) __asm__("fn_7F048908");
    virtual TBOOL IsPointLightsEnabled() __asm__("fn_7F04890C");

    TINT32 m_iSomeColour; // 0x10: 0 at first
    TINT m_iUnk14;        // 0x14: 128 at first
    TFLOAT m_fUnk18;      // 0x18: 1 at first
    TINT m_iUnk1C;        // 0x1C: 0 at first
    TVector4 m_vUnk20;    // 0x20: (1, 1, 1, 1) at first
};

inline void ASkinShader::EnableRenderEnvMap(TBOOL a_bEnable) {}
inline TBOOL ASkinShader::IsHighEndSkinning() { return TTRUE; }
inline void ASkinShader::EnableHighEndSkinning(TBOOL a_bEnable) {}
inline TBOOL ASkinShader::IsCapableHighEndSkinning() { return TTRUE; }
inline TBOOL ASkinShader::IsLightScattering() { return TFALSE; }
inline void ASkinShader::SetLightScattering(TBOOL a_bEnable) {}
inline TBOOL ASkinShader::IsAlphaBlendMaterial() { return TFALSE; }
inline void ASkinShader::SetAlphaBlendMaterial(TBOOL a_bIsAlphaBlendMaterial) {}
inline void ASkinShader::EnableClouds(TBOOL a_bEnabled) {}
inline TBOOL ASkinShader::IsEnabledClouds() { return TFALSE; }
inline TBOOL ASkinShader::IsCapablePointLights() { return TFALSE; }
inline void ASkinShader::SetPointLights(TBOOL a_bEnabled) {}
inline TBOOL ASkinShader::IsPointLightsEnabled() { return TFALSE; }

#endif
