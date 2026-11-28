#ifndef GAME_AFXSHADER_H
#define GAME_AFXSHADER_H

#include "toshi/TShader.h"
#include "toshi/TSingleton.h"
#include "toshi/TVector4.h"

class TVector3;
class AFXMaterial;
class AFXMesh;

// The effects shader (0x30 bytes), as in OpenBarnyard; its members are 4
// bytes further on, after the singleton's 4 bytes. The platform's shader
// derives from it in another unit, so it has a constructor here. The file
// defines the shader first (the vtables come out in the reverse order). Its
// own functions are inline, emitted after the static initialiser in the
// order of their definitions below, and keep their addresses' names (the
// names are OpenBarnyard's). The code is in src/game/AFXShader.cpp.
class AFXShader : public TShader, public TSingleton<AFXShader> {
    TDECLARE_CLASS();

public:
    AFXShader();
    virtual ~AFXShader();

    virtual void EnableRenderEnvMap(TBOOL a_bEnable) __asm__("fn_7F04F8E8");
    virtual TBOOL IsHighEndSkinning() __asm__("fn_7F04F8EC");
    virtual void EnableHighEndSkinning(TBOOL a_bEnable) __asm__("fn_7F04F8F4");
    virtual TBOOL IsCapableHighEndSkinning() __asm__("fn_7F04F8F8");
    virtual TBOOL IsLightScattering() __asm__("fn_7F04F900");
    virtual void SetLightScattering(TBOOL a_bEnable) __asm__("fn_7F04F908");
    virtual TBOOL IsAlphaBlendMaterial() __asm__("fn_7F04F90C");
    virtual void SetAlphaBlendMaterial(TBOOL a_bIsAlphaBlendMaterial) __asm__("fn_7F04F914");
    virtual AFXMaterial *CreateMaterial(const TCHAR *a_szName) = 0;
    virtual AFXMesh *CreateMesh(const TCHAR *a_szName) = 0;
    virtual TINT AddLight(const TVector3 &a_rPosition, TFLOAT a_fIntensity) = 0;
    virtual void SetLight(TINT a_iIndex, const TVector3 &a_rPosition, TFLOAT a_fIntensity) = 0;
    virtual void RemoveLight(TINT a_iIndex) = 0;
    virtual void EnableClouds(TBOOL a_bEnabled) __asm__("fn_7F04F918");
    virtual TBOOL IsEnabledClouds() __asm__("fn_7F04F91C");
    virtual TBOOL IsCapablePointLights() __asm__("fn_7F04F924");
    virtual void SetPointLights(TBOOL a_bEnabled) __asm__("fn_7F04F92C");
    virtual TBOOL IsPointLightsEnabled() __asm__("fn_7F04F930");

    TINT32 m_iSomeColour; // 0x10: 0 at first
    TINT m_iUnk14;        // 0x14: 128 at first
    TFLOAT m_fUnk18;      // 0x18: 1 at first
    TINT m_iUnk1C;        // 0x1C: 0 at first
    TVector4 m_vUnk20;    // 0x20: (1, 1, 1, 1) at first
};

inline void AFXShader::EnableRenderEnvMap(TBOOL a_bEnable) {}
inline TBOOL AFXShader::IsHighEndSkinning() { return TTRUE; }
inline void AFXShader::EnableHighEndSkinning(TBOOL a_bEnable) {}
inline TBOOL AFXShader::IsCapableHighEndSkinning() { return TTRUE; }
inline TBOOL AFXShader::IsLightScattering() { return TFALSE; }
inline void AFXShader::SetLightScattering(TBOOL a_bEnable) {}
inline TBOOL AFXShader::IsAlphaBlendMaterial() { return TFALSE; }
inline void AFXShader::SetAlphaBlendMaterial(TBOOL a_bIsAlphaBlendMaterial) {}
inline void AFXShader::EnableClouds(TBOOL a_bEnabled) {}
inline TBOOL AFXShader::IsEnabledClouds() { return TFALSE; }
inline TBOOL AFXShader::IsCapablePointLights() { return TFALSE; }
inline void AFXShader::SetPointLights(TBOOL a_bEnabled) {}
inline TBOOL AFXShader::IsPointLightsEnabled() { return TFALSE; }

#endif
