#ifndef GAME_ASPRITESHADERHAL_H
#define GAME_ASPRITESHADERHAL_H

#include "game/ASpriteShader.h"
#include "game/ASpriteMaterial.h"
#include "game/ASpriteMesh.h"

// The GameCube sprite shader, its material and its mesh. The names of the
// shader's CreateMaterial, CreateMesh, CreateMeshPool, SetMaterial and
// SetColour, and of the mesh's Create, come from OpenToshi's classes of the
// same name; the Unk slots are named after the first function in them.
class ASpriteShaderHAL : public ASpriteShader {
    TDECLARE_CLASS();

public:
    ASpriteShaderHAL();
    virtual ~ASpriteShaderHAL();

    virtual void OnDestroy();
    virtual void Flush();
    virtual void StartFlush();
    virtual void EndFlush();
    virtual TBOOL Create();
    virtual TBOOL Validate();
    virtual void Invalidate();
    virtual void Render(void *a_pRenderPacket);

    virtual TMaterial *CreateMaterial(const TCHAR *a_szName);
    virtual ASpriteMesh *CreateMesh(TINT a_iUnk);
    virtual ASpriteMesh *CreateMeshPool(TINT a_iNumMeshes, TUINT32 *a_puiStride);
    virtual void Unk7F04C430(TINT a_iUnk);
    virtual void Unk7F04C434(TINT a_iUnk);
    virtual void Unk7F04C438(TINT a_iUnk);
    virtual void Unk7F04C43C(TINT a_iUnk);
    virtual void Unk7F04C440(TINT a_iUnk);
    virtual void Unk7F04C444(TINT a_iUnk, TINT a_iUnk2);
    virtual void Unk7F04C448(TINT a_iUnk, TINT a_iUnk2);
    virtual void Unk7F04C44C(TINT a_iUnk);
    virtual void Unk7F04C4C8(TINT a_iUnk);
    virtual void Unk7F04C450(TINT a_iUnk);
    virtual void SetMaterial(ASpriteMaterial *a_pMaterial);
    virtual void SetColour(const void *a_pColour);
    virtual void Unk7F04BD98(TINT a_iUnk);
    virtual void Unk7F04C4C4();
    virtual void Unk7F04C4CC();
    virtual void Unk7F04C4D0();
    virtual void BeginMeshGeneration();
    virtual void EndMeshGeneration();
};

// These two were emitted after the static initialiser in the original.
inline void ASpriteShaderHAL::StartFlush() {}
inline void ASpriteShaderHAL::EndFlush() {}

class ASpriteMaterialHAL : public ASpriteMaterial {
    TDECLARE_CLASS();

public:
    ASpriteMaterialHAL();
    virtual ~ASpriteMaterialHAL();

    virtual void PreRender();
    virtual void PostRender();
};

class ASpriteMeshHAL : public ASpriteMesh {
    TDECLARE_CLASS();

public:
    ASpriteMeshHAL();
    virtual ~ASpriteMeshHAL();

    virtual TBOOL Create(TUINT32 a_uiFlags, TUINT16 a_uiMaxVertices, TUINT16 a_uiMaxIndices);
    virtual TBOOL Render();
};

#endif
