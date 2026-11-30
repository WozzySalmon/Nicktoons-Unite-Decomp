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
#include "toshi/TTexture.h"
#include "dolphin/gx.h"
#include "game/AApplication.h"
#include "game/ASysShaderHAL.h"

TDEFINE_CLASS(ASysShaderHAL, ASysShader, 0x10000, 4);
TDEFINE_CLASS(ASysMaterialHAL, ASysMaterial, 0x10000, 16);
TDEFINE_CLASS(ASysMeshHAL, ASysMesh, 0x10000, 4);

ASysShaderHAL::ASysShaderHAL()
{
    m_aOrderTables[0].Unk7F2B2E24();
    m_aOrderTables[1].Unk7F2B2E24();
    m_aOrderTables[2].Unk7F2B2E24();
    m_aOrderTables[3].Unk7F2B2E24();
}

ASysShaderHAL::~ASysShaderHAL()
{
    m_aOrderTables[3].Unk7F2B2E44(2);
    m_aOrderTables[2].Unk7F2B2E44(2);
    m_aOrderTables[1].Unk7F2B2E44(2);
    m_aOrderTables[0].Unk7F2B2E44(2);
}

TBOOL ASysShaderHAL::Create()
{
    m_aOrderTables[0].Create(this, -1000);
    m_aOrderTables[1].Create(this, 2000);
    m_aOrderTables[2].Create(this, -6000);
    m_aOrderTables[3].Create(this, -5999);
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
    TRenderInterface *pRenderer = TRenderInterface::GetSingleton();
    ASysMesh *pMesh = static_cast<ASysMesh *>(pPacket->m_pMesh);
    TRenderContext *pContext = pRenderer->GetCurrentContext();
    TUnk30 oModelView;

    Unk7F2BA4B0(&oModelView, &pContext->m_oModelViewMatrix);
    Unk8003E4B8(&oModelView, 0);

    TVertexPoolResourceInterface *pVertexPool = pMesh->GetVertexPool();
    TIndexPoolResourceInterface *pIndexPool = pMesh->GetIndexPool();

    TVertexPoolResource *pVertex = (TVertexPoolResource *)pVertexPool;
    TUINT8 *pStream0 = pVertex->Unk7F2B5FD0(0);
    TUINT8 *pStream1 = pVertex->Unk7F2B5FD0(1);
    TUINT8 *pStream2 = pVertex->Unk7F2B5FD0(2);
    Unk80039F48(9, pStream0, 0xC);
    Unk80039F48(0xB, pStream1, 4);
    Unk80039F48(0xD, pStream2, 8);
    Unk8003AAEC(0x98, 0, pIndexPool->m_uiNumIndices);

    // The index buffer is sent three halfwords at a time.
    TUINT16 (*pIndices)[3] = (TUINT16 (*)[3])((TIndexPoolResource *)pIndexPool)->Unk7F2B2CF4();
    GXFIFO *pFIFO = (GXFIFO *)0xCC000000;
    TUINT32 i = 0;
    while (i < pIndexPool->m_uiNumIndices) {
        *(TUINT16 *)&pFIFO->m_oData = (*pIndices)[0];
        i++;
        *(TUINT16 *)&pFIFO->m_oData = (*pIndices)[1];
        *(TUINT16 *)&pFIFO->m_oData = (*pIndices)[2];
        pIndices++;
    }
}

void ASysShaderHAL::Flush()
{
    TRenderInterface::GetSingleton()->GetCurrentContext();
    m_aOrderTables[2].Render();
    m_aOrderTables[0].Render();
    m_aOrderTables[1].Render();
    Unk8003E0B0(1);
}

void ASysShaderHAL::StartFlush()
{
    ms_uiState = 1;
    Unk8003E024(1);
    Unk8003E1E4(1, 0);
    Unk8003AD0C(0);
    Unk8003972C();
    Unk80038EA4(9, 3);
    Unk80038EA4(0xB, 3);
    Unk80038EA4(0xD, 3);
    Unk80039764(0, 9, 1, 4, 0);
    Unk80039764(0, 0xB, 1, 5, 0);
    Unk80039764(0, 0xD, 1, 4, 0);

    TRenderContext *pContext = TRenderInterface::GetSingleton()->GetCurrentContext();
    Unk8003DFD0(1, 4, 5, 0xF);
    Unk8003BEBC(0, 0, 1, 1, 0, 0, 2);
    Unk8003BEBC(2, 0, 1, 1, 0, 0, 2);

    TFLOAT fOne = 1.0f;
    TVector4 oFogColour = pContext->m_FogColor;
    GXColor oColour = { (TUINT8)(oFogColour.x * 255.0f), (TUINT8)(oFogColour.y * 255.0f),
                        (TUINT8)(oFogColour.z * 255.0f), 0xFF };

    Unk8003DC98(4, pContext->m_fFogDistanceStart, pContext->m_fFogDistanceEnd, fOne,
                TUnk7F055728::ms_pSingleton->m_fUnk14, oColour);
    Unk8003DEAC(0, 0, 0);
}

