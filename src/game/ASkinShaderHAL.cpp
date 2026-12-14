// Unit 0x7F0489D4-0x7F04A5A8 (was game/Unk7F0489D4.cpp): the GameCube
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
#include "game/TUnk7F049C5C.h"
#include "game/AGUITextureFactory.h"

// The 0.2f the skin mesh's Render tests is a shared writable global in
// .sdata (sda21), not a literal: .rodata would give a lis/lfs pair.
extern TFLOAT lbl_801957BC __asm__("lbl_801957BC");

extern TUnk30 s_aSkinMatrices[] __asm__("lbl_800E9260");

extern TUnk30 s_aSkinEndMatrices[] __asm__("lbl_800EC230");

// What Render reads past TRenderPacket's 0x80 bytes, as the decompiled
// code has it so far.
struct ASkinRenderPacket : public TRenderPacket {
    TRegMaterial *m_pRegMaterial; // 0x80
    TINT32 m_aiUnk84[0xA];        // 0x84..0xAB
    TUINT8 m_aUnkAC[0x2];         // 0xAC..0xAD
    TUINT8 m_aUnkAE[0x2];         // 0xAE..0xAF
    ASkinMeshHAL *m_pSkinMesh;    // 0xB0
    TUnk7F049C5CBone *m_pBones;   // 0xB4
    TUnk7F049C5CTex *m_pSkin;     // 0xB8
};

TMatrix44 s_oSkinMatrix = TMatrix44::IDENTITY;

