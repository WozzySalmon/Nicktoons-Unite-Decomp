// Unit 0x7F0489D4-0x7F04A5A8 (was game/ASkinShaderHAL.cpp): the GameCube
// skin shader, material and mesh (include/game/ASkinShaderHAL.h,
// ASkinMaterialHAL.h and ASkinMeshHAL.h).
#include <new>
#include "toshi/TTextureFactory.h"
#include "dolphin/gx.h"
#include "game/AApplication.h"
#include "toshi/TTexture.h"
#include "toshi/TRenderPacket.h"
#include "game/ASkinShaderHAL.h"
#include "game/ASkinMaterialHAL.h"
#include "game/ASkinMeshHAL.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TRenderContext.h"
#include "game/ASkinMeshData.h"
#include "game/AGUITextureFactory.h"
#include "toshi/TSkeleton.h"

// The 0.2f the skin mesh's Render tests is a shared writable global in
// .sdata (sda21), not a literal: .rodata would give a lis/lfs pair.
extern TFLOAT g_fTwoPassAlphaSkin __asm__("g_fTwoPassAlphaSkin");

extern TGXMatrix s_aSkinMatrices[] __asm__("s_aSkinMatrices");

extern TGXMatrix s_aSkinEndMatrices[] __asm__("s_aSkinEndMatrices");

TMatrix44 s_oSkinMatrix = TMatrix44::IDENTITY;

// The skin render's light distance and two light colours: shared writable
// globals in .sdata (sda21 loads), not literals.
extern TFLOAT s_fLightDistance __asm__("s_fLightDistance");
extern GXColor s_oLight1Colour __asm__("s_oLight1Colour");
extern GXColor s_oLight0Colour __asm__("s_oLight0Colour");

TDEFINE_CLASS(ASkinShaderHAL, ASkinShader, 0x10000, 16);

TDEFINE_CLASS(ASkinMaterialHAL, ASkinMaterial, 0x10000, 4);

TDEFINE_CLASS(ASkinMeshHAL, ASkinMesh, 0x10000, 4);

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
    Unk8003E07C(1, 3, 1);
    Unk8003DFD0(1, 4, 5, 0xF);
    (&m_oTable0)[0].Render();
    (&m_oTable0)[3].Render();
    (&m_oTable0)[1].Render();
    Unk8003E0B0(1);
}

void ASkinShaderHAL::StartFlush()
{
    Unk8003E1E4(1, 0);
    Unk8003E07C(1, 3, 1);
    Unk8003DFD0(1, 4, 5, 0xF);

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
    Unk8003DC98(2, fStart, fEnd, fNear, fFar, colour);
    Unk8003DEAC(0, 0, 0);
}

