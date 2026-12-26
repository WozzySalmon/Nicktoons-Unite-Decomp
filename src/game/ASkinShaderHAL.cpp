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
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
    (&m_oTable0)[0].Render();
    (&m_oTable0)[3].Render();
    (&m_oTable0)[1].Render();
    GXSetZCompLoc(GX_TRUE);
}

void ASkinShaderHAL::StartFlush()
{
    GXSetDstAlpha(GX_TRUE, 0);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);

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
    GXSetFog(GX_FOG_PERSP_LIN, fStart, fEnd, fNear, fFar, colour);
    GXSetFogRangeAdj(GX_FALSE, 0, TNULL);
}

void ASkinShaderHAL::EndFlush()
{
    GXColor oColour = { 0, 0, 0, 0 };
    GXSetFog(GX_FOG_NONE, 0.0f, 1.0f, 0.1f, 1.0f, oColour);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR0A0);
    GXSetTevOrder(GX_TEVSTAGE2, GX_TEXCOORD2, GX_TEXMAP2, GX_COLOR0A0);
    GXSetColorUpdate(GX_TRUE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetZCompLoc(GX_TRUE);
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
    case BLENDMODE_DEFAULT:
        SetOrderTable(&static_cast<ASkinShaderHAL *>(ASkinShader::ms_pSingleton)->m_oTable0, 0);
        break;
    case BLENDMODE_TRANSLUCENT:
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
    case BLENDMODE_ADDITIVE:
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
            pLight0->SetWrap(GX_CLAMP, GX_CLAMP);
            bLight0 = TTRUE;
            bLit = TTRUE;
            pLight0->Bind(1, 3);
            iNumStages = 2;
        }
        if (pLight1 != TNULL) {
            pLight1->SetWrap(GX_CLAMP, GX_CLAMP);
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
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
        GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
        pTexture->Bind(0, 0);
        if (bLit) {
            GXSetNumTexGens(2);
            GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
            GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_SRTG, GX_TG_COLOR0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
            GXSetNumTevStages((TUINT8)iNumStages);
            GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
            GXSetTevOp(GX_TEVSTAGE1, GX_REPLACE);
            GXSetTevOp(GX_TEVSTAGE2, GX_REPLACE);
            GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
            GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR_NULL);
            GXSetTevOrder(GX_TEVSTAGE2, GX_TEXCOORD1, GX_TEXMAP2, GX_COLOR_NULL);
        }
        else {
            GXSetNumTexGens(1);
            GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
        }
    }
    else {
        pTexture = TTextureFactoryHAL::ms_pSingleton->m_pDefaultTexture;
    }

    if (bLit) {
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        if (bLight0) {
            GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_TEXC, GX_CC_ONE, GX_CC_CPREV);
            GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_SUB, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
            GXSetTevColorIn(GX_TEVSTAGE2, GX_CC_ZERO, GX_CC_TEXC, GX_CC_ONE, GX_CC_CPREV);
            GXSetTevColorOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            GXSetTevAlphaIn(GX_TEVSTAGE2, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
            GXSetTevAlphaOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        }
        else {
            GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_TEXC, GX_CC_ONE, GX_CC_CPREV);
            GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
            GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        }
    }

    if (bLit) {
        GXSetNumChans(1);
        GXSetChanCtrl(GX_COLOR0, GX_TRUE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT0 | GX_LIGHT1, GX_DF_CLAMP, GX_AF_NONE);
        GXSetChanCtrl(GX_ALPHA0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT1, GX_DF_CLAMP, GX_AF_NONE);
        GXSetChanCtrl(GX_COLOR1, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
        GXSetChanCtrl(GX_ALPHA1, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    }
    else {
        GXSetNumChans(1);
        GXSetChanCtrl(GX_COLOR0, GX_TRUE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT2, GX_DF_CLAMP, GX_AF_NONE);
        GXSetChanCtrl(GX_ALPHA0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT1, GX_DF_CLAMP, GX_AF_NONE);
    }
    GXSetCullMode(GX_CULL_FRONT);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_GEQUAL, 0x80, GX_AOP_OR, GX_NEVER, 0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);

    switch (m_eBlendMode) {
    case BLENDMODE_DEFAULT:
        GXSetZCompLoc(GX_TRUE);
        if (pTexture != TNULL &&
            (pTexture->GetGXFormat() == GX_TF_RGB5A3 || pTexture->GetGXFormat() == GX_TF_RGBA8 || pTexture->GetGXFormat() == GX_TF_CMPR ||
             ((pTexture->GetGXFormat() == GX_TF_C4 || pTexture->GetGXFormat() == GX_TF_C8) &&
              (pTexture->GetGXTlutFormat() == GX_TL_RGB5A3 || pTexture->GetGXTlutFormat() == GX_TL_IA8)))) {
            GXSetZCompLoc(GX_FALSE);
            GXSetCullMode(GX_CULL_NONE);
            GXSetAlphaCompare(GX_GEQUAL, 0x7F, GX_AOP_OR, GX_NEVER, 0);
            GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
            GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
        }
        else {
            GXSetZCompLoc(GX_TRUE);
        }
        break;
    case 9:
        GXSetZCompLoc(GX_FALSE);
        GXSetCullMode(GX_CULL_FRONT);
        GXSetAlphaCompare(GX_GEQUAL, 0x80, GX_AOP_OR, GX_NEVER, 0);
        GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
        GXSetBlendMode(GX_BM_NONE, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
        GXSetColorUpdate(GX_FALSE);
        // fall through
    case BLENDMODE_ADDITIVE:
    case 7:
        GXSetZCompLoc(GX_FALSE);
        GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_OR, GX_NEVER, 0);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_SET);
        break;
    case BLENDMODE_TRANSLUCENT:
    case 2:
        GXSetZCompLoc(GX_FALSE);
        GXSetCullMode(GX_CULL_NONE);
        GXSetAlphaCompare(GX_GEQUAL, 0, GX_AOP_OR, GX_NEVER, 0);
        GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
        break;
    case 3:
        GXSetZCompLoc(GX_FALSE);
        GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_OR, GX_NEVER, 0);
        GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
        GXSetCullMode(GX_CULL_NONE);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        break;
    case 4:
    case 6:
    case 8:
        GXSetZCompLoc(GX_FALSE);
        GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_OR, GX_NEVER, 0);
        GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
        break;
    default:
        GXSetZCompLoc(GX_FALSE);
        GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
        GXSetAlphaCompare(GX_GEQUAL, 0x80, GX_AOP_OR, GX_NEVER, 0);
        break;
    }
    if (m_iUnk5C == 3)
        GXSetCullMode(GX_CULL_FRONT);
}

