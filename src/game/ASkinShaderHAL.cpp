// Unit 0x7F0489D4-0x7F04A5A8 (was game/ASkinShaderHAL.cpp): the GameCube
// skin shader, material and mesh (include/game/ASkinShaderHAL.h,
// ASkinMaterialHAL.h and ASkinMeshHAL.h).
#include <new>
#include "toshi/TTextureFactory.h"
#include "dolphin/gx.h"
#include "game/AApplication.h"
#include "toshi/TTextureResourceHAL.h"
#include "toshi/TRenderPacket.h"
#include "game/ASkinShaderHAL.h"
#include "game/ASkinMaterialHAL.h"
#include "game/ASkinMeshHAL.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TRenderContext.h"
#include "game/ASkinMeshData.h"
#include "game/AGUITextureFactory.h"
#include "toshi/TSkeleton.h"
#include "toshi/TRenderGCInterface.h"
#include "dolphin/mtx.h"

// The 0.2f the skin mesh's Render tests is a shared writable global in
// .sdata (sda21), not a literal: .rodata would give a lis/lfs pair.
TFLOAT g_fTwoPassAlphaSkin = 0.2f;

TMatrix44 s_oSkinMatrix = TMatrix44::IDENTITY;

// The skin render's light distance and two light colours: shared writable
// globals in .sdata (sda21 loads), not literals.
TFLOAT s_fLightDistance = 1000000.0f;
GXColor s_oLight1Colour = { 255, 0, 0, 0 };
GXColor s_oLight0Colour = { 0, 255, 0, 0 };

TDEFINE_CLASS(ASkinShaderHAL, ASkinShader, 0x10000, 16);

TDEFINE_CLASS(ASkinMaterialHAL, ASkinMaterial, 0x10000, 4);

TDEFINE_CLASS(ASkinMeshHAL, ASkinMesh, 0x10000, 4);

// The bones' matrices of the mesh being drawn, and those for its normals.
TGXMatrix s_aSkinMatrices[0xFF];
TGXMatrix s_aSkinEndMatrices[0xFF];

ASkinShaderHAL::ASkinShaderHAL()
{
}

ASkinShaderHAL::~ASkinShaderHAL()
{
}

TBOOL ASkinShaderHAL::Create()
{
    TOrderTable *pTables = &m_oTable0;
    pTables[0].Create(this, -400);
    pTables[1].Create(this, 1000);
    pTables[2].Create(this, 1010);
    pTables[3].Create(this, -390);
    pTables[4].Create(this, 2500);
    m_iUnk98 = 0;
    Validate();
    TShader::Create();
    m_pDefaultMaterial = CreateMaterial("no_mat");
    m_pDefaultMaterial->Create(ASkinMaterialHAL::BLENDMODE_DEFAULT);
    return TTRUE;
}

void ASkinShaderHAL::OnDestroy()
{
    TShader::OnDestroy();
}

ASkinMesh *ASkinShaderHAL::CreateMesh(const TCHAR *a_szName)
{
    ASkinMeshHAL *pMesh = new ASkinMeshHAL();
    pMesh->m_pOwnerShader = this;
    return pMesh;
}

ASkinMaterial *ASkinShaderHAL::CreateMaterial(const TCHAR *a_szName)
{
    ASkinMaterialHAL *pMaterial = new ASkinMaterialHAL();
    pMaterial->m_pShader = this;
    return pMaterial;
}

void ASkinShaderHAL::Flush()
{
    TRenderInterface::GetSingleton()->GetCurrentContext();
    GXSetZMode(1, 3, 1);
    GXSetBlendMode(1, 4, 5, 0xF);
    (&m_oTable0)[0].Render();
    (&m_oTable0)[3].Render();
    (&m_oTable0)[1].Render();
    GXSetZCompLoc(1);
}