void ASkinShaderHAL::EndFlush()
{
    GXColor oColour = { 0, 0, 0, 0 };
    Unk8003DC98(0, 0.0f, 1.0f, 0.1f, 1.0f, oColour);
    Unk8003DAD4(0, 0, 0, 4);
    Unk8003DAD4(1, 1, 1, 4);
    Unk8003DAD4(2, 2, 2, 4);
    Unk8003E024(1);
    Unk8003E07C(1, 3, 1);
    Unk8003E0B0(1);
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
    TTexture **ppTextures = m_pTextures;
    TTexture *pLight0 = ppTextures[1];
    TTexture *pLight1 = ppTextures[2];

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

    TTexture *pTexture = m_pTextures[0];
    if (pTexture != TNULL) {
        Unk8003DC70(1);
        Unk8003DAD4(0, 0, 0, 4);
        Unk8003D640(0, 0);
        pTexture->Bind(0, 0);
        if (bLit) {
            Unk8003A21C(2);
            Unk80039F9C(0, 1, 4, 0x3C, 0, 0x7D);
            Unk80039F9C(1, 0xA, 0x13, 0x3C, 0, 0x7D);
            Unk8003DC70((TUINT8)iNumStages);
            Unk8003D640(0, 3);
            Unk8003D640(1, 3);
            Unk8003D640(2, 3);
            Unk8003DAD4(0, 0, 0, 0xFF);
            Unk8003DAD4(1, 1, 1, 0xFF);
            Unk8003DAD4(2, 1, 2, 0xFF);
        }
        else {
            Unk8003A21C(1);
            Unk80039F9C(0, 1, 4, 0x3C, 0, 0x7D);
        }
    }
    else {
        pTexture = (TTexture *)TTextureFactoryHALView::ms_pSingleton->m_iDefaultTexture;
    }

    if (bLit) {
        Unk8003D6CC(0, 0xF, 0xF, 0xF, 8);
        Unk8003D754(0, 0, 0, 0, 1, 0);
        Unk8003D710(0, 7, 7, 7, 1);
        Unk8003D7BC(0, 0, 0, 0, 1, 0);
        if (bLight0) {
            Unk8003D6CC(1, 0xF, 8, 0xC, 0);
            Unk8003D754(1, 1, 0, 0, 1, 0);
            Unk8003D710(1, 7, 7, 7, 1);
            Unk8003D6CC(2, 0xF, 8, 0xC, 0);
            Unk8003D754(2, 0, 0, 0, 1, 0);
            Unk8003D710(2, 7, 7, 7, 1);
            Unk8003D7BC(2, 0, 0, 0, 1, 0);
        }
        else {
            Unk8003D6CC(1, 0xF, 8, 0xC, 0);
            Unk8003D754(1, 0, 0, 0, 1, 0);
            Unk8003D710(1, 7, 7, 7, 6);
            Unk8003D7BC(1, 0, 0, 0, 1, 0);
        }
    }

    if (bLit) {
        Unk8003BE80(1);
        Unk8003BEBC(0, 1, 0, 0, 3, 2, 2);
        Unk8003BEBC(2, 0, 0, 0, 2, 2, 2);
        Unk8003BEBC(1, 0, 0, 0, 0, 2, 2);
        Unk8003BEBC(3, 0, 0, 0, 0, 2, 2);
    }
    else {
        Unk8003BE80(1);
        Unk8003BEBC(0, 1, 0, 0, 4, 2, 2);
        Unk8003BEBC(2, 0, 0, 0, 2, 2, 2);
    }
    Unk8003AD0C(1);
    Unk8003E024(1);
    Unk8003DA04(6, 0x80, 1, 0, 0);
    Unk8003DFD0(1, 4, 5, 0xF);

    switch (m_eBlendMode) {
    case 0:
        Unk8003E0B0(1);
        if (pTexture != TNULL &&
            (pTexture->GetGXFormat() == 5 || pTexture->GetGXFormat() == 6 || pTexture->GetGXFormat() == 14 ||
             ((pTexture->GetGXFormat() == 8 || pTexture->GetGXFormat() == 9) &&
              (pTexture->GetGXTlutFormat() == 2 || pTexture->GetGXTlutFormat() == 0)))) {
            Unk8003E0B0(0);
            Unk8003AD0C(0);
            Unk8003DA04(6, 0x7F, 1, 0, 0);
            Unk8003E07C(1, 3, 1);
            Unk8003DFD0(1, 4, 5, 0xF);
        }
        else {
            Unk8003E0B0(1);
        }
        break;
    case 9:
        Unk8003E0B0(0);
        Unk8003AD0C(1);
        Unk8003DA04(6, 0x80, 1, 0, 0);
        Unk8003E07C(1, 3, 1);
        Unk8003DFD0(0, 4, 5, 0xF);
        Unk8003E024(0);
        // fall through
    case 5:
    case 7:
        Unk8003E0B0(0);
        Unk8003DA04(6, 1, 1, 0, 0);
        Unk8003DFD0(1, 4, 1, 0xF);
        break;
    case 1:
    case 2:
        Unk8003E0B0(0);
        Unk8003AD0C(0);
        Unk8003DA04(6, 0, 1, 0, 0);
        Unk8003E07C(1, 3, 0);
        Unk8003DFD0(1, 4, 5, 0xF);
        break;
    case 3:
        Unk8003E0B0(0);
        Unk8003DA04(6, 1, 1, 0, 0);
        Unk8003E07C(1, 3, 1);
        Unk8003AD0C(0);
        Unk8003DFD0(1, 4, 5, 0xF);
        Unk8003D710(0, 7, 4, 1, 7);
        Unk8003D7BC(0, 0, 0, 0, 1, 0);
        break;
    case 4:
    case 6:
    case 8:
        Unk8003E0B0(0);
        Unk8003DA04(6, 1, 1, 0, 0);
        Unk8003E07C(1, 3, 0);
        break;
    default:
        Unk8003E0B0(0);
        Unk8003E07C(1, 3, 1);
        Unk8003DA04(6, 0x80, 1, 0, 0);
        break;
    }
    if (m_iUnk5C == 3)
        Unk8003AD0C(1);
}

