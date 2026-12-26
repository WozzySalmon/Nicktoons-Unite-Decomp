// Unit 0x7F047534-0x7F0484D0 (to become game/ASysShaderHAL.cpp): the
// GameCube sys shader, its material and its mesh.

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TOrderTable.h"
#include "toshi/TRenderPacket.h"
#include "toshi/TIndexPoolResource.h"
#include "toshi/TVertexPoolResource.h"
#include "toshi/TTextureResourceHAL.h"
#include "dolphin/gx.h"
#include "game/AApplication.h"
#include "game/ASysShaderHAL.h"

TDEFINE_CLASS(ASysShaderHAL, ASysShader, 0x10000, 4);

TUINT32 ASysShaderHAL::ms_uiState = 1;
TDEFINE_CLASS(ASysMaterialHAL, ASysMaterial, 0x10000, 16);
TDEFINE_CLASS(ASysMeshHAL, ASysMesh, 0x10000, 4);

ASysShaderHAL::ASysShaderHAL()
{
}

ASysShaderHAL::~ASysShaderHAL()
{
}

TBOOL ASysShaderHAL::Create()
{
    m_oOrderTable0.Create(this, -1000);
    m_oOrderTable1.Create(this, 2000);
    m_oOrderTable2.Create(this, -6000);
    m_oOrderTable3.Create(this, -5999);
    return TShader::Create();
}

void ASysShaderHAL::OnDestroy()
{
    TShader::OnDestroy();
}

TBOOL ASysShaderHAL::Validate()
{
    return TShader::Validate();
}

void ASysShaderHAL::Invalidate()
{
    if (m_State & State_Validated)
        TShader::Invalidate();
}

ASysMesh *ASysShaderHAL::CreateMesh(const TCHAR *a_szName)
{
    Validate();
    ASysMeshHAL *pMesh = new ASysMeshHAL();
    pMesh->m_pOwnerShader = this;
    return pMesh;
}

ASysMaterial *ASysShaderHAL::CreateMaterial(const TCHAR *a_szName)
{
    Validate();
    ASysMaterialHAL *pMaterial = new ASysMaterialHAL();
    pMaterial->m_pShader = this;
    return pMaterial;
}

void ASysShaderHAL::Render(void *a_pRenderPacket)
{
    TRenderPacket *pPacket = (TRenderPacket *)a_pRenderPacket;
    ASysMesh *pMesh = static_cast<ASysMesh *>(pPacket->m_pMesh);
    TRenderInterface::GetSingleton()->GetCurrentContext();
    TGXMatrix oModelView;

    MakeGXMatrix(&oModelView, &pPacket->m_oModelViewMatrix);
    GXLoadPosMtxImm(&oModelView, GX_PNMTX0);

    TVertexPoolResourceInterface *pVertexPool = pMesh->GetVertexPool();
    TIndexPoolResourceInterface *pIndexPool = pMesh->GetIndexPool();

    TVertexPoolResource *pVertex = (TVertexPoolResource *)pVertexPool;
    TUINT8 *pStream0 = pVertex->GetStreamData(0);
    TUINT8 *pStream1 = pVertex->GetStreamData(1);
    TUINT8 *pStream2 = pVertex->GetStreamData(2);
    GXSetArray(GX_VA_POS, pStream0, 0xC);
    GXSetArray(GX_VA_CLR0, pStream1, 4);
    GXSetArray(GX_VA_TEX0, pStream2, 8);
    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, pIndexPool->m_uiNumIndices);

    // The index buffer is sent three halfwords at a time.
    TUINT16 (*pIndices)[3] = (TUINT16 (*)[3])((TIndexPoolResource *)pIndexPool)->GetIndexData();
    TUINT32 i = 0;
    while (i < pIndexPool->m_uiNumIndices) {
        *(TUINT16 *)&GXWGFifo[0] = (*pIndices)[0];
        i++;
        *(TUINT16 *)&GXWGFifo[0] = (*pIndices)[1];
        *(TUINT16 *)&GXWGFifo[0] = (*pIndices)[2];
        pIndices++;
    }
}

