// Unit 0x7F04F9F8-0x7F0511F0 (was game/AFXShaderHAL.cpp): the GameCube HAL
// effects shader, its material and its mesh (include/game/AFXShaderHAL.h).
#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "toshi/TMatrix44.h"
#include "toshi/TRenderInterface.h"
#include "dolphin/gx.h"
#include "dolphin/mtx.h"
#include "game/AFXShaderHAL.h"
#include "toshi/TRenderPacket.h"
#include "toshi/TSkeleton.h"
#include "toshi/TMaterial.h"
#include "game/ADisplayListNode.h"
#include "game/AFXMeshData.h"
#include "toshi/TTextureResourceHAL.h"
#include "game/AFXMaterial.h"
#include "game/AFXMesh.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AApplication.h"

static TMatrix44 s_mWorldView = TMatrix44::IDENTITY;

static TGXMatrix s_aFXMatrices[0x500];

static TGXMatrix s_aFXNormalMatrices[0x500];

extern TINT g_iFXFogEnabled;


extern TFLOAT g_fMinAlphaFX;

TDEFINE_CLASS(AFXShaderHAL, AFXShader, 0x10000, 16);

TDEFINE_CLASS(AFXMaterialHAL, AFXMaterial, 0x10000, 4);

TDEFINE_CLASS(AFXMeshHAL, AFXMesh, 0x10000, 4);

AFXShaderHAL::AFXShaderHAL()
{
}

AFXShaderHAL::~AFXShaderHAL()
{
}

TBOOL AFXShaderHAL::Create()
{
    m_oOpaqueOrderTable.Create(this, -0x172);
    m_oAlphaOrderTable.Create(this, 0x5DC);
    m_oLateOrderTable.Create(this, 0x898);
    m_iUnk70 = 0;
    Validate();
    TShader::Create();
    m_pDefaultMaterial = CreateMaterial("no_mat");
    m_pDefaultMaterial->Create(AFXMaterial::BLENDMODE_DEFAULT);
    return TTRUE;
}

void AFXShaderHAL::OnDestroy()
{
    TShader::OnDestroy();
}

AFXMesh *AFXShaderHAL::CreateMesh(const TCHAR *a_szName)
{
    AFXMeshHAL *pMesh = new AFXMeshHAL();
    pMesh->m_pOwnerShader = this;
    return pMesh;
}

AFXMaterial *AFXShaderHAL::CreateMaterial(const TCHAR *a_szName)
{
    AFXMaterialHAL *pMaterial = new AFXMaterialHAL();
    pMaterial->m_pShader = this;
    return pMaterial;
}

void AFXShaderHAL::Flush()
{
    TRenderInterface::ms_pSingleton->GetCurrentContext();
    GXSetZMode(1, 3, 1);
    GXSetBlendMode(1, 4, 5, 0xF);
    GXDrawDone();
    GXInvalidateVtxCache();
    m_oOpaqueOrderTable.Render();
    m_oAlphaOrderTable.Render();
    GXSetZCompLoc(1);
}

void AFXShaderHAL::StartFlush()
{
    GXSetColorUpdate(1);
    GXSetDstAlpha(1, 0);
    GXSetAlphaCompare(6, 0x80, 1, 0, 0);
    GXSetZMode(1, 3, 1);
    GXSetBlendMode(1, 4, 5, 0xF);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevOrder(1, 1, 1, 4);
    GXSetTevOrder(2, 2, 2, 4);
    if (g_iFXFogEnabled) {
        TRenderContext *pContext = TRenderInterface::GetSingleton()->GetCurrentContext();
        TFLOAT fOne = 1.0f;
        TVector4 oFogColour = pContext->m_FogColor;
        TFLOAT fStart = pContext->m_fFogDistanceStart;
        TFLOAT fEnd = pContext->m_fFogDistanceEnd;
        TFLOAT fFar = ARenderer::ms_pSingleton->m_fFogEnd;
        GXColor oColour = { (TUINT8)(oFogColour.x * 255.0f), (TUINT8)(oFogColour.y * 255.0f),
                            (TUINT8)(oFogColour.z * 255.0f), 0xFF };
        GXSetFog(2, fStart, fEnd, fOne, fFar, oColour);
        GXSetFogRangeAdj(0, 0, 0);
    }
}