void ASkinMaterialHAL::PostRender()
{
    Unk8003E07C(1, 3, 1);
    Unk8003DFD0(1, 4, 5, 0xF);
    Unk8003DA04(6, 0xA, 1, 0, 0);
    Unk8003E024(1);
}

void ASkinSubMesh::Render()
{
    for (TINT i = 0; i <= 9 && m_auiBones[i] != 0xFF; i++) {
        TUINT8 idx = m_auiBones[i];
        Unk8003E4B8(&s_aSkinMatrices[idx], i * 3);
        Unk8003E508(&s_aSkinEndMatrices[idx], i * 3);
    }
    Unk8003E2D0((TINT)(TUINT)m_pDisplayList, (TINT)m_uiDisplayListSize);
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

    TRegMaterial *pReg = (TRegMaterial *)m_pMaterial->m_pRegMaterial;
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

    Unk8003A2EC();
    Unk80039F8C();

    ASkinMaterialHAL *pMaterial = static_cast<ASkinMaterialHAL *>(pPacket->m_pMaterial);
    ASkinMeshHAL *pMesh = static_cast<ASkinMeshHAL *>(pPacket->m_pMesh);

    if (pMaterial->m_iMultiTexture == 0) {
        TBOOL bAlpha = TTRUE;
        if (!(pMaterial->m_Flags & 8))
            bAlpha = TFALSE;
        if (bAlpha)
            Unk8003E1E4(1, pPacket->m_ucAlpha);
        else
            Unk8003E1E4(1, 0);
    }

    {
        GXLightObj oLight0;
        GXLightObj oLight1;
        GXLightObj oLight2;

        GXColor oColour = { 0xFF, 0xFF, 0xFF, pPacket->m_ucAlpha };
        Unk8003D824(1, oColour);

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
            Unk8003BC28(&oLight0, s_oLight0Colour);
            Unk8003BC28(&oLight1, s_oLight1Colour);
            Unk8003BC18(&oLight1, vDir.x, vDir.y, vDir.z);
            Unk8003BC18(&oLight0, 0.0f, 0.0f, s_fLightDistance);
            Unk8003BC34(&oLight0, 1);
            Unk8003BC34(&oLight1, 2);
            GXColor oBlack = { 0, 0, 0, pPacket->m_ucAlpha };
            Unk8003BCB0(0, oBlack);
            Unk8003BCB0(2, oColour);
            Unk8003BCB0(1, oBlack);
            Unk8003BCB0(3, oColour);
        } else {
            Unk8003BC28(&oLight2, oLightColour);
            Unk8003BC18(&oLight2, vDir.x, vDir.y, vDir.z);
            Unk8003BC34(&oLight2, 4);
            Unk8003BCB0(0, oAmbient);
            Unk8003BCB0(2, oColour);
            Unk8003BCB0(1, oAmbient);
            Unk8003BCB0(3, oColour);
        }

        Unk8003BD98(4, oColour);
        Unk8003BD98(5, oColour);
        Unk8003D824(1, oColour);
    }
    Unk8003972C();

    ASkinMeshData *pTex = pMesh->m_pMeshData;
    Unk80038EA4(0, 1);
    Unk80038EA4(9, pTex->m_bPositionStride);
    Unk80038EA4(0xA, pTex->m_bNormalStride);
    Unk80038EA4(0xD, pTex->m_bUVStride);

    ASkinMeshData *pData = pMesh->m_pMeshData;
    Unk80039764(0, 9, 1, 3, pData->m_bPositionFraction);
    Unk80039764(0, 0xA, 0, 1, 6);
    Unk80039764(0, 0xD, 1, 3, 8);
    Unk80039F48(9, pData->m_iPositions, 6);
    Unk80039F48(0xA, pData->m_iNormals, 3);
    Unk80039F48(0xD, pData->m_iUVs, 4);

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
        Unk8001FA6C(&s_aSkinMatrices[i], &oInverse);
        for (TINT k = 0; k < 3; k++)
            for (TINT m = 0; m < 3; m++)
                s_aSkinEndMatrices[i].m_af[k][m] = oInverse.m_af[m][k];
    }

    Unk80015744(s_aSkinMatrices, iNum * 0x30);
    Unk80015744(s_aSkinEndMatrices, iNum * 0x30);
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
        Unk80015714(pEntry->m_pDisplayList, pEntry->m_uiDisplayListSize);
    }
    return TMesh::Create();
}

void ASkinMeshHAL::OnDestroy()
{
    ASkinMesh::OnDestroy();
}
