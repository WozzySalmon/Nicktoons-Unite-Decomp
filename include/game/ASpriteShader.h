#ifndef GAME_ASPRITESHADER_H
#define GAME_ASPRITESHADER_H

#include "toshi/TShader.h"
#include "toshi/TMaterial.h"
#include "toshi/TSingleton.h"
#include "toshi/TNodeList.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector2.h"
#include "toshi/TVertexPoolResourceInterface.h"
#include "toshi/TIndexPoolResourceInterface.h"
#include "game/ASpriteMeshLockBuffer.h"

class ASpriteMaterial;
// Declared only: the original defines the shader before the mesh (its
// vtables come out mesh, material, shader: the reverse of definition order).
class ASpriteMesh;

// OpenToshi's sprite shader. The node of its mesh list holds one mesh of
// the pool (it has no data of its own before the mesh pointer). The list
// and its iterator are Toshi's TNodeList, as in the other units that use it.
class ASpriteMeshNode : public TNodeList<ASpriteMeshNode>::TNode {
public:
    ASpriteMeshNode(ASpriteMesh *a_pMesh) : m_pMesh(a_pMesh) {}

    ASpriteMesh *m_pMesh; // 0xC
};

// The transform-enabled flag is bit 26 of m_uiFlags.
struct ASpriteShaderFlags {
    TUINT32 m_uiUnk0 : 5;
    TUINT32 m_bTransformEnabled : 1;
    TUINT32 m_uiUnk6 : 26;
};

// The sprite shader (0x100 bytes), as in OpenToshi: a node list of the 256
// meshes of the pool, two materials, and the vertex/index state used to
// generate sprites directly into the GameCube's GX FIFO. The names of
// CreateMaterial, CreateMesh, CreateMeshPool, SetMaterial, SetColour and the
// render functions are OpenToshi's; the other slots are named after their
// first functions. The code is in src/game/ASpriteShader.cpp.
class ASpriteShader : public TShader, public TSingleton<ASpriteShader> {
    TDECLARE_CLASS();

public:
    ASpriteShader();
    virtual ~ASpriteShader();

    virtual void OnDestroy();
    virtual TBOOL Create();

    virtual TMaterial *CreateMaterial(const TCHAR *a_szName) = 0;
    virtual ASpriteMesh *CreateMesh(TINT a_iUnk) = 0;
    virtual ASpriteMesh *CreateMeshPool(TINT a_iNumMeshes, TUINT32 *a_puiStride) = 0;
    virtual void Unk7F04C430(TINT a_iUnk) = 0;
    virtual void Unk7F04C434(TINT a_iUnk) = 0;
    virtual void Unk7F04C438(TINT a_iUnk) = 0;
    virtual void Unk7F04C43C(TINT a_iUnk) = 0;
    virtual void Unk7F04C440(TINT a_iUnk) = 0;
    virtual void SetTransformEnabled(TINT a_iEnable);
    virtual void Unk7F04C444(TINT a_iUnk, TINT a_iUnk2) = 0;
    virtual void Unk7F04C448(TINT a_iUnk, TINT a_iUnk2) = 0;
    virtual void Unk7F04C44C(TINT a_iUnk) = 0;
    virtual void Unk7F04C4C8(TINT a_iUnk) = 0;
    virtual void Unk7F04C450(TINT a_iUnk) = 0;
    virtual void SetMaterial(ASpriteMaterial *a_pMaterial);
    virtual void SetColour(const void *a_pColour);
    virtual void SetColourWord(TINT a_iColour);
    virtual void Unk7F04BD98(TINT a_iUnk);
    virtual void Unk7F04C4C4() = 0;