void AFXShaderHAL::EndFlush()
{
    GXColor oColour = { 0, 0, 0, 0 };
    GXSetFog(0, 0.0f, 1.0f, 0.1f, 1.0f, oColour);
    GXSetColorUpdate(1);
    GXSetZMode(1, 3, 1);
    GXSetZCompLoc(1);
}

AFXMaterialHAL::AFXMaterialHAL()
    : m_pOrderTable(TNULL)
{
    m_iUVMode = 0;
    m_fFade = 0.0f;
    for (TINT i = 0; i < 5; i++) {
        m_aUVOffsets[i].Set(0.0f, 0.0f);
        m_aUVWrap[i] = 0;
    }
}

TBOOL AFXMaterialHAL::Create(AFXMaterial::BLENDMODE a_eBlendMode)
{
    SetBlendMode(a_eBlendMode);
    SetBlendMode(a_eBlendMode);
    return TMaterial::Create();
}

void AFXMaterialHAL::OnDestroy()
{
    SetOrderTable(TNULL, 0);
    TMaterial::OnDestroy();
}

void AFXMaterialHAL::SetOrderTable(void *a_pUnk, TINT /*a_iUnk*/)
{
    if (a_pUnk != m_pOrderTable) {
        if (m_pOrderTable != TNULL) {
            ((TOrderTable *)m_pOrderTable)->DeregisterMaterial(m_pRegMaterial);
        }
        if (a_pUnk != TNULL) {
            ((TOrderTable *)a_pUnk)->RegisterMaterial(this);
        }
        m_pOrderTable = a_pUnk;
    }
}

// Puts the material in the shader's order table for its blend mode.
void AFXMaterialHAL::SetBlendMode(AFXMaterial::BLENDMODE a_eBlendMode)
{
    switch (a_eBlendMode) {
    case 0:
        SetOrderTable(&static_cast<AFXShaderHAL *>(AFXShader::GetSingleton())->m_oOpaqueOrderTable, 0);
        break;
    case 1:
        SetOrderTable(&static_cast<AFXShaderHAL *>(AFXShader::GetSingleton())->m_oAlphaOrderTable, 0);
        break;
    case 2:
        SetOrderTable(&static_cast<AFXShaderHAL *>(AFXShader::GetSingleton())->m_oLateOrderTable, 0);
        break;
    case 3:
        SetOrderTable(&static_cast<AFXShaderHAL *>(AFXShader::GetSingleton())->m_oAlphaOrderTable, 0);
        break;
    case 4:
        SetOrderTable(&static_cast<AFXShaderHAL *>(AFXShader::GetSingleton())->m_oAlphaOrderTable, 0);
        break;
    case 5:
        SetOrderTable(&static_cast<AFXShaderHAL *>(AFXShader::GetSingleton())->m_oAlphaOrderTable, 0);
        break;
    }
    AFXMaterial::SetBlendMode(a_eBlendMode);
}

void AFXMaterialHAL::SetUVMode(TINT a_iUVMode)
{
    m_iUVMode = a_iUVMode;
}

void AFXMaterialHAL::SetUVOffset(TFLOAT a_fUnk0, TINT a_iIndex, TFLOAT a_fUnk1)
{
    m_aUVOffsets[a_iIndex].x = a_fUnk0;
    m_aUVOffsets[a_iIndex].y = a_fUnk1;
}

void AFXMaterialHAL::SetUVWrap(TINT a_iIndex, TINT a_iUVWrap)
{
    m_aUVWrap[a_iIndex] = a_iUVWrap;
}