void ASkinShaderHAL::StartFlush()
{
    GXSetDstAlpha(1, 0);
    GXSetZMode(1, 3, 1);
    GXSetBlendMode(1, 4, 5, 0xF);

    TRenderContext *pContext = TRenderInterface::GetSingleton()->GetCurrentContext();
    TVector4 oFog = pContext->m_FogColor;
    TFLOAT fStart = pContext->m_fFogDistanceStart;
    TFLOAT fEnd = pContext->m_fFogDistanceEnd;
    TFLOAT fNear = 1.0f;
    TFLOAT fFar = ARenderer::ms_pSingleton->m_fFogEnd;
    GXColor colour = { 0, 0, 0, 0 };
    colour.r = (TUINT8)(TINT)(oFog.x * 255.0f);
    colour.g = (TUINT8)(TINT)(oFog.y * 255.0f);
    colour.b = (TUINT8)(TINT)(oFog.z * 255.0f);
    colour.a = 0xFF;
    GXSetFog(2, fStart, fEnd, fNear, fFar, colour);
    GXSetFogRangeAdj(0, 0, 0);
}

void ASkinShaderHAL::EndFlush()
{
    GXColor oColour = { 0, 0, 0, 0 };
    GXSetFog(0, 0.0f, 1.0f, 0.1f, 1.0f, oColour);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevOrder(1, 1, 1, 4);
    GXSetTevOrder(2, 2, 2, 4);
    GXSetColorUpdate(1);
    GXSetZMode(1, 3, 1);
    GXSetZCompLoc(1);
}

ASkinMaterialHAL::ASkinMaterialHAL()
    : m_pOrderTable(TNULL), m_iMultiTexture(0)
{
}

TBOOL ASkinMaterialHAL::Create(BLENDMODE a_eBlendMode)
{
    SetBlendMode(a_eBlendMode);
    return ASkinMaterial::Create(a_eBlendMode);
}

void ASkinMaterialHAL::OnDestroy()
{
    SetOrderTable(TNULL, 0);
    TMaterial::OnDestroy();
}

void ASkinMaterialHAL::SetOrderTable(TOrderTable *a_pOrderTable, TINT)
{
    TOrderTable *pOld = m_pOrderTable;
    if (a_pOrderTable != pOld) {
        if (pOld)
            pOld->DeregisterMaterial(m_pRegMaterial);
        if (a_pOrderTable)
            a_pOrderTable->RegisterMaterial(this);
        m_pOrderTable = a_pOrderTable;
    }
}

void ASkinMaterialHAL::SetBlendMode(BLENDMODE a_eBlendMode)
{
    if (m_eBlendMode == 2)
        return;

    switch (a_eBlendMode) {
    case 0:
        SetOrderTable(&static_cast<ASkinShaderHAL *>(ASkinShader::ms_pSingleton)->m_oTable0, 0);
        break;
    case 1:
        SetOrderTable(&static_cast<ASkinShaderHAL *>(ASkinShader::ms_pSingleton)->m_oTable1, 0);
        break;
    case 3:
        SetOrderTable(&static_cast<ASkinShaderHAL *>(ASkinShader::ms_pSingleton)->m_oTable2, 0);
        break;
    case 2:
        SetOrderTable(&static_cast<ASkinShaderHAL *>(ASkinShader::ms_pSingleton)->m_oTable4, 0);
        break;
    case 4:
        SetOrderTable(&static_cast<ASkinShaderHAL *>(ASkinShader::ms_pSingleton)->m_oTable1, 0);
        break;
    case 5:
        SetOrderTable(&static_cast<ASkinShaderHAL *>(ASkinShader::ms_pSingleton)->m_oTable1, 0);
        break;
    case 6:
        SetOrderTable(&static_cast<ASkinShaderHAL *>(ASkinShader::ms_pSingleton)->m_oTable1, 0);
        break;
    case 7:
        SetOrderTable(&static_cast<ASkinShaderHAL *>(ASkinShader::ms_pSingleton)->m_oTable1, 0);
        break;
    case 8:
        SetOrderTable(&static_cast<ASkinShaderHAL *>(ASkinShader::ms_pSingleton)->m_oTable1, 0);
        break;
    case 9:
        SetOrderTable(&static_cast<ASkinShaderHAL *>(ASkinShader::ms_pSingleton)->m_oTable3, 0);
        break;
    }
    ASkinMaterial::SetBlendMode(a_eBlendMode);
}

