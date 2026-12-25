// Unit 0x7F04A5A8-0x7F04BF88 (was game/ASpriteShader.cpp): the sprite
// shader, its material and its mesh (include/game/ASpriteShader.h,
// ASpriteMaterial.h, ASpriteMesh.h), in one file. The platform's classes
// derive from these in game/ASpriteShaderHAL.cpp.
#include <new>
// Nothing here uses them, but the original's .rodata has TRenderName.h's
// string after "bad_alloc", then TTextureFactory.h's, so the file includes
// them or a header that does.
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TRenderInterface.h"
#include "dolphin/gx.h"
#include "game/ASpriteShader.h"
#include "game/ASpriteMaterial.h"
#include "game/ASpriteMesh.h"
#include "toshi/TTextureResourceHAL.h"

TDEFINE_CLASS_NORUNTIME(ASpriteShader, TShader, 0x10000, 1);

template <> ASpriteShader *TSingleton<ASpriteShader>::ms_pSingleton = TNULL;

TDEFINE_CLASS_NORUNTIME(ASpriteMaterial, TMaterial, 0x10000, 1);

TDEFINE_CLASS_NORUNTIME(ASpriteMesh, TMesh, 0x10000, 1);

ASpriteShader::ASpriteShader()
    : m_bTransformChanged(TFALSE), m_itCurrentMesh(TNULL)
{
    TVector2 vUnk;
    m_iNumIndices = 0;
    m_iNumVertices = 0;
    m_pLineMaterial = TNULL;
    m_pFillMaterial = TNULL;
    m_uiMaxVertices = 0x28;
    m_uiMeshFlags = 100;
    m_uiMaxIndices = 0x28;
    m_fUnk18 = 1.0f;
    m_uiFlags = ((m_uiFlags & 0x7FFFFFFF) | 0x70000000) & 0xF3FFFFFF | 0x02000000;
    m_pInitialMeshAllocation = TNULL;
    m_uiUnk14 = 4;
    m_uiUnk1C = 4;
    m_uiUnk28 = 4;
    m_uiUnk20 = 5;
    m_uiColour = 0xFFFFFFFF;
    m_uiUnk24 = 0;
    m_pMaterial = TNULL;
    m_uiUnk34 = 0;
    m_vUnk38 = vUnk;
    m_vUnk40 = vUnk;
    m_mTransform = TMatrix44::IDENTITY;
}

ASpriteShader::~ASpriteShader()
{
    ASpriteMaterial *pMaterial = m_pLineMaterial;
    pMaterial->OnDestroy();
    delete pMaterial;
    pMaterial = m_pFillMaterial;
    pMaterial->OnDestroy();
    delete pMaterial;
    TFree(m_pInitialMeshAllocation);
}

TBOOL ASpriteShader::Create()
{
    TBOOL bCreated = TShader::Create();
    if (bCreated) {
        TUINT32 uiStride;
        m_pInitialMeshAllocation = CreateMeshPool(256, &uiStride);
        for (TINT i = 0; i < 256; i++) {
            ASpriteMesh *pMesh = (ASpriteMesh *)((TUINT8 *)m_pInitialMeshAllocation + i * uiStride);
            pMesh->Create(m_uiMeshFlags | 0x4000, m_uiMaxVertices, m_uiMaxIndices);
            m_lMeshes.InsertTail(new ASpriteMeshNode(pMesh));
        }
    }
    return bCreated;
}

void ASpriteShader::OnDestroy()
{
    TShader::OnDestroy();
}

void ASpriteShader::SetTransformEnabled(TINT a_iEnable)
{
    ((ASpriteShaderFlags *)&m_uiFlags)->m_bTransformEnabled = a_iEnable;
}

void ASpriteShader::SetMaterial(ASpriteMaterial *a_pMaterial)
{
    if (m_pMaterial != a_pMaterial)
        m_pMaterial = a_pMaterial;
}