void AFXMaterialHAL::PreRender()
{
    TTextureResourceHAL *pTexture1 = m_pTextures[1];
    TTextureResourceHAL *pTexture = m_pTextures[0];

    if (pTexture1 == TNULL && m_fFade <= 0.0f) {
        GXSetTevOp(0, 0);
        pTexture->Bind(0, 0);
    } else {
        TINT iFade = (TINT)(m_fFade * 255.0f);
        GXColor oFade = { (TUINT8)iFade, (TUINT8)iFade, (TUINT8)iFade, (TUINT8)iFade };
        GXSetTevColor(1, oFade);
        pTexture->Bind(0, 0);
        pTexture1->Bind(1, 0);
        GXSetTevOp(0, 0);
        GXSetTevOp(1, 0);
        GXSetTevOp(2, 0);
        GXSetNumTevStages(3);
        GXSetTevColorIn(0, 0xF, 0xF, 0xF, 8);
        GXSetTevColorOp(0, 0, 0, 0, 1, 0);
        GXSetTevColorIn(1, 0, 8, 2, 0xF);
        GXSetTevColorOp(1, 0, 0, 0, 1, 0);
        GXSetTevColorIn(2, 0xF, 0, 0xA, 0xF);
        GXSetTevColorOp(2, 0, 0, 0, 1, 0);
        GXSetTevAlphaIn(0, 7, 7, 7, 4);
        GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
        GXSetTevAlphaIn(1, 0, 4, 1, 7);
        GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
        GXSetTevAlphaIn(2, 7, 0, 5, 7);
        GXSetTevAlphaOp(2, 0, 0, 0, 1, 0);
    }

    GXSetNumChans(1);
    switch (m_iUVMode) {
    case 0:
        GXSetChanCtrl(0, 0, 0, 1, 1, 0, 2);
        GXSetChanCtrl(2, 1, 0, 1, 1, 2, 2);
        break;
    case 1:
        GXSetChanCtrl(0, 1, 0, 0, 1, 2, 2);
        GXSetChanCtrl(2, 1, 0, 0, 1, 2, 2);
        break;
    case 2:
        break;
    }

    TBOOL bAlpha = TTRUE;
    if (!(m_Flags & 8))
        bAlpha = TFALSE;
    if (bAlpha) {
        GXSetChanCtrl(0, 0, 1, 1, 1, 0, 2);
        GXSetChanCtrl(2, 0, 1, 1, 1, 0, 2);
    }

    if (m_aUVWrap[0] == 0) {
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    } else {
        TFLOAT afMatrix[3][4];
        // DEADLOCAL: 48 bytes of the original's frame that no instruction
        // touches; the function matches only with an unused local here. Its
        // type and name are guesses.
        TVector4 vUnused1;
        TVector4 vUnused2;
        TVector4 vUnused3;
        PSMTXTrans(&afMatrix[0][0], m_aUVOffsets[0].x, m_aUVOffsets[0].y, 0.0f);
        GXLoadTexMtxImm(&afMatrix[0][0], 0x1E, 1);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
    }

    if (m_iFXFlag != 0)
        GXSetCullMode(1);
    else
        GXSetCullMode(0);
    GXSetTevOrder(0, 0, 0, 4);

    switch (m_eBlendMode) {
    case 0:
        if (pTexture != TNULL) {
            if (pTexture->GetGXFormat() == 5 || pTexture->GetGXFormat() == 6 || pTexture->GetGXFormat() == 14 ||
                ((pTexture->GetGXFormat() == 8 || pTexture->GetGXFormat() == 9) && (pTexture->GetGXTlutFormat() == 2 || pTexture->GetGXTlutFormat() == 0))) {
                GXSetZCompLoc(0);
                GXSetCullMode(0);
                GXSetAlphaCompare(6, 0x80, 1, 0, 0);
                GXSetZMode(1, 3, 1);
                return;
            }
        }
        GXSetZCompLoc(1);
        return;
    case 4:
        GXSetZCompLoc(0);
        GXSetAlphaCompare(6, 1, 1, 0, 0);
        GXSetZMode(1, 3, 0);
        GXSetBlendMode(1, 4, 1, 0xF);
        return;
    case 1:
        GXSetZCompLoc(0);
        GXSetAlphaCompare(6, 1, 1, 0, 0);
        GXSetZMode(1, 3, 0);
        GXSetBlendMode(1, 4, 5, 0xF);
        return;
    case 2:
        GXSetZCompLoc(0);
        GXSetAlphaCompare(6, 1, 1, 0, 0);
        GXSetZMode(1, 3, 0);
        GXSetBlendMode(1, 4, 5, 0xF);
        return;
    case 3:
        GXSetZCompLoc(0);
        GXSetAlphaCompare(6, 0x80, 1, 0, 0);
        GXSetZMode(1, 3, 0);
        return;
    case 5:
        GXSetZCompLoc(0);
        GXSetAlphaCompare(6, 0x80, 1, 0, 0);
        GXSetZMode(1, 3, 0);
        return;
    default:
        GXSetZCompLoc(0);
        GXSetAlphaCompare(6, 0x80, 1, 0, 0);
        return;
    }
}