void ASysShaderHAL::EndFlush()
{
    GXColor oColour = { 0, 0, 0, 0 };

    Unk8003DC98(0, 0.0f, 1.0f, 0.1f, 1.0f, oColour);
    Unk8003E024(1);
    Unk8003E0B0(1);
    Unk8003E07C(1, 3, 1);
    Unk8003DFD0(1, 4, 5, 0xF);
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
        SetOrderTable(&((ASysShaderHAL *)m_pShader)->m_aOrderTables[2]);
        break;
    case 0:
        SetOrderTable(&((ASysShaderHAL *)m_pShader)->m_aOrderTables[0]);
        break;
    case 5:
        SetOrderTable(&((ASysShaderHAL *)m_pShader)->m_aOrderTables[3]);
        break;
    default:
        SetOrderTable(&((ASysShaderHAL *)m_pShader)->m_aOrderTables[1]);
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
    TTexture *pTexture = m_pTextures[0];

    if (pTexture) {
        Unk8003D640(0, 0);
        Unk8003DAD4(0, 0, 0, 4);
        pTexture->Unk7F2B4AC8(0, 0);
        Unk8003BE80(1);
        Unk8003A21C(1);
        Unk80039F9C(0, 1, 4, 0x3C, 0, 0x7D);
    } else {
        Unk8003BE80(1);
        Unk8003A21C(0);
        Unk8003DC70(1);
        Unk8003DAD4(0, 0xFF, 0xFF, 4);
        Unk8003D640(0, 4);
    }

    switch (m_eBlendMode) {
    case 6:
        if (ASysShaderHAL::ms_uiState != 2) {
            Unk8003E0B0(0);
            Unk8003E07C(1, 3, 0);
            Unk8003DFD0(1, 4, 5, 0xF);
            ASysShaderHAL::ms_uiState = 2;
        }
        break;
    case 0:
        if (pTexture) {
            TINT iBlend = pTexture->m_iUnk70;
            TBOOL bSpecial = TFALSE;

            if (iBlend == 5)
                bSpecial = TTRUE;
            else if (iBlend == 6)
                bSpecial = TTRUE;
            else if (pTexture->m_iUnk74 == 2) {
                if (iBlend == 8)
                    bSpecial = TTRUE;
                else if (iBlend == 9)
                    bSpecial = TTRUE;
                else if (iBlend == 10)
                    bSpecial = TTRUE;
            }

            if (bSpecial) {
                if (ASysShaderHAL::ms_uiState != 4) {
                    Unk8003E07C(1, 3, 0);
                    Unk8003E0B0(0);
                    Unk8003DA04(6, 0x80, 1, 0, 0);
                    ASysShaderHAL::ms_uiState = 4;
                }
            } else if (ASysShaderHAL::ms_uiState != 0x10) {
                Unk8003E0B0(1);
                ASysShaderHAL::ms_uiState = 0x10;
            }
        } else if (ASysShaderHAL::ms_uiState != 8) {
            Unk8003E0B0(1);
            ASysShaderHAL::ms_uiState = 8;
        }
        break;
    case 3:
        if (ASysShaderHAL::ms_uiState != 0x20) {
            Unk8003E0B0(0);
            Unk8003DA04(6, 1, 1, 0, 0);
            Unk8003E07C(1, 3, 0);
            Unk8003DFD0(1, 4, 1, 1);
            ASysShaderHAL::ms_uiState = 0x20;
        }
        break;
    case 1:
        if (ASysShaderHAL::ms_uiState != 0x40) {
            Unk8003E0B0(0);
            Unk8003DA04(6, 1, 1, 0, 0);
            Unk8003E07C(1, 3, 0);
            Unk8003DFD0(1, 4, 5, 0xF);
            ASysShaderHAL::ms_uiState = 0x40;
        }
        break;
    case 2:
        if (ASysShaderHAL::ms_uiState != 0x80) {
            Unk8003E0B0(0);
            Unk8003DA04(6, 1, 1, 0, 0);
            Unk8003E07C(1, 3, 0);
            ASysShaderHAL::ms_uiState = 0x80;
        }
        break;
    case 4:
        if (ASysShaderHAL::ms_uiState != 0x100) {
            Unk8003E0B0(0);
            Unk8003DA04(6, 1, 1, 0, 0);
            Unk8003E07C(1, 3, 0);
            ASysShaderHAL::ms_uiState = 0x100;
        }
        break;
    case 5:
        if (ASysShaderHAL::ms_uiState != 0x200) {
            Unk8003E0B0(0);
            Unk8003DA04(6, 0x80, 1, 0, 0);
            Unk8003E07C(1, 3, 0);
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
    TRegMaterial *pRegMaterial = (TRegMaterial *)m_pMaterial->m_pRegMaterial;
    TRenderPacket *pPacket = pRegMaterial->AddRenderPacket(this);
    pPacket->SetModelViewMatrix(pContext->m_oModelViewMatrix);
    return TTRUE;
}

void ASysMeshHAL::Unlock(TUINT16 a_uiNumVertices, TUINT16 a_uiNumIndices)
{
    ASysMesh::Unlock(a_uiNumVertices, a_uiNumIndices);
}