void ASkinMaterialHAL::PostRender()
{
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
    GXSetAlphaCompare(GX_GEQUAL, 0xA, GX_AOP_OR, GX_NEVER, 0);
    GXSetColorUpdate(GX_TRUE);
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
            GXSetDstAlpha(GX_TRUE, pPacket->m_ucAlpha);
        else
            GXSetDstAlpha(GX_TRUE, 0);
    }

    {
        GXLightObj oLight0;
        GXLightObj oLight1;
        GXLightObj oLight2;

        GXColor oColour = { 0xFF, 0xFF, 0xFF, pPacket->m_ucAlpha };
        GXSetTevColor(GX_TEVREG0, oColour);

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
            GXLoadLightObjImm(&oLight0, GX_LIGHT0);
            GXLoadLightObjImm(&oLight1, GX_LIGHT1);
            GXColor oBlack = { 0, 0, 0, pPacket->m_ucAlpha };
            GXSetChanAmbColor(GX_COLOR0, oBlack);
            GXSetChanAmbColor(GX_ALPHA0, oColour);
            GXSetChanAmbColor(GX_COLOR1, oBlack);
            GXSetChanAmbColor(GX_ALPHA1, oColour);
        } else {
            GXInitLightColor(&oLight2, oLightColour);
            GXInitLightPos(&oLight2, vDir.x, vDir.y, vDir.z);
            GXLoadLightObjImm(&oLight2, GX_LIGHT2);
            GXSetChanAmbColor(GX_COLOR0, oAmbient);
            GXSetChanAmbColor(GX_ALPHA0, oColour);
            GXSetChanAmbColor(GX_COLOR1, oAmbient);
            GXSetChanAmbColor(GX_ALPHA1, oColour);
        }

        GXSetChanMatColor(GX_COLOR0A0, oColour);
        GXSetChanMatColor(GX_COLOR1A1, oColour);
        GXSetTevColor(GX_TEVREG0, oColour);
    }
    GXClearVtxDesc();

    ASkinMeshData *pTex = pMesh->m_pMeshData;
    GXSetVtxDesc(GX_VA_PNMTXIDX, GX_DIRECT);
    GXSetVtxDesc(GX_VA_POS, pTex->m_bPositionStride);
    GXSetVtxDesc(GX_VA_NRM, pTex->m_bNormalStride);
    GXSetVtxDesc(GX_VA_TEX0, pTex->m_bUVStride);

    ASkinMeshData *pData = pMesh->m_pMeshData;
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, pData->m_bPositionFraction);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_NRM, GX_NRM_XYZ, GX_S8, 6);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_S16, 8);
    GXSetArray(GX_VA_POS, pData->m_iPositions, 6);
    GXSetArray(GX_VA_NRM, pData->m_iNormals, 3);
    GXSetArray(GX_VA_TEX0, pData->m_iUVs, 4);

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