void AFXMaterialHAL::PostRender()
{
}

void LoadMatrices(ADisplayListNode *p)
{
    for (TINT i = 0; i <= 9 && p->m_aUnkC[i] != 0xFF; i++) {
        TUINT8 b = p->m_aUnkC[i];
        GXLoadPosMtxImm(&s_aFXMatrices[b], i * 3);
        GXLoadNrmMtxImm(&s_aFXNormalMatrices[b], i * 3);
    }
    GXCallDisplayList(p->m_pDisplayList, p->m_uiDisplayListSize);
}

AFXMeshHAL::AFXMeshHAL()
{
    m_pMeshData = TNULL;
}

TBOOL AFXMeshHAL::Render()
{
    TRenderInterface *pRenderer = TRenderInterface::GetSingleton();
    TRenderContext *pContext = pRenderer->GetCurrentContext();
    if (g_fMinAlphaFX >= pContext->m_fAlphaBlend)
        return TTRUE;

    TRegMaterial *pReg = (TRegMaterial *)m_pMaterial->m_pRegMaterial;
    TRenderPacket *pPacket = pReg->AddRenderPacket(this);
    pPacket->SetModelViewMatrix(pContext->m_oModelViewMatrix);
    pPacket->m_uiSkeletonInstance = (TUINT32)pContext->m_pCurrentSkeletonInstance;
    pPacket->SetAmbientColour(pContext->m_AmbientColor.AsVector3());
    pPacket->SetLightColour(pRenderer->m_LightColour.AsBasisVector3(BASISVECTOR_RIGHT));
    pPacket->SetLightDirection(pRenderer->m_LightDirection.AsBasisVector3(BASISVECTOR_RIGHT));
    pPacket->SetAlpha(pContext->m_fAlphaBlend);
    s_mWorldView = pContext->m_oWorldViewMatrix;
    return TTRUE;
}