void ASkinMaterialHAL::PreRender()
{
    TBOOL bLit = TFALSE;
    TBOOL bLight0 = TFALSE;
    TINT iNumStages = 1;
    TTextureResourceHAL **ppTextures = m_pTextures;
    TTextureResourceHAL *pLight0 = ppTextures[1];
    TTextureResourceHAL *pLight1 = ppTextures[2];

    if (m_iMultiTexture != 0) {
        if (pLight0 != TNULL) {
            pLight0->SetWrap(0, 0);
            bLight0 = TTRUE;
            bLit = TTRUE;
            pLight0->Bind(1, 3);
            iNumStages = 2;
        }
        if (pLight1 != TNULL) {
            pLight1->SetWrap(0, 0);
            if (pLight0 != TNULL)
                pLight1->Bind(2, 3);
            else
                pLight1->Bind(1, 3);
            bLit = TTRUE;
            iNumStages++;
        }
    }

    TTextureResourceHAL *pTexture = m_pTextures[0];
    if (pTexture != TNULL) {
        GXSetNumTevStages(1);
        GXSetTevOrder(0, 0, 0, 4);
        GXSetTevOp(0, 0);
        pTexture->Bind(0, 0);
        if (bLit) {
            GXSetNumTexGens(2);
            GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
            GXSetTexCoordGen2(1, 0xA, 0x13, 0x3C, 0, 0x7D);
            GXSetNumTevStages((TUINT8)iNumStages);
            GXSetTevOp(0, 3);
            GXSetTevOp(1, 3);
            GXSetTevOp(2, 3);
            GXSetTevOrder(0, 0, 0, 0xFF);
            GXSetTevOrder(1, 1, 1, 0xFF);
            GXSetTevOrder(2, 1, 2, 0xFF);
        }
        else {
            GXSetNumTexGens(1);
            GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
        }
    }
    else {
        pTexture = TTextureFactoryHAL::ms_pSingleton->m_pDefaultTexture;
    }

    if (bLit) {
        GXSetTevColorIn(0, 0xF, 0xF, 0xF, 8);
        GXSetTevColorOp(0, 0, 0, 0, 1, 0);
        GXSetTevAlphaIn(0, 7, 7, 7, 1);
        GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
        if (bLight0) {
            GXSetTevColorIn(1, 0xF, 8, 0xC, 0);
            GXSetTevColorOp(1, 1, 0, 0, 1, 0);
            GXSetTevAlphaIn(1, 7, 7, 7, 1);
            GXSetTevColorIn(2, 0xF, 8, 0xC, 0);
            GXSetTevColorOp(2, 0, 0, 0, 1, 0);
            GXSetTevAlphaIn(2, 7, 7, 7, 1);
            GXSetTevAlphaOp(2, 0, 0, 0, 1, 0);
        }
        else {
            GXSetTevColorIn(1, 0xF, 8, 0xC, 0);
            GXSetTevColorOp(1, 0, 0, 0, 1, 0);
            GXSetTevAlphaIn(1, 7, 7, 7, 6);
            GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
        }
    }

    if (bLit) {
        GXSetNumChans(1);
        GXSetChanCtrl(0, 1, 0, 0, 3, 2, 2);
        GXSetChanCtrl(2, 0, 0, 0, 2, 2, 2);
        GXSetChanCtrl(1, 0, 0, 0, 0, 2, 2);
        GXSetChanCtrl(3, 0, 0, 0, 0, 2, 2);
    }
    else {
        GXSetNumChans(1);
        GXSetChanCtrl(0, 1, 0, 0, 4, 2, 2);
        GXSetChanCtrl(2, 0, 0, 0, 2, 2, 2);
    }
    GXSetCullMode(1);
    GXSetColorUpdate(1);
    GXSetAlphaCompare(6, 0x80, 1, 0, 0);
    GXSetBlendMode(1, 4, 5, 0xF);

    switch (m_eBlendMode) {
    case 0:
        GXSetZCompLoc(1);
        if (pTexture != TNULL &&
            (pTexture->GetGXFormat() == 5 || pTexture->GetGXFormat() == 6 || pTexture->GetGXFormat() == 14 ||
             ((pTexture->GetGXFormat() == 8 || pTexture->GetGXFormat() == 9) &&
              (pTexture->GetGXTlutFormat() == 2 || pTexture->GetGXTlutFormat() == 0)))) {
            GXSetZCompLoc(0);
            GXSetCullMode(0);
            GXSetAlphaCompare(6, 0x7F, 1, 0, 0);
            GXSetZMode(1, 3, 1);
            GXSetBlendMode(1, 4, 5, 0xF);
        }
        else {
            GXSetZCompLoc(1);
        }
        break;
    case 9:
        GXSetZCompLoc(0);
        GXSetCullMode(1);
        GXSetAlphaCompare(6, 0x80, 1, 0, 0);
        GXSetZMode(1, 3, 1);
        GXSetBlendMode(0, 4, 5, 0xF);
        GXSetColorUpdate(0);
        // fall through
    case 5:
    case 7:
        GXSetZCompLoc(0);
        GXSetAlphaCompare(6, 1, 1, 0, 0);
        GXSetBlendMode(1, 4, 1, 0xF);
        break;
    case 1:
    case 2:
        GXSetZCompLoc(0);
        GXSetCullMode(0);
        GXSetAlphaCompare(6, 0, 1, 0, 0);
        GXSetZMode(1, 3, 0);
        GXSetBlendMode(1, 4, 5, 0xF);
        break;
    case 3:
        GXSetZCompLoc(0);
        GXSetAlphaCompare(6, 1, 1, 0, 0);
        GXSetZMode(1, 3, 1);
        GXSetCullMode(0);
        GXSetBlendMode(1, 4, 5, 0xF);
        GXSetTevAlphaIn(0, 7, 4, 1, 7);
        GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
        break;
    case 4:
    case 6:
    case 8:
        GXSetZCompLoc(0);
        GXSetAlphaCompare(6, 1, 1, 0, 0);
        GXSetZMode(1, 3, 0);
        break;
    default:
        GXSetZCompLoc(0);
        GXSetZMode(1, 3, 1);
        GXSetAlphaCompare(6, 0x80, 1, 0, 0);
        break;
    }
    if (m_iUnk5C == 3)
        GXSetCullMode(1);
}

