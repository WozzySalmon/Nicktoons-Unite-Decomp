#ifndef GAME_ASTATICINSTANCESHADER_H
#define GAME_ASTATICINSTANCESHADER_H

#include "toshi/TShader.h"
#include "toshi/TSingleton.h"

class AStaticInstanceMaterial;
class AStaticInstanceMesh;

// The shader of the static instance meshes (0x10 bytes: TShader and the
// singleton's 4 bytes), as in OpenBarnyard. The platform's shader that
// derives from it isn't in this game: no code stores the shader's, the
// material's or the mesh's vtable, so none of them has a constructor here.
// The render manager (game/Unk7F055728.cpp, AApplication's TUnk7F055728)
// reads the singleton when it destroys the shaders. The code is
// in src/game/AStaticInstanceShader.cpp, which defines the shader before
// the material and the mesh: vtables come out in the reverse order of the
// class definitions, and the original's are the mesh's, the material's,
// then the shader's. So this header only declares the other two.
class AStaticInstanceShader : public TShader, public TSingleton<AStaticInstanceShader> {
    TDECLARE_CLASS();

public:
    virtual ~AStaticInstanceShader();
    virtual AStaticInstanceMaterial *CreateMaterial(const TCHAR *a_szName) = 0;
    virtual AStaticInstanceMesh *CreateMesh(const TCHAR *a_szName) = 0;
};

#endif