    virtual void SetTransform(const TMatrix44 &a_rcTransform);
    // The parameters are const: the five passed on the stack are then
    // read-only memory, which the scheduler may load before the FIFO stores.
    virtual void RenderTriangle(const TFLOAT a_fX1, const TFLOAT a_fY1, const TFLOAT a_fX2, const TFLOAT a_fY2,
                             const TFLOAT a_fX3, const TFLOAT a_fY3, const TFLOAT a_fZ, const TFLOAT a_fU1,
                             const TFLOAT a_fV1, const TFLOAT a_fU2, const TFLOAT a_fV2, const TFLOAT a_fU3,
                             const TFLOAT a_fV3);
    virtual void RenderTriangle(const TVector2 &a_rPos1, const TVector2 &a_rUV1, const TVector2 &a_rPos2,
                             const TVector2 &a_rUV2, const TVector2 &a_rPos3, const TVector2 &a_rUV3, TFLOAT a_fZ);
    virtual void RenderRectangle(TFLOAT a_fX1, TFLOAT a_fY1, TFLOAT a_fX2, TFLOAT a_fY2, TFLOAT a_fZ, TFLOAT a_fU1,
                             TFLOAT a_fV1, TFLOAT a_fU2, TFLOAT a_fV2);
    virtual void RenderRectangle(const TVector2 &a_rPos1, const TVector2 &a_rUV1, const TVector2 &a_rPos2,
                             const TVector2 &a_rUV2, TFLOAT a_fZ);
    virtual void RenderTriStrip(const TVector2 *a_pPositions, const TVector2 *a_pUVs, TINT a_iNumVertices);
    virtual void RenderLine(TFLOAT a_fX1, TFLOAT a_fY1, TFLOAT a_fX2, TFLOAT a_fY2, TFLOAT a_fZ);
    virtual void RenderLine(const TVector2 &a_rFrom, const TVector2 &a_rTo, TFLOAT a_fZ);
    virtual void RenderOutlineRectangle(const TVector2 &a_rMin, const TVector2 &a_rMax, TFLOAT a_fZ);
    virtual void RenderFilledRectangle(const TVector2 &a_rMin, const TVector2 &a_rMax, TFLOAT a_fZ);
    virtual void Unk7F04C4CC() = 0;
    virtual void Unk7F04C4D0() = 0;
    virtual void BeginMeshGeneration();
    virtual void EndMeshGeneration();

    void RenderLineImpl(TFLOAT a_fX1, TFLOAT a_fY1, TFLOAT a_fX2, TFLOAT a_fY2, TFLOAT a_fZ);
    ASpriteMesh *GetCurrentMesh();

    TUINT32 m_uiFlags;                  // 0x10
    TUINT32 m_uiUnk14;                  // 0x14
    TFLOAT m_fUnk18;                    // 0x18: 1.0f
    TUINT32 m_uiUnk1C;                  // 0x1C
    TUINT32 m_uiUnk20;                  // 0x20
    TUINT32 m_uiUnk24;                  // 0x24
    TUINT32 m_uiUnk28;                  // 0x28
    ASpriteMaterial *m_pMaterial;       // 0x2C
    TUINT32 m_uiColour;                 // 0x30
    TUINT32 m_uiUnk34;                  // 0x34
    TVector2 m_vUnk38;                  // 0x38
    TVector2 m_vUnk40;                  // 0x40
    TUINT8 m_aUnk48[8];                 // 0x48
    TMatrix44 m_mTransform;             // 0x50
    TBOOL m_bTransformChanged;          // 0x90
    TNodeList<ASpriteMeshNode> m_lMeshes; // 0x94
    TNodeList<ASpriteMeshNode>::Iterator m_itCurrentMesh; // 0xA4
    ASpriteMeshLockBuffer m_oLockBuffer; // 0xA8
    TINT m_iNumIndices;                 // 0xD8
    TINT m_iNumVertices;                // 0xDC
    ASpriteMaterial *m_pLineMaterial;   // 0xE0: "LineMat"
    ASpriteMaterial *m_pFillMaterial;   // 0xE4: "FillMat"
    TUINT32 m_uiMeshFlags;              // 0xE8
    TUINT16 m_uiMaxVertices;            // 0xEC
    TUINT16 m_uiMaxIndices;             // 0xEE
    ASpriteMesh *m_pInitialMeshAllocation; // 0xF0
    TUINT8 m_aUnkF4[0xC];             // 0xF4
};

// Emitted after the static initialiser, as in the original.
inline void ASpriteShader::SetColour(const void *a_pColour)
{
    const TUINT8 *p = (const TUINT8 *)a_pColour;
    m_uiColour = (p[1] << 24) | (p[2] << 16) | (p[3] << 8) | p[0];
}

inline void ASpriteShader::SetColourWord(TINT a_iColour)
{
    m_uiColour = a_iColour;
}

#endif