void ASkinMaterialHAL::PostRender()
{
    GXSetZMode(1, 3, 1);
    GXSetBlendMode(1, 4, 5, 0xF);
    GXSetAlphaCompare(6, 0xA, 1, 0, 0);
    GXSetColorUpdate(1);
}

void ASkinSubMesh::Render()
{
    for (TINT i = 0; i <= 9 && m_auiBones[i] != 0xFF; i++) {
        TUINT8 idx = m_auiBones[i];
        GXLoadPosMtxImm(&s_aSkinMatrices[idx], i * 3);
        GXLoadNrmMtxImm(&s_aSkinEndMatrices[idx], i * 3);
    }
    GXCallDisplayList(m_pDisplayList, m_uiDisplayListSize);
}

ASkinMeshHAL::ASkinMeshHAL()
    : m_pMeshData(TNULL)
{
}

TBOOL ASkinMeshHAL::Render()
{
    TRenderInterface *pRenderer = TRenderInterface::GetSingleton();
    TRenderContext *pContext = pRenderer->GetCurrentContext();

    // The original tests the shared 0.2f global, not a literal: it is in
    // .sdata (g_fTwoPassAlphaSkin), reached with sda21.
    if (g_fTwoPassAlphaSkin >= pContext->m_fAlphaBlend)
        return TTRUE;

    TRegMaterial *pReg = m_pMaterial->m_pRegMaterial;
    TRenderPacket *pPacket = pReg->AddRenderPacket(this);
    pPacket->SetModelViewMatrix(pContext->m_oModelViewMatrix);

    pPacket->m_uiSkeletonInstance = (TUINT32)pContext->m_pCurrentSkeletonInstance;
    pPacket->SetAmbientColour(pContext->m_AmbientColor.AsVector3());
    pPacket->SetLightColour(pRenderer->m_LightColour.AsBasisVector3(BASISVECTOR_RIGHT));
    pPacket->SetLightDirection(pRenderer->m_LightDirection.AsBasisVector3(BASISVECTOR_RIGHT));
    pPacket->SetAlpha(pContext->m_fAlphaBlend);

    s_oSkinMatrix = pContext->m_oWorldViewMatrix;
    return TTRUE;
}

