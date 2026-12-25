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
    GXLoadPosMtxImm(&oModelView, 0);

    TVertexPoolResourceInterface *pVertexPool = pMesh->GetVertexPool();
    TIndexPoolResourceInterface *pIndexPool = pMesh->GetIndexPool();

    TVertexPoolResource *pVertex = (TVertexPoolResource *)pVertexPool;
    TUINT8 *pStream0 = pVertex->GetStreamData(0);
    TUINT8 *pStream1 = pVertex->GetStreamData(1);
    TUINT8 *pStream2 = pVertex->GetStreamData(2);
    GXSetArray(9, pStream0, 0xC);
    GXSetArray(0xB, pStream1, 4);
    GXSetArray(0xD, pStream2, 8);
    GXBegin(0x98, 0, pIndexPool->m_uiNumIndices);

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
    GXSetZCompLoc(1);
}

void ASysShaderHAL::StartFlush()
{
    ms_uiState = 1;
    GXSetColorUpdate(1);
    GXSetDstAlpha(1, 0);
    GXSetCullMode(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 3);
    GXSetVtxDesc(0xB, 3);
    GXSetVtxDesc(0xD, 3);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);

    TRenderContext *pContext = TRenderInterface::GetSingleton()->GetCurrentContext();
    GXSetBlendMode(1, 4, 5, 0xF);
    GXSetChanCtrl(0, 0, 1, 1, 0, 0, 2);
    GXSetChanCtrl(2, 0, 1, 1, 0, 0, 2);

    TFLOAT fOne = 1.0f;
    TVector4 oFogColour = pContext->m_FogColor;
    TFLOAT fStart = pContext->m_fFogDistanceStart;
    TFLOAT fEnd = pContext->m_fFogDistanceEnd;
    TFLOAT fFar = ARenderer::ms_pSingleton->m_fFogEnd;
    GXColor oColour = { (TUINT8)(oFogColour.x * 255.0f), (TUINT8)(oFogColour.y * 255.0f),
                        (TUINT8)(oFogColour.z * 255.0f), 0xFF };

    GXSetFog(4, fStart, fEnd, fOne, fFar, oColour);
    GXSetFogRangeAdj(0, 0, 0);
}

void ASysShaderHAL::EndFlush()
{
    GXColor oColour = { 0, 0, 0, 0 };

    GXSetFog(0, 0.0f, 1.0f, 0.1f, 1.0f, oColour);
    GXSetColorUpdate(1);
    GXSetZCompLoc(1);
    GXSetZMode(1, 3, 1);
    GXSetBlendMode(1, 4, 5, 0xF);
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
    case 0:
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
        GXSetTevOp(0, 0);
        GXSetTevOrder(0, 0, 0, 4);
        pTexture->Bind(0, 0);
        GXSetNumChans(1);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    } else {
        GXSetNumChans(1);
        GXSetNumTexGens(0);
        GXSetNumTevStages(1);
        GXSetTevOrder(0, 0xFF, 0xFF, 4);
        GXSetTevOp(0, 4);
    }

    switch (m_eBlendMode) {
    case 6:
        if (ASysShaderHAL::ms_uiState != 2) {
            GXSetZCompLoc(0);
            GXSetZMode(1, 3, 0);
            GXSetBlendMode(1, 4, 5, 0xF);
            ASysShaderHAL::ms_uiState = 2;
        }
        break;
    case 0:
        if (pTexture) {
            if (pTexture->GetGXFormat() == 5 || pTexture->GetGXFormat() == 6 ||
                (pTexture->GetGXTlutFormat() == 2 &&
                 (pTexture->GetGXFormat() == 8 || pTexture->GetGXFormat() == 9 || pTexture->GetGXFormat() == 10))) {
                if (ASysShaderHAL::ms_uiState != 4) {
                    GXSetZMode(1, 3, 0);
                    GXSetZCompLoc(0);
                    GXSetAlphaCompare(6, 0x80, 1, 0, 0);
                    ASysShaderHAL::ms_uiState = 4;
                }
            } else if (ASysShaderHAL::ms_uiState != 0x10) {
                GXSetZCompLoc(1);
                ASysShaderHAL::ms_uiState = 0x10;
            }
        } else if (ASysShaderHAL::ms_uiState != 8) {
            GXSetZCompLoc(1);
            ASysShaderHAL::ms_uiState = 8;
        }
        break;
    case 3:
        if (ASysShaderHAL::ms_uiState != 0x20) {
            GXSetZCompLoc(0);
            GXSetAlphaCompare(6, 1, 1, 0, 0);
            GXSetZMode(1, 3, 0);
            GXSetBlendMode(1, 4, 1, 1);
            ASysShaderHAL::ms_uiState = 0x20;
        }
        break;
    case 1:
        if (ASysShaderHAL::ms_uiState != 0x40) {
            GXSetZCompLoc(0);
            GXSetAlphaCompare(6, 1, 1, 0, 0);
            GXSetZMode(1, 3, 0);
            GXSetBlendMode(1, 4, 5, 0xF);
            ASysShaderHAL::ms_uiState = 0x40;
        }
        break;
    case 2:
        if (ASysShaderHAL::ms_uiState != 0x80) {
            GXSetZCompLoc(0);
            GXSetAlphaCompare(6, 1, 1, 0, 0);
            GXSetZMode(1, 3, 0);
            ASysShaderHAL::ms_uiState = 0x80;
        }
        break;
    case 4:
        if (ASysShaderHAL::ms_uiState != 0x100) {
            GXSetZCompLoc(0);
            GXSetAlphaCompare(6, 1, 1, 0, 0);
            GXSetZMode(1, 3, 0);
            ASysShaderHAL::ms_uiState = 0x100;
        }
        break;
    case 5:
        if (ASysShaderHAL::ms_uiState != 0x200) {
            GXSetZCompLoc(0);
            GXSetAlphaCompare(6, 0x80, 1, 0, 0);
            GXSetZMode(1, 3, 0);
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
