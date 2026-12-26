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

TINT g_iFXFogEnabled = 1;

TFLOAT g_fMinAlphaFX = 0.01f;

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
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
    GXDrawDone();
    GXInvalidateVtxCache();
    m_oOpaqueOrderTable.Render();
    m_oAlphaOrderTable.Render();
    GXSetZCompLoc(GX_TRUE);
}

void AFXShaderHAL::StartFlush()
{
    GXSetColorUpdate(GX_TRUE);
    GXSetDstAlpha(GX_TRUE, 0);
    GXSetAlphaCompare(GX_GEQUAL, 0x80, GX_AOP_OR, GX_NEVER, 0);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR0A0);
    GXSetTevOrder(GX_TEVSTAGE2, GX_TEXCOORD2, GX_TEXMAP2, GX_COLOR0A0);
    if (g_iFXFogEnabled) {
        TRenderContext *pContext = TRenderInterface::GetSingleton()->GetCurrentContext();
        TFLOAT fOne = 1.0f;
        TVector4 oFogColour = pContext->m_FogColor;
        TFLOAT fStart = pContext->m_fFogDistanceStart;
        TFLOAT fEnd = pContext->m_fFogDistanceEnd;
        TFLOAT fFar = ARenderer::ms_pSingleton->m_fFogEnd;
        GXColor oColour = { (TUINT8)(oFogColour.x * 255.0f), (TUINT8)(oFogColour.y * 255.0f),
                            (TUINT8)(oFogColour.z * 255.0f), 0xFF };
        GXSetFog(GX_FOG_PERSP_LIN, fStart, fEnd, fOne, fFar, oColour);
        GXSetFogRangeAdj(GX_FALSE, 0, TNULL);
    }
}

void AFXShaderHAL::EndFlush()
{
    GXColor oColour = { 0, 0, 0, 0 };
    GXSetFog(GX_FOG_NONE, 0.0f, 1.0f, 0.1f, 1.0f, oColour);
    GXSetColorUpdate(GX_TRUE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetZCompLoc(GX_TRUE);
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

void AFXMaterialHAL::SetOrderTable(TOrderTable *a_pOrderTable, TINT /*a_iUnk*/)
{
    if (a_pOrderTable != m_pOrderTable) {
        if (m_pOrderTable != TNULL) {
            m_pOrderTable->DeregisterMaterial(m_pRegMaterial);
        }
        if (a_pOrderTable != TNULL) {
            a_pOrderTable->RegisterMaterial(this);
        }
        m_pOrderTable = a_pOrderTable;
    }
}

// Puts the material in the shader's order table for its blend mode.
void AFXMaterialHAL::SetBlendMode(AFXMaterial::BLENDMODE a_eBlendMode)
{
    switch (a_eBlendMode) {
    case BLENDMODE_DEFAULT:
        SetOrderTable(&static_cast<AFXShaderHAL *>(AFXShader::GetSingleton())->m_oOpaqueOrderTable, 0);
        break;
    case BLENDMODE_TRANSLUCENT:
        SetOrderTable(&static_cast<AFXShaderHAL *>(AFXShader::GetSingleton())->m_oAlphaOrderTable, 0);
        break;
    case 2:
        SetOrderTable(&static_cast<AFXShaderHAL *>(AFXShader::GetSingleton())->m_oLateOrderTable, 0);
        break;
    case 3:
        SetOrderTable(&static_cast<AFXShaderHAL *>(AFXShader::GetSingleton())->m_oAlphaOrderTable, 0);
        break;
    case BLENDMODE_ADDITIVE:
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
        GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
        pTexture->Bind(0, 0);
    } else {
        TINT iFade = (TINT)(m_fFade * 255.0f);
        GXColor oFade = { (TUINT8)iFade, (TUINT8)iFade, (TUINT8)iFade, (TUINT8)iFade };
        GXSetTevColor(GX_TEVREG0, oFade);
        pTexture->Bind(0, 0);
        pTexture1->Bind(1, 0);
        GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
        GXSetTevOp(GX_TEVSTAGE1, GX_MODULATE);
        GXSetTevOp(GX_TEVSTAGE2, GX_MODULATE);
        GXSetNumTevStages(3);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_CPREV, GX_CC_TEXC, GX_CC_C0, GX_CC_ZERO);
        GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevColorIn(GX_TEVSTAGE2, GX_CC_ZERO, GX_CC_CPREV, GX_CC_RASC, GX_CC_ZERO);
        GXSetTevColorOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_APREV, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
        GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE2, GX_CA_ZERO, GX_CA_APREV, GX_CA_RASA, GX_CA_ZERO);
        GXSetTevAlphaOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    }

    GXSetNumChans(1);
    switch (m_iUVMode) {
    case 0:
        GXSetChanCtrl(GX_COLOR0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT0, GX_DF_NONE, GX_AF_NONE);
        GXSetChanCtrl(GX_ALPHA0, GX_TRUE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT0, GX_DF_CLAMP, GX_AF_NONE);
        break;
    case 1:
        GXSetChanCtrl(GX_COLOR0, GX_TRUE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT0, GX_DF_CLAMP, GX_AF_NONE);
        GXSetChanCtrl(GX_ALPHA0, GX_TRUE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT0, GX_DF_CLAMP, GX_AF_NONE);
        break;
    case 2:
        break;
    }

    TBOOL bAlpha = TTRUE;
    if (!(m_Flags & 8))
        bAlpha = TFALSE;
    if (bAlpha) {
        GXSetChanCtrl(GX_COLOR0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT0, GX_DF_NONE, GX_AF_NONE);
        GXSetChanCtrl(GX_ALPHA0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT0, GX_DF_NONE, GX_AF_NONE);
    }

    if (m_aUVWrap[0] == 0) {
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    } else {
        TFLOAT afMatrix[3][4];
        // DEADLOCAL: 48 bytes of the original's frame that no instruction
        // touches; the function matches only with an unused local here. Its
        // type and name are guesses.
        TVector4 vUnused1;
        TVector4 vUnused2;
        TVector4 vUnused3;
        PSMTXTrans(&afMatrix[0][0], m_aUVOffsets[0].x, m_aUVOffsets[0].y, 0.0f);
        GXLoadTexMtxImm(&afMatrix[0][0], GX_TEXMTX0, GX_MTX2x4);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    }

    if (m_iFXFlag != 0)
        GXSetCullMode(GX_CULL_FRONT);
    else
        GXSetCullMode(GX_CULL_NONE);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);

    switch (m_eBlendMode) {
    case BLENDMODE_DEFAULT:
        if (pTexture != TNULL) {
            if (pTexture->GetGXFormat() == GX_TF_RGB5A3 || pTexture->GetGXFormat() == GX_TF_RGBA8 || pTexture->GetGXFormat() == GX_TF_CMPR ||
                ((pTexture->GetGXFormat() == GX_TF_C4 || pTexture->GetGXFormat() == GX_TF_C8) && (pTexture->GetGXTlutFormat() == GX_TL_RGB5A3 || pTexture->GetGXTlutFormat() == GX_TL_IA8))) {
                GXSetZCompLoc(GX_FALSE);
                GXSetCullMode(GX_CULL_NONE);
                GXSetAlphaCompare(GX_GEQUAL, 0x80, GX_AOP_OR, GX_NEVER, 0);
                GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
                return;
            }
        }
        GXSetZCompLoc(GX_TRUE);
        return;
    case BLENDMODE_ADDITIVE:
        GXSetZCompLoc(GX_FALSE);
        GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_OR, GX_NEVER, 0);
        GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_SET);
        return;
    case BLENDMODE_TRANSLUCENT:
        GXSetZCompLoc(GX_FALSE);
        GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_OR, GX_NEVER, 0);
        GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
        return;
    case 2:
        GXSetZCompLoc(GX_FALSE);
        GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_OR, GX_NEVER, 0);
        GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
        return;
    case 3:
        GXSetZCompLoc(GX_FALSE);
        GXSetAlphaCompare(GX_GEQUAL, 0x80, GX_AOP_OR, GX_NEVER, 0);
        GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
        return;
    case 5:
        GXSetZCompLoc(GX_FALSE);
        GXSetAlphaCompare(GX_GEQUAL, 0x80, GX_AOP_OR, GX_NEVER, 0);
        GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
        return;
    default:
        GXSetZCompLoc(GX_FALSE);
        GXSetAlphaCompare(GX_GEQUAL, 0x80, GX_AOP_OR, GX_NEVER, 0);
        return;
    }
}