static const TFLOAT s_fLerp = 0.74f;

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
    m_pUnk9C = CreateMaterial("no_mat");
    m_pUnk9C->Create(ASkinMaterialHAL::BLENDMODE_DEFAULT);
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
    TFLOAT fFar = TUnk7F055728::ms_pSingleton->m_fUnk14;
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
    : m_pOrderTable(TNULL), m_iUnk60(0)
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

    if (m_iUnk60 != 0) {
        if (pLight0 != TNULL) {
            pLight0->Unk7F2B459C(0, 0);
            bLight0 = TTRUE;
            bLit = TTRUE;
            pLight0->Unk7F2B4AC8(1, 3);
            iNumStages = 2;
        }
        if (pLight1 != TNULL) {
            pLight1->Unk7F2B459C(0, 0);
            if (pLight0 != TNULL)
                pLight1->Unk7F2B4AC8(2, 3);
            else
                pLight1->Unk7F2B4AC8(1, 3);
            bLit = TTRUE;
            iNumStages++;
        }
    }

    TTexture *pTexture = m_pTextures[0];
    if (pTexture != TNULL) {
        Unk8003DC70(1);
        Unk8003DAD4(0, 0, 0, 4);
        Unk8003D640(0, 0);
        pTexture->Unk7F2B4AC8(0, 0);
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
        pTexture = (TTexture *)TUnk80196130::ms_pSingleton->m_iUnk8;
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

void TUnk7F049A14Entry::Unk7F049A14()
{
    for (TINT i = 0; i <= 9 && m_aUnk0C[i] != 0xFF; i++) {
        TUINT8 idx = m_aUnk0C[i];
        Unk8003E4B8(&s_aSkinMatrices[idx], i * 3);
        Unk8003E508(&s_aSkinEndMatrices[idx], i * 3);
    }
    Unk8003E2D0((TINT)(TUINT)m_pUnk00, (TINT)m_uiUnk04);
}

ASkinMeshHAL::ASkinMeshHAL()
    : m_pUnk20(TNULL)
{
}

TBOOL ASkinMeshHAL::Render()
{
    TRenderInterface *pRenderer = TRenderInterface::GetSingleton();
    TRenderContext *pContext = pRenderer->GetCurrentContext();

    // The original tests the shared 0.2f global, not a literal: it is in
    // .sdata (lbl_801957BC), reached with sda21.
    if (!(lbl_801957BC < pContext->m_fUnk3B0))
        return TTRUE;

    TRegMaterial *pReg = (TRegMaterial *)m_pMaterial->m_pRegMaterial;
    TRenderPacket *pPacket = pReg->AddRenderPacket(this);
    pPacket->SetModelViewMatrix(pContext->m_oModelViewMatrix);

    pPacket->m_uiUnk50 = (TUINT32)pContext->m_pCurrentSkeletonInstance;
    pPacket->m_oUnk58 = pContext->m_AmbientColor.AsVector3();
    pPacket->m_oUnk64 = pRenderer->m_LightColour.AsBasisVector3(BASISVECTOR_RIGHT);
    pPacket->m_oUnk70 = pRenderer->m_LightDirection.AsBasisVector3(BASISVECTOR_RIGHT);
    pPacket->m_auiUnk7C = (TUINT8)(TINT)(pContext->m_fUnk3B0 * 255.0f);

    s_oSkinMatrix = pContext->m_oWorldViewMatrix;
    return TTRUE;
}

void ASkinShaderHAL::Render(void *a_pRenderPacket)
{
    ASkinRenderPacket *pOriginal = (ASkinRenderPacket *)a_pRenderPacket;
    ASkinMaterialHAL *pMaterial = static_cast<ASkinMaterialHAL *>(pOriginal->m_pUnk54);
    ASkinMeshHAL *pMesh = pOriginal->m_pSkinMesh;
    TUnk7F049C5CTex *pSkin = pOriginal->m_pSkin;
    TRegMaterial *pReg = (TRegMaterial *)pMaterial->m_pRegMaterial;
    ASkinRenderPacket *pPacket = (ASkinRenderPacket *)pReg->AddRenderPacket(pMesh);
    pPacket->SetModelViewMatrix(TRenderInterface::GetSingleton()->GetCurrentContext()->m_oModelViewMatrix);

    Unk8003A2EC();
    Unk80039F8C();

    if (pMaterial->m_iUnk60 == 0) {
        if (pMaterial->m_Flags & 8)
            Unk8003E1E4(1, pPacket->m_auiUnk7C);
        else
            Unk8003E1E4(1, 0);
    }

    GXColor oColour;
    oColour.r = pPacket->m_auiUnk7C;
    oColour.g = 0xFF;
    oColour.b = 0xFF;
    oColour.a = 0;
    Unk8003D824(1, &oColour);

    GXColor oBlend;
    oBlend.r = (TUINT8)(TINT)(pPacket->m_oUnk58.x * 255.0f);
    oBlend.g = (TUINT8)(TINT)(pPacket->m_oUnk58.y * 255.0f);
    oBlend.b = (TUINT8)(TINT)(pPacket->m_oUnk58.z * 255.0f);

    TFLOAT oOther[3];
    oOther[0] = 0.47f;
    oOther[1] = 0.74f;
    oOther[2] = 0.47f;

    // The packet's three floats at 0x70 are a direction here, rotated into
    // view space.
    TVector3 vDir;
    TMatrix44::RotateVector(vDir, s_oSkinMatrix, pOriginal->m_oUnk70);
    vDir.x *= 1000000.0f;
    vDir.y = -vDir.y * 1000000.0f;
    vDir.z = -vDir.z * 1000000.0f;

    if (pMaterial->m_iUnk60 != 0) {
        TINT32 c0 = (TINT32)0x00FF0000, c1 = (TINT32)0xFF000000, o1Colour;
        Unk8003BC28(&oColour, &c0);
        Unk8003BC28(&o1Colour, &c1);
        Unk8003BC18(&o1Colour, vDir.x, vDir.y, vDir.z);
        Unk8003BC18(&oColour, 0.0f, 0.0f, 1000000.0f);
        Unk8003BC34(&oColour, 1);
        Unk8003BC34(&o1Colour, 2);
        TINT32 cAlpha = 0xFF000000 | (TINT32)oColour.r;
        Unk8003BCB0(0, &oColour);
        Unk8003BCB0(2, &oColour);
        Unk8003BCB0(1, &cAlpha);
        Unk8003BCB0(3, &oColour);
    } else {
        Unk8003BC28(&oColour, &oColour);
        Unk8003BC18(&oColour, vDir.x, vDir.y, vDir.z);
        Unk8003BC34(&oColour, 4);
        Unk8003BCB0(0, &oColour);
        Unk8003BCB0(2, &oColour);
        Unk8003BCB0(1, &oColour);
        Unk8003BCB0(3, &oColour);
    }

    Unk8003BD98(4, &oColour);
    Unk8003BD98(5, &oColour);
    Unk8003D824(1, &oColour);
    Unk8003972C();

    TUnk7F049C5CTex *pTex = pSkin->m_pUnk20;
    Unk80038EA4(0, 1);
    Unk80038EA4(9, pTex->m_bUnk1D);
    Unk80038EA4(0xA, pTex->m_bUnk1E);
    Unk80038EA4(0xD, pTex->m_bUnk1F);
    Unk80039764(0, 9, 1, 3, pTex->m_bUnk1C);
    Unk80039764(0, 0xA, 0, 1, 6);
    Unk80039764(0, 0xD, 1, 3, 8);
    Unk80039F48(9, pTex->m_iUnk00, 6);
    Unk80039F48(0xA, pTex->m_iUnk04, 3);
    Unk80039F48(0xD, pTex->m_iUnk08, 4);

    TUnk7F049C5CTable *pTable = pTex->m_pTable;
    TINT iNum = pTable->m_iCount;
    TUnk7F049C5CEntry *pEntries = pTable->m_pEntries;
    for (TINT i = 0; i < iNum; i++) {
        TUnk7F049C5CEntry *pEntry = &pEntries[i];
        TMatrix44 oMatrix;
        if (pEntry->m_auiBones[0] == 1) {
            oMatrix.Multiply(pPacket->m_oModelViewMatrix,
                             pPacket->m_pBones[pEntry->m_auiBones[1]].m_oTransform);
        } else {
            TMatrix44 oWeighted;
            oWeighted.Unk7F292D94(pPacket->m_pBones[pEntry->m_auiBones[1]].m_oTransform, pEntry->m_afWeights[0]);
            for (TINT j = 1; j < pEntry->m_auiBones[0]; j++) {
                TMatrix44 oTemp;
                oTemp.Unk7F292D94(pPacket->m_pBones[pEntry->m_auiBones[1 + j]].m_oTransform, pEntry->m_afWeights[1 + j]);
                oWeighted.Unk7F292CC4(oWeighted, oTemp);
            }
            oMatrix = pPacket->m_oModelViewMatrix * oWeighted;
        }
        Unk7F2BA4B0(&s_aSkinMatrices[i], &oMatrix);
        Unk8001FA6C(&s_aSkinMatrices[i], &oColour);
        TUnk30 &oOut = s_aSkinEndMatrices[i];
        oOut.m_af[0] = (TFLOAT)oColour.r;
        oOut.m_af[1] = (TFLOAT)oColour.g;
        oOut.m_af[2] = (TFLOAT)oColour.b;
        oOut.m_af[4] = (TFLOAT)oColour.a;
    }

    Unk80015744(s_aSkinMatrices, iNum * 0x30);
    Unk80015744(s_aSkinEndMatrices, iNum * 0x30);
    for (TINT i = 0; i < pTex->m_iUnk10; i++)
        pTex->m_pUnk0C[i].Unk7F049A14();
}

TBOOL ASkinMeshHAL::Unk7F04A264(TUnk7F049C5CTex *a_pData)
{
    Validate();
    m_pUnk20 = a_pData;

    // The original re-reads m_pUnk20 (not the argument) on every
    // iteration: the loop's base and count come from the member.
    for (TINT i = 0; i < m_pUnk20->m_iUnk10; i++) {
        TUnk7F049A14Entry *pEntry = &m_pUnk20->m_pUnk0C[i];
        Unk80015714(pEntry->m_pUnk00, pEntry->m_uiUnk04);
    }
    return TMesh::Create();
}

void ASkinMeshHAL::OnDestroy()
{
    ASkinMesh::OnDestroy();
}

inline TINT ASkinShaderHAL::AddLight(const TVector3 &, TFLOAT) { return -1; }

inline void ASkinShaderHAL::SetLight(TINT, const TVector3 &, TFLOAT) {}

inline void ASkinShaderHAL::RemoveLight(TINT) {}

inline void ASkinShaderHAL::Unk24() {}

inline TFLOAT ASkinShaderHAL::Unk25() { return 0.0f; }
