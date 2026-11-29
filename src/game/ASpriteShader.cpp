// Unit 0x7F04A5A8-0x7F04BF88 (was game/Unk7F04A5A8.cpp): the sprite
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


TDEFINE_CLASS_NORUNTIME(ASpriteShader, TShader, 0x10000, 1);
TDEFINE_CLASS_NORUNTIME(ASpriteMaterial, TMaterial, 0x10000, 1);
TDEFINE_CLASS_NORUNTIME(ASpriteMesh, TMesh, 0x10000, 1);

ASpriteShader::ASpriteShader()
    : m_bTransformChanged(TFALSE)
{
    TVector2 vUnk;
    m_itCurrentMesh = TNULL;
    m_oLockBuffer.oVertices.uiNumStreams = 0;
    m_oLockBuffer.oVertices.uiOffset = 0;
    TUINT8 **pStream = m_oLockBuffer.oVertices.apStreams;
    for (TINT i = 0; i < 8; i++)
        *pStream++ = TNULL;
    m_oLockBuffer.oIndices.uiOffset = 0;
    m_oLockBuffer.oIndices.pBuffer = TNULL;
    m_uiMeshFlags = 100;
    m_uiUnk20 = 5;
    m_uiMaxIndices = 0x28;
    m_fUnk18 = 1.0f;
    m_uiFlags = ((m_uiFlags & 0x7FFFFFFF) | 0x70000000) & 0xF3FFFFFF | 0x02000000;
    m_uiUnk28 = 4;
    m_uiColour = 0xFFFFFFFF;
    m_uiUnk34 = 0;
    m_vUnk40 = vUnk;
    m_iNumIndices = 0;
    m_iNumVertices = 0;
    m_pLineMaterial = TNULL;
    m_pFillMaterial = TNULL;
    m_uiMaxVertices = 0x28;
    m_pInitialMeshAllocation = TNULL;
    m_uiUnk14 = 4;
    m_uiUnk1C = 4;
    m_uiUnk24 = 0;
    m_pMaterial = TNULL;
    m_vUnk38 = vUnk;
    m_mTransform = TMatrix44::IDENTITY;
}

ASpriteShader::~ASpriteShader()
{
    m_pLineMaterial->OnDestroy();
    delete m_pLineMaterial;
    m_pFillMaterial->OnDestroy();
    delete m_pFillMaterial;
    TFree(m_pInitialMeshAllocation);

    for (ASpriteMeshNode *pNode = m_lMeshes.Head(); pNode != (ASpriteMeshNode *)&m_lMeshes;) {
        ASpriteMeshNode *pNext = pNode->Next();
        pNode->SetList(TNULL);
        pNode->m_pPrev->m_pNext = pNext;
        pNode->m_pNext->m_pPrev = pNode->m_pPrev;
        pNode->m_pNext = pNode;
        pNode->m_pPrev = pNode;
        m_lMeshes.m_iCount--;
        if (m_lMeshes.m_iCount != 0)
            TFree(pNode);
        pNode = pNext;
    }

    TSingleton<ASpriteShader>::ms_pSingleton = TNULL;
}