void ASpriteShader::SetTransform(const TMatrix44 &a_rcTransform)
{
    m_bTransformChanged = TTRUE;
    m_mTransform = a_rcTransform;
}

void ASpriteShader::RenderTriangle(const TVector2 &a_rPos1, const TVector2 &a_rUV1, const TVector2 &a_rPos2,
                                 const TVector2 &a_rUV2, const TVector2 &a_rPos3, const TVector2 &a_rUV3,
                                 TFLOAT a_fZ)
{
    RenderTriangle(a_rPos1.x, a_rPos1.y, a_rPos2.x, a_rPos2.y, a_rPos3.x, a_rPos3.y, a_fZ, a_rUV1.x, a_rUV1.y, a_rUV2.x,
                a_rUV2.y, a_rUV3.x, a_rUV3.y);
}

void ASpriteShader::RenderTriangle(const TFLOAT a_fX1, const TFLOAT a_fY1, const TFLOAT a_fX2, const TFLOAT a_fY2, const TFLOAT a_fX3, const TFLOAT a_fY3,
                                 const TFLOAT a_fZ, const TFLOAT a_fU1, const TFLOAT a_fV1, const TFLOAT a_fU2, const TFLOAT a_fV2, const TFLOAT a_fU3,
                                 const TFLOAT a_fV3)
{
    TGXMatrix oModelView;
    TMatrix44 oTransform;
    TUINT32 uiColour = m_uiColour;

    TRenderInterface::GetSingleton()->GetCurrentContext();
    oTransform = m_mTransform;
    MakeGXMatrix(&oModelView, &oTransform);
    GXLoadPosMtxImm(&oModelView, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(0);
    GXSetZMode(0, 3, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxDesc(0xD, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
    GXSetBlendMode(0, 4, 5, 0xF);
    GXSetChanCtrl(0, 0, 1, 1, 0, 0, 2);
    GXSetChanCtrl(2, 0, 1, 1, 0, 0, 2);

    TTextureResourceHAL *pTexture = m_pMaterial->m_pTextures[0];
    GXSetColorUpdate(1);
    if (pTexture != TNULL) {
        pTexture->Bind(0, 3);
        GXSetNumChans(1);
        GXSetTevOp(0, 0);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
        GXSetNumTevStages(1);
        GXSetTevOrder(0, 0, 0, 4);
        GXSetBlendMode(1, 4, 5, 0xF);
    } else {
        GXSetNumChans(1);
        GXSetNumTexGens(1);
        GXSetNumTevStages(1);
        GXSetTevOrder(0, 0xFF, 0xFF, 4);
        GXSetTevOp(0, 4);
    }

    GXBegin(0x98, 0, 3);
    GXWGFifo[0].m_fValue = a_fX1;
    GXWGFifo[0].m_fValue = a_fY1;
    GXWGFifo[0].m_fValue = a_fZ;
    GXWGFifo[0].m_uiValue = uiColour;
    GXWGFifo[0].m_fValue = a_fU1;
    GXWGFifo[0].m_fValue = a_fV1;
    GXWGFifo[0].m_fValue = a_fX2;
    GXWGFifo[0].m_fValue = a_fY2;
    GXWGFifo[0].m_fValue = a_fZ;
    GXWGFifo[0].m_uiValue = uiColour;
    GXWGFifo[0].m_fValue = a_fU2;
    GXWGFifo[0].m_fValue = a_fV2;
    GXWGFifo[0].m_fValue = a_fX3;
    GXWGFifo[0].m_fValue = a_fY3;
    GXWGFifo[0].m_fValue = a_fZ;
    GXWGFifo[0].m_uiValue = uiColour;
    GXWGFifo[0].m_fValue = a_fU3;
    GXWGFifo[0].m_fValue = a_fV3;
    GXSetZMode(1, 3, 0);
}

void ASpriteShader::RenderRectangle(const TVector2 &a_rPos1, const TVector2 &a_rUV1, const TVector2 &a_rPos2,
                                 const TVector2 &a_rUV2, TFLOAT a_fZ)
{
    RenderRectangle(a_rPos1.x, a_rPos1.y, a_rPos2.x, a_rPos2.y, a_fZ, a_rUV1.x, a_rUV1.y, a_rUV2.x, a_rUV2.y);
}

void ASpriteShader::RenderRectangle(const TFLOAT a_fX1, const TFLOAT a_fY1, const TFLOAT a_fX2, const TFLOAT a_fY2,
                                 TFLOAT a_fZ, const TFLOAT a_fU1, const TFLOAT a_fV1, const TFLOAT a_fU2,
                                 const TFLOAT a_fV2)
{
    TGXMatrix oModelView;
    TMatrix44 oTransform;
    TUINT32 uiColour = m_uiColour;
    // The quad is always drawn at depth -10: the original never reads the
    // depth it is given (f5) and loads -10.0f into a saved register here.
    a_fZ = -10.0f;
    TRenderInterface::GetSingleton()->GetCurrentContext();
    oTransform = m_mTransform;
    GXColor oWhite = { 0xFF, 0xFF, 0xFF, 0xFF };
    GXSetChanAmbColor(4, oWhite);
    GXSetChanMatColor(5, oWhite);
    MakeGXMatrix(&oModelView, &oTransform);
    GXLoadPosMtxImm(&oModelView, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxDesc(0xD, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
    GXSetZCompLoc(0);
    GXSetAlphaCompare(6, 0, 1, 0, 0);
    GXSetChanCtrl(0, 0, 1, 1, 0, 0, 2);
    GXSetChanCtrl(2, 0, 1, 1, 0, 0, 2);
    GXSetColorUpdate(1);

    switch (m_pMaterial->m_eBlendMode) {
    case 6:
        GXSetBlendMode(1, 1, 0, 0xF);
        break;
    case 3:
        GXSetBlendMode(1, 4, 1, 0xF);
        break;
    default:
        GXSetBlendMode(1, 4, 5, 0xF);
        break;
    }

    TTextureResourceHAL *pTexture = m_pMaterial->m_pTextures[0];
    if (pTexture != TNULL) {
        pTexture->Bind(0, 3);
        GXSetNumChans(1);
        GXSetTevOp(0, 0);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
        GXSetTevOrder(0, 0, 0, 4);
    } else {
        GXSetNumChans(1);
        GXSetNumTexGens(0);
        GXSetTevOrder(0, 0xFF, 0xFF, 4);
        GXSetTevOp(0, 4);
    }
    GXSetZMode(0, 3, 0);

    GXBegin(0x98, 0, 4);
    GXPosition3f32(a_fX1, a_fY1, a_fZ);
    GXColor1u32(uiColour);
    GXTexCoord2f32(a_fU1, a_fV1);
    GXPosition3f32(a_fX1, a_fY2, a_fZ);
    GXColor1u32(uiColour);
    GXTexCoord2f32(a_fU1, a_fV2);
    GXPosition3f32(a_fX2, a_fY1, a_fZ);
    GXColor1u32(uiColour);
    GXTexCoord2f32(a_fU2, a_fV1);
    GXPosition3f32(a_fX2, a_fY2, a_fZ);
    GXColor1u32(uiColour);
    GXTexCoord2f32(a_fU2, a_fV2);
    GXSetZMode(1, 3, 0);
    GXSetZCompLoc(1);
}

void ASpriteShader::RenderTriStrip(const TVector2 *a_pPositions, const TVector2 *a_pUVs, TINT a_iNumVertices)
{
    TGXMatrix oModelView;
    TMatrix44 oTransform;
    TUINT32 uiColour = m_uiColour;

    TRenderInterface::GetSingleton()->GetCurrentContext();
    oTransform = m_mTransform;
    MakeGXMatrix(&oModelView, &oTransform);
    GXLoadPosMtxImm(&oModelView, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxDesc(0xD, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
    GXSetZCompLoc(0);
    GXSetAlphaCompare(6, 0, 1, 0, 0);
    GXSetChanCtrl(0, 0, 1, 1, 0, 0, 2);
    GXSetChanCtrl(2, 0, 1, 1, 0, 0, 2);

    TINT eBlend = m_pMaterial->m_eBlendMode;
    switch (eBlend) {
    case 6:
        GXSetBlendMode(1, 1, 0, 0xF);
        break;
    case 3:
        GXSetBlendMode(1, 4, 1, 0xF);
        break;
    default:
        GXSetBlendMode(1, 4, 5, 0xF);
        break;
    }

    TTextureResourceHAL *pTexture = m_pMaterial->m_pTextures[0];
    if (pTexture != TNULL) {
        pTexture->Bind(0, 3);
        GXSetNumChans(1);
        GXSetTevOp(0, 0);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
        GXSetTevOrder(0, 0, 0, 4);
    } else {
        GXSetNumChans(1);
        GXSetNumTexGens(0);
        GXSetTevOrder(0, 0xFF, 0xFF, 4);
        GXSetTevOp(0, 4);
    }
    GXSetZMode(0, 3, 0);
    GXBegin(0x98, 0, (TUINT16)a_iNumVertices);

    TFLOAT fZ = -10.0f;
    const TVector2 *pPos = a_pPositions;
    const TVector2 *pUV = a_pUVs;
    for (TINT i = 0; i < a_iNumVertices; i++) {
        GXPosition3f32(pPos->x, pPos->y, fZ);
        GXColor1u32(uiColour);
        GXTexCoord2f32(pUV->x, pUV->y);
        pPos++;
        pUV++;
    }
    GXSetZMode(1, 3, 0);
    GXSetZCompLoc(1);
}

void ASpriteShader::RenderLine(const TVector2 &a_rFrom, const TVector2 &a_rTo, TFLOAT a_fZ)
{
    ASpriteMaterial *pOldMaterial = m_pMaterial;
    SetMaterial(m_pLineMaterial);
    RenderLineImpl(a_rFrom.x, a_rFrom.y, a_rTo.x, a_rTo.y, a_fZ);
    SetMaterial(pOldMaterial);
}

void ASpriteShader::RenderLine(TFLOAT a_fX1, TFLOAT a_fY1, TFLOAT a_fX2, TFLOAT a_fY2, TFLOAT a_fZ)
{
    ASpriteMaterial *pOldMaterial = m_pMaterial;
    SetMaterial(m_pLineMaterial);
    RenderLineImpl(a_fX1, a_fY1, a_fX2, a_fY2, a_fZ);
    SetMaterial(pOldMaterial);
}

void ASpriteShader::RenderOutlineRectangle(const TVector2 &a_rMin, const TVector2 &a_rMax, TFLOAT a_fZ)
{
    ASpriteMaterial *pOldMaterial = m_pMaterial;
    SetMaterial(m_pLineMaterial);
    TFLOAT fMinX = a_rMin.x;
    TFLOAT fMinY = a_rMin.y;
    TFLOAT fMaxX = a_rMax.x;
    TFLOAT fMaxY = a_rMax.y;
    RenderLineImpl(fMinX, fMinY, fMaxX, fMinY, a_fZ);
    RenderLineImpl(fMaxX, fMinY, fMaxX, fMaxY, a_fZ);
    RenderLineImpl(fMaxX, fMaxY, fMinX, fMaxY, a_fZ);
    RenderLineImpl(fMinX, fMaxY, fMinX, fMinY, a_fZ);
    SetMaterial(pOldMaterial);
}

void ASpriteShader::RenderFilledRectangle(const TVector2 &a_rMin, const TVector2 &a_rMax, TFLOAT a_fZ)
{
    ASpriteMaterial *pOldMaterial = m_pMaterial;
    SetMaterial(m_pFillMaterial);
    RenderRectangle(a_rMin, TVector2::VEC_ZERO, a_rMax, TVector2::VEC_ZERO, a_fZ);
    SetMaterial(pOldMaterial);
}

void ASpriteShader::RenderLineImpl(TFLOAT a_fX1, TFLOAT a_fY1, TFLOAT a_fX2, TFLOAT a_fY2, TFLOAT a_fZ)
{
    TGXMatrix oModelView;
    TMatrix44 oTransform;
    TUINT32 uiColour = m_uiColour;

    TRenderInterface::GetSingleton()->GetCurrentContext();
    oTransform = m_mTransform;
    MakeGXMatrix(&oModelView, &oTransform);
    GXLoadPosMtxImm(&oModelView, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetBlendMode(1, 4, 5, 0xF);
    GXSetChanCtrl(0, 0, 1, 1, 0, 0, 2);
    GXSetChanCtrl(2, 0, 1, 1, 0, 0, 2);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    GXSetTevOp(0, 4);
    GXSetZMode(0, 3, 0);
    GXBegin(0xB0, 0, 2);

    GXWGFifo[0].m_fValue = a_fX1;
    GXWGFifo[0].m_fValue = a_fY1;
    GXWGFifo[0].m_fValue = a_fZ;
    GXWGFifo[0].m_uiValue = uiColour;
    GXWGFifo[0].m_fValue = a_fX2;
    GXWGFifo[0].m_fValue = a_fY2;
    GXWGFifo[0].m_fValue = a_fZ;
    GXWGFifo[0].m_uiValue = uiColour;
    GXSetZMode(1, 3, 1);
}

void ASpriteShader::BeginMeshGeneration()
{
    m_iNumIndices = 0;
    m_itCurrentMesh = m_lMeshes.End();
    m_iNumVertices = 0;
}

void ASpriteShader::EndMeshGeneration()
{
    if (m_itCurrentMesh != m_lMeshes.End()) {
        ASpriteMesh *pMesh = GetCurrentMesh();
        pMesh->Unlock((TUINT16)m_iNumVertices, (TUINT16)m_iNumIndices);
        if (pMesh->m_uiNumIndices != 0) {
            pMesh->Validate();
            pMesh->Render();
        }
    }
}

ASpriteMesh *ASpriteShader::GetCurrentMesh()
{
    return m_itCurrentMesh->m_pMesh;
}

ASpriteMaterial::ASpriteMaterial()
    : m_ePrimitiveType(0), m_eBlendMode(0)
{
}

ASpriteMaterial::~ASpriteMaterial()
{
}

void ASpriteMaterial::SetBlendMode(TINT a_eBlendMode)
{
    m_eBlendMode = a_eBlendMode;
}

void ASpriteMaterial::SetPrimitiveType(TINT a_ePrimitiveType)
{
    m_ePrimitiveType = a_ePrimitiveType;
}

ASpriteMesh::ASpriteMesh()
    : m_uiFlags(0), m_uiNumVertices(0), m_uiNumIndices(0), m_pVertexPool(TNULL), m_pIndexPool(TNULL)
{
}

ASpriteMesh::~ASpriteMesh()
{
}

TBOOL ASpriteMesh::Validate()
{
    if (m_State & State_Validated)
        return TTRUE;

    if (m_pVertexPool == TNULL || m_pIndexPool == TNULL)
        return TFALSE;

    m_pVertexPool->Validate();
    m_pIndexPool->Validate();
    m_State |= State_Validated;
    return TTRUE;
}

void ASpriteMesh::Invalidate()
{
    if (m_State & State_Validated)
        m_State &= ~State_Validated;
}

TBOOL ASpriteMesh::Lock(void *a_pLockBuffer)
{
    return TTRUE;
}

void ASpriteMesh::Unlock(TUINT16 a_uiNumVertices, TUINT16 a_uiNumIndices)
{
}

void ASpriteShader::Unk7F04BD98(TINT a_iUnk)
{
    m_uiUnk34 = a_iUnk;
}
