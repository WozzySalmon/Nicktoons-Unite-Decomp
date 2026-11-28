#ifndef GAME_ASYSSHADER_H
#define GAME_ASYSSHADER_H

#include "toshi/TShader.h"
#include "toshi/TSingleton.h"

class ASysMaterial;
class ASysMesh;

// The shader of the simple textured meshes (0x10 bytes: TShader and the
// singleton's 4 bytes), as in OpenBarnyard. The platform's shader derives
// from it in another unit, so the shader, its material and its mesh have
// constructors. The file defines the shader first: vtables come out in the
// reverse order of the class definitions, and the original's are the
// mesh's, the material's, then the shader's. Its own functions are inline,
// emitted after the static initialiser, and keep their addresses' names
// (the names are OpenBarnyard's). The code is in src/game/ASysShader.cpp.
class ASysShader : public TShader, public TSingleton<ASysShader> {
    TDECLARE_CLASS();

public:
    ASysShader();
    virtual ~ASysShader();
    virtual ASysMaterial *CreateMaterial(const TCHAR *a_szName) = 0;
    virtual ASysMesh *CreateMesh(const TCHAR *a_szName) = 0;
    virtual TBOOL IsLightScattering() __asm__("fn_7F047490");
    virtual void SetLightScattering(TBOOL a_bEnabled) __asm__("fn_7F047498");
};

inline TBOOL ASysShader::IsLightScattering() { return TFALSE; }
inline void ASysShader::SetLightScattering(TBOOL a_bEnabled) {}

#endif