TBOOL ASpriteShader::Create()
{
    TBOOL bCreated = TShader::Create();
    if (bCreated) {
        TUINT32 uiStride;
        m_pInitialMeshAllocation = CreateMeshPool(256, &uiStride);
        for (TINT i = 0; i < 256; i++) {
            ASpriteMesh *pMesh = (ASpriteMesh *)((TUINT8 *)m_pInitialMeshAllocation + i * uiStride);
            pMesh->Create(m_uiMeshFlags | 0x4000);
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

void ASpriteShader::Unk7F04AAFC(TFLOAT a_fX1, TFLOAT a_fY1, TFLOAT a_fX2, TFLOAT a_fY2, TFLOAT a_fX3, TFLOAT a_fY3,
                                 TFLOAT a_fZ, TFLOAT a_fU1, TFLOAT a_fV1, TFLOAT a_fU2, TFLOAT a_fV2, TFLOAT a_fU3,
                                 TFLOAT a_fV3)
{
    TUnk30 oModelView;
    TMatrix44 oTransform;
    TUINT32 uiColour = m_uiColour;

    TRenderInterface::GetSingleton()->GetCurrentContext();
    oTransform = m_mTransform;
    Unk7F2BA4B0(&oModelView, &oTransform);
    Unk8003E4B8(&oModelView, 0);
    Unk8003E558(0);
    Unk8003AD0C(0);
    Unk8003E07C(0, 3, 0);
    Unk8003972C();
    Unk80038EA4(9, 1);
    Unk80038EA4(0xB, 1);
    Unk80038EA4(0xD, 1);
    Unk80039764(0, 9, 1, 4, 0);
    Unk80039764(0, 0xB, 1, 5, 0);
    Unk80039764(0, 0xD, 1, 4, 0);
    Unk8003DFD0(0, 4, 5, 0xF);
    Unk8003BEBC(0, 0, 1, 1, 0, 0, 2);
    Unk8003BEBC(2, 0, 1, 1, 0, 0, 2);

    void *pTexture = m_pMaterial->m_pTextures[0];
    Unk8003E024(1);
    if (pTexture != TNULL) {
        Unk7F2B4AC8(pTexture, 0, 3);
        Unk8003BE80(1);
        Unk8003D640(0, 0);
        Unk8003A21C(1);
        Unk80039F9C(0, 1, 4, 0x3C, 0, 0x7D);
        Unk8003DC70(1);
        Unk8003DAD4(0, 0, 0, 4);
        Unk8003DFD0(1, 4, 5, 0xF);
    } else {
        Unk8003BE80(1);
        Unk8003A21C(1);
        Unk8003DC70(1);
        Unk8003DAD4(0, 0xFF, 0xFF, 4);
        Unk8003D640(0, 4);
    }

    Unk8003AAEC(0x98, 0, 3);
    GXFIFO *pFIFO = (GXFIFO *)0xCC000000;
    pFIFO->m_oData.m_fValue = a_fX1;
    pFIFO->m_oData.m_fValue = a_fY1;
    pFIFO->m_oData.m_fValue = a_fZ;
    pFIFO->m_oData.m_uiValue = uiColour;
    pFIFO->m_oData.m_fValue = a_fU1;
    pFIFO->m_oData.m_fValue = a_fV1;
    pFIFO->m_oData.m_fValue = a_fX2;
    pFIFO->m_oData.m_fValue = a_fY2;
    pFIFO->m_oData.m_fValue = a_fZ;
    pFIFO->m_oData.m_uiValue = uiColour;
    pFIFO->m_oData.m_fValue = a_fU2;
    pFIFO->m_oData.m_fValue = a_fV2;
    pFIFO->m_oData.m_fValue = a_fX3;
    pFIFO->m_oData.m_fValue = a_fY3;
    pFIFO->m_oData.m_fValue = a_fZ;
    pFIFO->m_oData.m_uiValue = uiColour;
    pFIFO->m_oData.m_fValue = a_fU3;
    pFIFO->m_oData.m_fValue = a_fV3;
    Unk8003E07C(1, 3, 0);
}

void ASpriteShader::Unk7F04AA80(const TVector2 &a_rPos1, const TVector2 &a_rUV1, const TVector2 &a_rPos2,
                                 const TVector2 &a_rUV2, const TVector2 &a_rPos3, const TVector2 &a_rUV3,
                                 TFLOAT a_fZ)
{
    Unk7F04AAFC(a_rPos1.x, a_rPos1.y, a_rPos2.x, a_rPos2.y, a_rPos3.x, a_rPos3.y, a_fZ, a_rUV1.x, a_rUV1.y, a_rUV2.x,
                a_rUV2.y, a_rUV3.x, a_rUV3.y);
}

void ASpriteShader::Unk7F04AEA0(TFLOAT a_fX1, TFLOAT a_fY1, TFLOAT a_fX2, TFLOAT a_fY2, TFLOAT a_fZ, TFLOAT a_fU1,
                                 TFLOAT a_fV1, TFLOAT a_fU2, TFLOAT a_fV2)
{
    TUnk30 oModelView;
    TMatrix44 oTransform;
    TUINT32 uiShaderColour = m_uiColour;
    TFLOAT fNeg10 = -10.0f;
    TFLOAT fLastUV = a_fV2;
    TFLOAT fY1 = a_fY1, fX2 = a_fX2, fY2 = a_fY2;
    TFLOAT fU1 = a_fU1, fV1 = a_fV1, fU2 = a_fU2;

    TRenderInterface::GetSingleton()->GetCurrentContext();
    oTransform = m_mTransform;
    TUINT32 uiColour = 0xFF000000;
    TUINT8 *pColour = (TUINT8 *)&uiColour;
    pColour[1] = 0xFF;
    pColour[2] = 0xFF;
    pColour[3] = 0xFF;
    TUINT32 uiColourCopy = uiColour;
    Unk7F2BA4B0(&oModelView, &oTransform);
    Unk8003E4B8(&oModelView, 0);
    Unk8003E558(0);
    Unk8003AD0C(0);
    Unk8003972C();
    Unk80038EA4(9, 1);
    Unk80038EA4(0xB, 1);
    Unk80038EA4(0xD, 1);
    Unk80039764(0, 9, 1, 4, 0);
    Unk80039764(0, 0xB, 1, 5, 0);
    Unk80039764(0, 0xD, 1, 4, 0);
    Unk8003E0B0(0);
    Unk8003DA04(6, 0, 1, 0, 0);
    Unk8003BEBC(0, 0, 1, 1, 0, 0, 2);
    Unk8003BEBC(2, 0, 1, 1, 0, 0, 2);
    Unk8003E024(1);

    TINT eBlend = m_pMaterial->m_eBlendMode;
    if (eBlend == 3) {
        Unk8003DFD0(1, 4, 1, 0xF);
    } else if (eBlend == 6) {
        Unk8003DFD0(1, 1, 0, 0xF);
    } else {
        Unk8003DFD0(1, 4, 5, 0xF);
    }

    void *pTexture = m_pMaterial->m_pTextures[0];
    if (pTexture != TNULL) {
        Unk7F2B4AC8(pTexture, 0, 3);
        Unk8003BE80(1);
        Unk8003D640(0, 0);
        Unk8003A21C(1);
        Unk80039F9C(0, 1, 4, 0x3C, 0, 0x7D);
        Unk8003DAD4(0, 0, 0, 4);
    } else {
        Unk8003BE80(1);
        Unk8003A21C(0);
        Unk8003DAD4(0, 0xFF, 0xFF, 4);
        Unk8003D640(0, 4);
    }
    Unk8003E07C(0, 3, 0);
    Unk8003AAEC(0x98, 0, 4);
    Unk8003BCB0(4, &uiColourCopy);
    Unk8003BD98(5, &uiColourCopy);

    GXFIFO *pFIFO = (GXFIFO *)0xCC000000;
    pFIFO->m_oData.m_fValue = a_fX1;
    pFIFO->m_oData.m_fValue = fY1;
    pFIFO->m_oData.m_fValue = fNeg10;
    pFIFO->m_oData.m_uiValue = uiShaderColour;
    pFIFO->m_oData.m_fValue = fU1;
    pFIFO->m_oData.m_fValue = fV1;
    pFIFO->m_oData.m_fValue = a_fX1;
    pFIFO->m_oData.m_fValue = a_fZ;
    pFIFO->m_oData.m_fValue = fNeg10;
    pFIFO->m_oData.m_uiValue = uiShaderColour;
    pFIFO->m_oData.m_fValue = fU1;
    pFIFO->m_oData.m_fValue = fLastUV;
    pFIFO->m_oData.m_fValue = fX2;
    pFIFO->m_oData.m_fValue = fY1;
    pFIFO->m_oData.m_fValue = fNeg10;
    pFIFO->m_oData.m_uiValue = uiShaderColour;
    pFIFO->m_oData.m_fValue = fV1;
    pFIFO->m_oData.m_fValue = fU2;
    pFIFO->m_oData.m_fValue = fX2;
    pFIFO->m_oData.m_fValue = a_fZ;
    pFIFO->m_oData.m_fValue = fNeg10;
    pFIFO->m_oData.m_uiValue = uiShaderColour;
    pFIFO->m_oData.m_fValue = fV1;
    pFIFO->m_oData.m_fValue = fLastUV;
    Unk8003E07C(1, 3, 0);
    Unk8003E0B0(1);
}

void ASpriteShader::Unk7F04AE44(const TVector2 &a_rPos1, const TVector2 &a_rUV1, const TVector2 &a_rPos2,
                                 const TVector2 &a_rUV2, TFLOAT a_fZ)
{
    Unk7F04AEA0(a_rPos1.x, a_rPos1.y, a_rPos2.x, a_rPos2.y, a_fZ, a_rUV1.x, a_rUV1.y, a_rUV2.x, a_rUV2.y);
}

void ASpriteShader::Unk7F04B288(const TVector2 *a_pPositions, const TVector2 *a_pUVs, TINT a_iNumVertices)
{
    TUnk30 oModelView;
    TMatrix44 oTransform;
    TUINT32 uiColour = m_uiColour;

    TRenderInterface::GetSingleton()->GetCurrentContext();
    oTransform = m_mTransform;
    Unk7F2BA4B0(&oModelView, &oTransform);
    Unk8003E4B8(&oModelView, 0);
    Unk8003E558(0);
    Unk8003AD0C(0);
    Unk8003972C();
    Unk80038EA4(9, 1);
    Unk80038EA4(0xB, 1);
    Unk80038EA4(0xD, 1);
    Unk80039764(0, 9, 1, 4, 0);
    Unk80039764(0, 0xB, 1, 5, 0);
    Unk80039764(0, 0xD, 1, 4, 0);
    Unk8003E0B0(0);
    Unk8003DA04(6, 0, 1, 0, 0);
    Unk8003BEBC(0, 0, 1, 1, 0, 0, 2);
    Unk8003BEBC(2, 0, 1, 1, 0, 0, 2);

    TINT eBlend = m_pMaterial->m_eBlendMode;
    if (eBlend == 3) {
        Unk8003DFD0(1, 4, 1, 0xF);
    } else if (eBlend == 6) {
        Unk8003DFD0(1, 1, 0, 0xF);
    } else {
        Unk8003DFD0(1, 4, 5, 0xF);
    }

    void *pTexture = m_pMaterial->m_pTextures[0];
    if (pTexture != TNULL) {
        Unk7F2B4AC8(pTexture, 0, 3);
        Unk8003BE80(1);
        Unk8003D640(0, 0);
        Unk8003A21C(1);
        Unk80039F9C(0, 1, 4, 0x3C, 0, 0x7D);
        Unk8003DAD4(0, 0, 0, 4);
    } else {
        Unk8003BE80(1);
        Unk8003A21C(0);
        Unk8003DAD4(0, 0xFF, 0xFF, 4);
        Unk8003D640(0, 4);
    }
    Unk8003E07C(0, 3, 0);
    Unk8003AAEC(0x98, 0, (TUINT16)a_iNumVertices);

    GXFIFO *pFIFO = (GXFIFO *)0xCC000000;
    const TVector2 *pPos = a_pPositions;
    const TVector2 *pUV = a_pUVs;
    for (TINT i = 0; i < a_iNumVertices; i++) {
        pFIFO->m_oData.m_fValue = pPos->x;
        pFIFO->m_oData.m_fValue = pPos->y;
        pFIFO->m_oData.m_fValue = -10.0f;
        pFIFO->m_oData.m_uiValue = uiColour;
        pFIFO->m_oData.m_fValue = pUV->x;
        pFIFO->m_oData.m_fValue = pUV->y;
        pPos++;
        pUV++;
    }
    Unk8003E07C(1, 3, 0);
    Unk8003E0B0(1);
}

void ASpriteShader::Unk7F04B63C(TFLOAT a_fX1, TFLOAT a_fY1, TFLOAT a_fX2, TFLOAT a_fY2, TFLOAT a_fZ)
{
    ASpriteMaterial *pOldMaterial = m_pMaterial;
    SetMaterial(m_pLineMaterial);
    Unk7F04B8B8(a_fX1, a_fY1, a_fX2, a_fY2, a_fZ);
    SetMaterial(pOldMaterial);
}

void ASpriteShader::Unk7F04B5A8(const TVector2 &a_rFrom, const TVector2 &a_rTo, TFLOAT a_fZ)
{
    ASpriteMaterial *pOldMaterial = m_pMaterial;
    SetMaterial(m_pLineMaterial);
    Unk7F04B8B8(a_rFrom.x, a_rFrom.y, a_rTo.x, a_rTo.y, a_fZ);
    SetMaterial(pOldMaterial);
}

void ASpriteShader::Unk7F04B6F8(const TVector2 &a_rMin, const TVector2 &a_rMax, TFLOAT a_fZ)
{
    const TVector2 *pMin = &a_rMin;
    const TVector2 *pMax = &a_rMax;
    TFLOAT fMinY = pMin->y, fMinX = pMin->x;
    TFLOAT fMaxY = pMax->y, fMaxX = pMax->x;
    ASpriteMaterial *pOldMaterial = m_pMaterial;
    SetMaterial(m_pLineMaterial);
    Unk7F04B8B8(fMinX, fMinY, fMaxX, fMinY, a_fZ);
    Unk7F04B8B8(fMaxX, fMinY, fMaxX, fMaxY, a_fZ);
    Unk7F04B8B8(fMaxX, fMaxY, fMinX, fMaxY, a_fZ);
    Unk7F04B8B8(fMinX, fMaxY, fMinX, fMinY, a_fZ);
    SetMaterial(pOldMaterial);
}

void ASpriteShader::Unk7F04B810(const TVector2 &a_rMin, const TVector2 &a_rMax, TFLOAT a_fZ)
{
    ASpriteMaterial *pOldMaterial = m_pMaterial;
    SetMaterial(m_pFillMaterial);
    Unk7F04AE44(a_rMin, TVector2::VEC_ZERO, a_rMax, TVector2::VEC_ZERO, a_fZ);
    SetMaterial(pOldMaterial);
}

void ASpriteShader::Unk7F04B8B8(TFLOAT a_fX1, TFLOAT a_fY1, TFLOAT a_fX2, TFLOAT a_fY2, TFLOAT a_fZ)
{
    TUnk30 oModelView;
    TMatrix44 oTransform;
    TUINT32 uiColour = m_uiColour;

    TRenderInterface::GetSingleton()->GetCurrentContext();
    oTransform = m_mTransform;
    Unk7F2BA4B0(&oModelView, &oTransform);
    Unk8003E4B8(&oModelView, 0);
    Unk8003E558(0);
    Unk8003AD0C(0);
    Unk8003972C();
    Unk80038EA4(9, 1);
    Unk80038EA4(0xB, 1);
    Unk80039764(0, 9, 1, 4, 0);
    Unk80039764(0, 0xB, 1, 5, 0);
    Unk8003DFD0(1, 4, 5, 0xF);
    Unk8003BEBC(0, 0, 1, 1, 0, 0, 2);
    Unk8003BEBC(2, 0, 1, 1, 0, 0, 2);
    Unk8003BE80(1);
    Unk8003A21C(0);
    Unk8003DC70(1);
    Unk8003DAD4(0, 0xFF, 0xFF, 4);
    Unk8003D640(0, 4);
    Unk8003E07C(0, 3, 0);
    Unk8003AAEC(0xB0, 0, 2);

    GXFIFO *pFIFO = (GXFIFO *)0xCC000000;
    pFIFO->m_oData.m_fValue = a_fX1;
    pFIFO->m_oData.m_fValue = a_fY1;
    pFIFO->m_oData.m_fValue = a_fZ;
    pFIFO->m_oData.m_uiValue = uiColour;
    pFIFO->m_oData.m_fValue = a_fX2;
    pFIFO->m_oData.m_fValue = a_fY2;
    pFIFO->m_oData.m_fValue = a_fZ;
    pFIFO->m_oData.m_uiValue = uiColour;
    Unk8003E07C(1, 3, 1);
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
        ASpriteMesh *pMesh = Unk7F04BBB0();
        pMesh->Unlock((TUINT16)m_iNumVertices, (TUINT16)m_iNumIndices);
        if (pMesh->m_uiNumIndices != 0) {
            pMesh->Validate();
            pMesh->Render();
        }
    }
}

ASpriteMesh *ASpriteShader::Unk7F04BBB0()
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
    : m_iUnk10(0), m_uiNumVertices(0), m_uiNumIndices(0), m_pVertexPool(TNULL), m_pIndexPool(TNULL)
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