void ASysShaderHAL::Flush()
{
    TRenderInterface::GetSingleton()->GetCurrentContext();
    m_oOrderTable2.Render();
    m_oOrderTable0.Render();
    m_oOrderTable1.Render();
    GXSetZCompLoc(GX_TRUE);
}

void ASysShaderHAL::StartFlush()
{
    ms_uiState = 1;
    GXSetColorUpdate(GX_TRUE);
    GXSetDstAlpha(GX_TRUE, 0);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_INDEX16);
    GXSetVtxDesc(GX_VA_CLR0, GX_INDEX16);
    GXSetVtxDesc(GX_VA_TEX0, GX_INDEX16);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);

    TRenderContext *pContext = TRenderInterface::GetSingleton()->GetCurrentContext();
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
    GXSetChanCtrl(GX_COLOR0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetChanCtrl(GX_ALPHA0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);

    TFLOAT fOne = 1.0f;
    TVector4 oFogColour = pContext->m_FogColor;
    TFLOAT fStart = pContext->m_fFogDistanceStart;
    TFLOAT fEnd = pContext->m_fFogDistanceEnd;
    TFLOAT fFar = ARenderer::ms_pSingleton->m_fFogEnd;
    GXColor oColour = { (TUINT8)(oFogColour.x * 255.0f), (TUINT8)(oFogColour.y * 255.0f),
                        (TUINT8)(oFogColour.z * 255.0f), 0xFF };

    GXSetFog(GX_FOG_PERSP_EXP, fStart, fEnd, fOne, fFar, oColour);
    GXSetFogRangeAdj(GX_FALSE, 0, TNULL);
}