void ASkinShaderHAL::Render(void *a_pRenderPacket)
{
    TRenderPacket *pPacket = (TRenderPacket *)a_pRenderPacket;

    GXFlush();
    GXInvalidateVtxCache();

    ASkinMaterialHAL *pMaterial = static_cast<ASkinMaterialHAL *>(pPacket->m_pMaterial);
    ASkinMeshHAL *pMesh = static_cast<ASkinMeshHAL *>(pPacket->m_pMesh);

    if (pMaterial->m_iMultiTexture == 0) {
        TBOOL bAlpha = TTRUE;
        if (!(pMaterial->m_Flags & 8))
            bAlpha = TFALSE;
        if (bAlpha)
            GXSetDstAlpha(1, pPacket->m_ucAlpha);
        else
            GXSetDstAlpha(1, 0);
    }

    {
        GXLightObj oLight0;
        GXLightObj oLight1;
        GXLightObj oLight2;

        GXColor oColour = { 0xFF, 0xFF, 0xFF, pPacket->m_ucAlpha };
        GXSetTevColor(1, oColour);

        const TVector3 &rAmbient = pPacket->m_oAmbientColour;
        GXColor oAmbient = { (TUINT8)(rAmbient.x * 255.0f), (TUINT8)(rAmbient.y * 255.0f),
                             (TUINT8)(rAmbient.z * 255.0f), 0 };
        const TVector3 &rLight = pPacket->m_oLightColour;
        GXColor oLightColour = { (TUINT8)(rLight.x * 255.0f), (TUINT8)(rLight.y * 255.0f),
                                 (TUINT8)(rLight.z * 255.0f), 0 };

        TVector3 vDir;
        TVector3 vUnused(0.47f, 0.74f, 0.47f);
        TMatrix44::RotateVector(vDir, s_oSkinMatrix, pPacket->m_oLightDirection);
        vDir.x *= s_fLightDistance;
        vDir.y = -(vDir.y * s_fLightDistance);
        vDir.z = -(vDir.z * s_fLightDistance);

        if (pMaterial->m_iMultiTexture != 0) {
            GXInitLightColor(&oLight0, s_oLight0Colour);
            GXInitLightColor(&oLight1, s_oLight1Colour);
            GXInitLightPos(&oLight1, vDir.x, vDir.y, vDir.z);
            GXInitLightPos(&oLight0, 0.0f, 0.0f, s_fLightDistance);
            GXLoadLightObjImm(&oLight0, 1);
            GXLoadLightObjImm(&oLight1, 2);
            GXColor oBlack = { 0, 0, 0, pPacket->m_ucAlpha };
            GXSetChanAmbColor(0, oBlack);
            GXSetChanAmbColor(2, oColour);
            GXSetChanAmbColor(1, oBlack);
            GXSetChanAmbColor(3, oColour);
        } else {
            GXInitLightColor(&oLight2, oLightColour);
            GXInitLightPos(&oLight2, vDir.x, vDir.y, vDir.z);
            GXLoadLightObjImm(&oLight2, 4);
            GXSetChanAmbColor(0, oAmbient);
            GXSetChanAmbColor(2, oColour);
            GXSetChanAmbColor(1, oAmbient);
            GXSetChanAmbColor(3, oColour);
        }

        GXSetChanMatColor(4, oColour);
        GXSetChanMatColor(5, oColour);
        GXSetTevColor(1, oColour);
    }
    GXClearVtxDesc();

    ASkinMeshData *pTex = pMesh->m_pMeshData;
    GXSetVtxDesc(0, 1);
    GXSetVtxDesc(9, pTex->m_bPositionStride);
    GXSetVtxDesc(0xA, pTex->m_bNormalStride);
    GXSetVtxDesc(0xD, pTex->m_bUVStride);

    ASkinMeshData *pData = pMesh->m_pMeshData;
    GXSetVtxAttrFmt(0, 9, 1, 3, pData->m_bPositionFraction);
    GXSetVtxAttrFmt(0, 0xA, 0, 1, 6);
    GXSetVtxAttrFmt(0, 0xD, 1, 3, 8);
    GXSetArray(9, pData->m_iPositions, 6);
    GXSetArray(0xA, pData->m_iNormals, 3);
    GXSetArray(0xD, pData->m_iUVs, 4);

    const TMatrix44 &rModelView = pPacket->m_oModelViewMatrix;
    TSkeletonInstance *pSkeleton = (TSkeletonInstance *)pPacket->m_uiSkeletonInstance;
    ABoneWeightTable *pTable = pMesh->m_pMeshData->m_pTable;
    ABoneWeights *pEntries = pTable->m_pEntries;
    TINT iNum = pTable->m_iCount;

    for (TINT i = 0; i < iNum; i++) {
        ABoneWeights *pEntry = &pEntries[i];
        TGXMatrix oInverse;
        TMatrix44 oMatrix;
        TINT iCount = pEntry->m_uiNumBones;

        if (iCount == 1) {
            oMatrix.Multiply(rModelView, pSkeleton->m_pBones[pEntry->m_auiBones[0]].m_Transform);
        } else {
            TMatrix44 oWeighted;
            oWeighted.Multiply(pSkeleton->m_pBones[pEntry->m_auiBones[0]].m_Transform, pEntry->m_afWeights[0]);
            for (TINT j = 1; j < iCount; j++) {
                TMatrix44 oTemp;
                oTemp.Multiply(pSkeleton->m_pBones[pEntry->m_auiBones[j]].m_Transform, pEntry->m_afWeights[j]);
                oWeighted += oTemp;
            }
            oMatrix.Multiply(rModelView, oWeighted);
        }

        MakeGXMatrix(&s_aSkinMatrices[i], &oMatrix);
        PSMTXInverse(&s_aSkinMatrices[i], &oInverse);
        for (TINT k = 0; k < 3; k++)
            for (TINT m = 0; m < 3; m++)
                s_aSkinEndMatrices[i].m_af[k][m] = oInverse.m_af[m][k];
    }

    DCStoreRange(s_aSkinMatrices, iNum * 0x30);
    DCStoreRange(s_aSkinEndMatrices, iNum * 0x30);
    for (TINT i = 0; i < pData->m_iNumSubMeshes; i++)
        pData->m_pSubMeshes[i].Render();
}

TBOOL ASkinMeshHAL::Create(ASkinMeshData *a_pData)
{
    Validate();
    m_pMeshData = a_pData;

    // The original re-reads m_pUnk20 (not the argument) on every
    // iteration: the loop's base and count come from the member.
    for (TINT i = 0; i < m_pMeshData->m_iNumSubMeshes; i++) {
        ASkinSubMesh *pEntry = &m_pMeshData->m_pSubMeshes[i];
        DCFlushRange(pEntry->m_pDisplayList, pEntry->m_uiDisplayListSize);
    }
    return TMesh::Create();
}

void ASkinMeshHAL::OnDestroy()
{
    ASkinMesh::OnDestroy();
}