void AFXMaterialHAL::PostRender()
{
}

void LoadMatrices(ADisplayListNode *p)
{
    for (TINT i = 0; i <= 9 && p->m_auiBones[i] != 0xFF; i++) {
        TUINT8 b = p->m_auiBones[i];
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

    TRegMaterial *pReg = m_pMaterial->m_pRegMaterial;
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
        GXSetDstAlpha(GX_TRUE, pPacket->m_ucAlpha);
    else
        GXSetDstAlpha(GX_TRUE, 0);

    // A local static, not a literal: its .rodata word comes before the
    // 255.0f below, and its address is loaded here, ahead of the first call.
    static const TFLOAT s_fDistance = 1000000.0f;
    GXColor oWhite = { 0xFF, 0xFF, 0xFF, pPacket->m_ucAlpha };
    GXSetChanMatColor(GX_COLOR0A0, oWhite);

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
    GXLoadLightObjImm(&oScratch.oLight, GX_LIGHT0);
    GXSetChanAmbColor(GX_COLOR0, oAmbient);
    GXSetChanAmbColor(GX_ALPHA0, oWhite);
    GXSetChanMatColor(GX_COLOR0A0, oWhite);

    AFXMeshData *pData = pMesh->m_pMeshData;
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_PNMTXIDX, GX_DIRECT);
    GXSetVtxDesc(GX_VA_POS, pData->m_iPositionStride);
    GXSetVtxDesc(GX_VA_NRM, pData->m_iColourStride);
    GXSetVtxDesc(GX_VA_CLR0, pData->m_iNormalStride);
    GXSetVtxDesc(GX_VA_TEX0, pData->m_iUVStride);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, pData->m_iPositionFraction);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_NRM, GX_NRM_XYZ, GX_S8, 6);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA4, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_S16, 8);
    GXSetArray(GX_VA_POS, (const void *)pData->m_iPositions, 6);
    GXSetArray(GX_VA_NRM, (const void *)pData->m_iColours, 3);
    GXSetArray(GX_VA_CLR0, (const void *)pData->m_iNormals, 2);
    GXSetArray(GX_VA_TEX0, (const void *)pData->m_iUVs, 4);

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

TBOOL AFXMeshHAL::Create(AFXMeshData *a_pMeshData)
{
    Validate();
    m_pMeshData = a_pMeshData;
    TINT i = 0;
    TINT count = m_pMeshData->m_iCount;
    if (i < count) {
        do {
            AFXMeshData *pData = m_pMeshData;
            ADisplayListNode *pNode = &pData->m_pNodes[i];
            DCFlushRange(pNode->m_pDisplayList, pNode->m_uiDisplayListSize);
            i++;
        } while (i < m_pMeshData->m_iCount);
    }
    m_State |= 1;
    return TTRUE;
}

void AFXMeshHAL::OnDestroy()
{
    AFXMesh::OnDestroy();
}
