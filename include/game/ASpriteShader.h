#ifndef GAME_ASPRITESHADER_H
#define GAME_ASPRITESHADER_H

#include "toshi/TShader.h"
#include "toshi/TMaterial.h"

class ASpriteMaterial;
class ASpriteMesh;

// Placeholder for the sprite shader (0x100 bytes) from game/Unk7F04A5A8.cpp.
// The parent class is TShader: its code is in that unit, only the slots this
// unit needs or overrides are shown. The virtual slots and the two material
// pointers come from this unit's code and OpenToshi's ASpriteShader, which
// names CreateMaterial, CreateMeshPool, CreateMesh, SetTransformEnabled,
// SetMaterial, SetColour, RenderTriangle, RenderLine and the mesh-generation
// functions. The other slots keep their addresses' names.
class ASpriteShader : public TShader {
    TDECLARE_CLASS();

public:
    ASpriteShader() __asm__("fn_7F04A614");
    virtual ~ASpriteShader();

    virtual void OnDestroy() __asm__("fn_7F04A9C8");
    virtual TBOOL Create() __asm__("fn_7F04A8E0");

    virtual TMaterial *CreateMaterial(const TCHAR *a_szName) = 0;
    virtual ASpriteMesh *CreateMesh(TINT a_iUnk) = 0;
    virtual ASpriteMesh *CreateMeshPool(TINT a_iNumMeshes, TUINT32 *a_puiStride) = 0;
    virtual void Unk7F04C430(TINT a_iUnk) = 0;
    virtual void Unk7F04C434(TINT a_iUnk) = 0;
    virtual void Unk7F04C438(TINT a_iUnk) = 0;
    virtual void Unk7F04C43C(TINT a_iUnk) = 0;
    virtual void Unk7F04C440(TINT a_iUnk) = 0;
    virtual TBOOL SetTransformEnabled(TINT a_iEnable) __asm__("fn_7F04A9E8");
    virtual void Unk7F04C444(TINT a_iUnk, TINT a_iUnk2) = 0;
    virtual void Unk7F04C448(TINT a_iUnk, TINT a_iUnk2) = 0;
    virtual void Unk7F04C44C(TINT a_iUnk) = 0;
    virtual void Unk7F04C4C8(TINT a_iUnk) = 0;
    virtual void Unk7F04C450(TINT a_iUnk) = 0;
    virtual void SetMaterial(ASpriteMaterial *a_pMaterial) __asm__("fn_7F04A9F8");
    virtual void SetColour(const void *a_pColour) __asm__("fn_7F04BEF8");
    virtual void Unk7F04BF28(TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3, TINT a_iUnk4) __asm__("fn_7F04BF28");
    virtual void Unk7F04BD98(TINT a_iUnk) __asm__("fn_7F04BD98");
    virtual void Unk7F04C4C4() = 0;

    virtual void Unk7F04AA0C(const TCHAR *a_szName) __asm__("fn_7F04AA0C");
    virtual void Unk7F04AAFC() __asm__("fn_7F04AAFC");
    virtual void Unk7F04AA80() __asm__("fn_7F04AA80");
    virtual void Unk7F04AEA0() __asm__("fn_7F04AEA0");
    virtual void Unk7F04AE44() __asm__("fn_7F04AE44");
    virtual void Unk7F04B288() __asm__("fn_7F04B288");
    virtual void Unk7F04B63C() __asm__("fn_7F04B63C");
    virtual void Unk7F04B5A8() __asm__("fn_7F04B5A8");
    virtual void Unk7F04B6F8() __asm__("fn_7F04B6F8");
    virtual void Unk7F04B810() __asm__("fn_7F04B810");
    virtual void Unk7F04C4CC() = 0;
    virtual void Unk7F04C4D0() = 0;
    virtual void BeginMeshGeneration() __asm__("fn_7F04BAE8");
    virtual void EndMeshGeneration() __asm__("fn_7F04BB00");

    TUINT8 m_aUnk0C[0x24];        // 0xC
    TUINT32 m_uiColour;           // 0x30
    TUINT8 m_aUnk34[0xAC];        // 0x34
    ASpriteMaterial *m_pLineMaterial; // 0xE0: "LineMat"
    ASpriteMaterial *m_pFillMaterial; // 0xE4: "FillMat"
    TUINT8 m_aUnkE8[0x18];        // 0xE8
};

#endif