void ASysShaderHAL::EndFlush()
{
    GXColor oColour = { 0, 0, 0, 0 };

    GXSetFog(GX_FOG_NONE, 0.0f, 1.0f, 0.1f, 1.0f, oColour);
    GXSetColorUpdate(GX_TRUE);
    GXSetZCompLoc(GX_TRUE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
}

ASysMaterialHAL::ASysMaterialHAL()
{
    m_pAssignedOrderTable = TNULL;
}

ASysMaterialHAL::~ASysMaterialHAL()
{
    SetOrderTable(TNULL);
}

TBOOL ASysMaterialHAL::Create(BLENDMODE a_eBlendMode)
{
    SetBlendMode(a_eBlendMode);
    return TMaterial::Create();
}

void ASysMaterialHAL::SetBlendMode(BLENDMODE a_eBlendMode)
{
    switch (a_eBlendMode) {
    case 6:
        SetOrderTable(&((ASysShaderHAL *)m_pShader)->m_oOrderTable2);
        break;
    case BLENDMODE_DEFAULT:
        SetOrderTable(&((ASysShaderHAL *)m_pShader)->m_oOrderTable0);
        break;
    case 5:
        SetOrderTable(&((ASysShaderHAL *)m_pShader)->m_oOrderTable3);
        break;
    default:
        SetOrderTable(&((ASysShaderHAL *)m_pShader)->m_oOrderTable1);
        break;
    }
    ASysMaterial::SetBlendMode(a_eBlendMode);
}

void ASysMaterialHAL::SetOrderTable(TOrderTable *a_pOrderTable)
{
    TOrderTable *pOrderTable = m_pAssignedOrderTable;

    if (a_pOrderTable != pOrderTable) {
        if (pOrderTable)
            pOrderTable->DeregisterMaterial(m_pRegMaterial);
        if (a_pOrderTable)
            a_pOrderTable->RegisterMaterial(this);
        m_pAssignedOrderTable = a_pOrderTable;
    }
}

void ASysMaterialHAL::PreRender()
{
    TTextureResourceHAL *pTexture = m_pTextures[0];

    if (pTexture) {
        GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
        pTexture->Bind(0, 0);
        GXSetNumChans(1);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    } else {
        GXSetNumChans(1);
        GXSetNumTexGens(0);
        GXSetNumTevStages(1);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
        GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    }

    switch (m_eBlendMode) {
    case 6:
        if (ASysShaderHAL::ms_uiState != 2) {
            GXSetZCompLoc(GX_FALSE);
            GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
            GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
            ASysShaderHAL::ms_uiState = 2;
        }
        break;
    case BLENDMODE_DEFAULT:
        if (pTexture) {
            if (pTexture->GetGXFormat() == GX_TF_RGB5A3 || pTexture->GetGXFormat() == GX_TF_RGBA8 ||
                (pTexture->GetGXTlutFormat() == GX_TL_RGB5A3 &&
                 (pTexture->GetGXFormat() == GX_TF_C4 || pTexture->GetGXFormat() == GX_TF_C8 || pTexture->GetGXFormat() == GX_TF_C14X2))) {
                if (ASysShaderHAL::ms_uiState != 4) {
                    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
                    GXSetZCompLoc(GX_FALSE);
                    GXSetAlphaCompare(GX_GEQUAL, 0x80, GX_AOP_OR, GX_NEVER, 0);
                    ASysShaderHAL::ms_uiState = 4;
                }
            } else if (ASysShaderHAL::ms_uiState != 0x10) {
                GXSetZCompLoc(GX_TRUE);
                ASysShaderHAL::ms_uiState = 0x10;
            }
        } else if (ASysShaderHAL::ms_uiState != 8) {
            GXSetZCompLoc(GX_TRUE);
            ASysShaderHAL::ms_uiState = 8;
        }
        break;
    case BLENDMODE_ADDITIVE:
        if (ASysShaderHAL::ms_uiState != 0x20) {
            GXSetZCompLoc(GX_FALSE);
            GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_OR, GX_NEVER, 0);
            GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
            GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_AND);
            ASysShaderHAL::ms_uiState = 0x20;
        }
        break;
    case BLENDMODE_TRANSLUCENT:
        if (ASysShaderHAL::ms_uiState != 0x40) {
            GXSetZCompLoc(GX_FALSE);
            GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_OR, GX_NEVER, 0);
            GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
            GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
            ASysShaderHAL::ms_uiState = 0x40;
        }
        break;
    case BLENDMODE_MODULATE:
        if (ASysShaderHAL::ms_uiState != 0x80) {
            GXSetZCompLoc(GX_FALSE);
            GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_OR, GX_NEVER, 0);
            GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
            ASysShaderHAL::ms_uiState = 0x80;
        }
        break;
    case 4:
        if (ASysShaderHAL::ms_uiState != 0x100) {
            GXSetZCompLoc(GX_FALSE);
            GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_OR, GX_NEVER, 0);
            GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
            ASysShaderHAL::ms_uiState = 0x100;
        }
        break;
    case 5:
        if (ASysShaderHAL::ms_uiState != 0x200) {
            GXSetZCompLoc(GX_FALSE);
            GXSetAlphaCompare(GX_GEQUAL, 0x80, GX_AOP_OR, GX_NEVER, 0);
            GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
            ASysShaderHAL::ms_uiState = 0x200;
        }
        break;
    }
}

void ASysMaterialHAL::PostRender()
{
}

ASysMeshHAL::ASysMeshHAL()
{
}

ASysMeshHAL::~ASysMeshHAL()
{
}

TBOOL ASysMeshHAL::Render()
{
    TRenderContext *pContext = TRenderInterface::GetSingleton()->GetCurrentContext();
    TRegMaterial *pRegMaterial = m_pMaterial->m_pRegMaterial;
    TRenderPacket *pPacket = pRegMaterial->AddRenderPacket(this);
    pPacket->SetModelViewMatrix(pContext->m_oModelViewMatrix);
    return TTRUE;
}

void ASysMeshHAL::Unlock(TUINT16 a_uiNumVertices, TUINT16 a_uiNumIndices)
{
    ASysMesh::Unlock(a_uiNumVertices, a_uiNumIndices);
}