void AFXShaderHAL::Render(void *a_pRenderPacket)
{
    TRenderPacket *pPacket = (TRenderPacket *)a_pRenderPacket;
    GXFlush();
    GXInvalidateVtxCache();

    TBOOL bAlpha = TTRUE;
    AFXMeshHAL *pMesh = (AFXMeshHAL *)pPacket->m_pMesh;
    if (!(pPacket->m_pMaterial->m_Flags & 8))
        bAlpha = TFALSE;
    if (bAlpha)
        GXSetDstAlpha(1, pPacket->m_ucAlpha);
    else
        GXSetDstAlpha(1, 0);

    // A local static, not a literal: its .rodata word comes before the
    // 255.0f below, and its address is loaded here, ahead of the first call.
    static const TFLOAT s_fDistance = 1000000.0f;
    GXColor oWhite = { 0xFF, 0xFF, 0xFF, pPacket->m_ucAlpha };
    GXSetChanMatColor(4, oWhite);

    const TVector3 &rAmbient = pPacket->m_oAmbientColour;
    GXColor oAmbient = { (TUINT8)(rAmbient.x * 255.0f), (TUINT8)(rAmbient.y * 255.0f),
                         (TUINT8)(rAmbient.z * 255.0f), pPacket->m_ucAlpha };
    const TVector3 &rLight = pPacket->m_oLightColour;
    GXColor oLight = { (TUINT8)(rLight.x * 255.0f), (TUINT8)(rLight.y * 255.0f),
                       (TUINT8)(rLight.z * 255.0f), pPacket->m_ucAlpha };

    // The light object's stack space is reused for each bone's inverse
    // matrix below.
    union {
        GXLightObj oLight;
        TGXMatrix oInverse;
    } oScratch;
    TVector3 vViewDir;
    // The original fills this vector and never reads it (the rotation below
    // takes the packet's direction itself); the stores are still there.
    TVector3 vDir(0.47f, 0.74f, 0.47f);
    vDir = pPacket->m_oLightDirection;
    TMatrix44::RotateVector(vViewDir, s_mWorldView, pPacket->m_oLightDirection);
    vViewDir.x = vViewDir.x * s_fDistance;
    vViewDir.y = -(vViewDir.y * s_fDistance);
    vViewDir.z = -(vViewDir.z * s_fDistance);

    GXInitLightPos(&oScratch.oLight, vViewDir.x, vViewDir.y, vViewDir.z);
    GXInitLightColor(&oScratch.oLight, oLight);
    GXLoadLightObjImm(&oScratch.oLight, 1);
    GXSetChanAmbColor(0, oAmbient);
    GXSetChanAmbColor(2, oWhite);
    GXSetChanMatColor(4, oWhite);

    AFXMeshData *pData = (AFXMeshData *)pMesh->m_pMeshData;
    GXClearVtxDesc();
    GXSetVtxDesc(0, 1);
    GXSetVtxDesc(9, pData->m_iPositionStride);
    GXSetVtxDesc(0xA, pData->m_iColourStride);
    GXSetVtxDesc(0xB, pData->m_iNormalStride);
    GXSetVtxDesc(0xD, pData->m_iUVStride);
    GXSetVtxAttrFmt(0, 9, 1, 3, pData->m_iPositionFraction);
    GXSetVtxAttrFmt(0, 0xA, 0, 1, 6);
    GXSetVtxAttrFmt(0, 0xB, 1, 3, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 3, 8);
    GXSetArray(9, (const void *)pData->m_iPositions, 6);
    GXSetArray(0xA, (const void *)pData->m_iColours, 3);
    GXSetArray(0xB, (const void *)pData->m_iNormals, 2);
    GXSetArray(0xD, (const void *)pData->m_iUVs, 4);

    const TMatrix44 &rModelView = pPacket->m_oModelViewMatrix;
    TSkeletonInstance *pSkeleton = (TSkeletonInstance *)pPacket->m_uiSkeletonInstance;
    TINT iNumBones = pSkeleton->m_pSkeleton->m_iBoneCount;
    for (TINT i = 0; i < iNumBones; i++) {
        TMatrix44 oMatrix;
        oMatrix.Multiply(rModelView, pSkeleton->m_pBones[i].m_Transform);
        MakeGXMatrix(&s_aFXMatrices[i], &oMatrix);
        PSMTXInverse(&s_aFXMatrices[i], &oScratch.oInverse);
        for (TINT j = 0; j < 3; j++)
            for (TINT k = 0; k < 3; k++)
                s_aFXNormalMatrices[i].m_af[j][k] = oScratch.oInverse.m_af[k][j];
    }

    DCStoreRange(s_aFXMatrices, iNumBones * 0x30);
    DCStoreRange(s_aFXNormalMatrices, iNumBones * 0x30);
    for (TINT i = 0; i < pData->m_iCount; i++)
        LoadMatrices(&pData->m_pNodes[i]);
}

TBOOL AFXMeshHAL::Create(void *a_pMeshData)
{
    Validate();
    m_pMeshData = a_pMeshData;
    TINT i = 0;
    TINT count = ((AFXMeshData *)m_pMeshData)->m_iCount;
    if (i < count) {
        do {
            AFXMeshData *pData = (AFXMeshData *)m_pMeshData;
            ADisplayListNode *pNode = &pData->m_pNodes[i];
            DCFlushRange(pNode->m_pDisplayList, pNode->m_uiDisplayListSize);
            i++;
        } while (i < ((AFXMeshData *)m_pMeshData)->m_iCount);
    }
    m_State |= 1;
    return TTRUE;
}

void AFXMeshHAL::OnDestroy()
{
    AFXMesh::OnDestroy();
}
