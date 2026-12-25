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
#include "game/TUnk7F0508F4.h"
#include "game/TUnk7F050A70.h"
#include "toshi/TTexture.h"
#include "game/AFXMaterial.h"
#include "game/AFXMesh.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AApplication.h"

static TMatrix44 s_aUnk800EF800 = TMatrix44::IDENTITY;

static TGXMatrix s_aUnk800EF8D0[0x500];

static TGXMatrix s_aUnk800FE8D0[0x500];

extern TINT lbl_80195820 __asm__("lbl_80195820");

extern TUINT8 g_pRenderer[] __asm__("g_pRenderer");

extern TFLOAT lbl_80195824 __asm__("lbl_80195824");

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
    Unk8003E07C(1, 3, 1);
    Unk8003DFD0(1, 4, 5, 0xF);
    Unk8003A67C();
    Unk80039F8C();
    m_oOpaqueOrderTable.Render();
    m_oAlphaOrderTable.Render();
    Unk8003E0B0(1);
}

void AFXShaderHAL::StartFlush()
{
    Unk8003E024(1);
    Unk8003E1E4(1, 0);
    Unk8003DA04(6, 0x80, 1, 0, 0);
    Unk8003E07C(1, 3, 1);
    Unk8003DFD0(1, 4, 5, 0xF);
    Unk8003DAD4(0, 0, 0, 4);
    Unk8003DAD4(1, 1, 1, 4);
    Unk8003DAD4(2, 2, 2, 4);
    if (lbl_80195820) {
        TRenderContext *pContext = TRenderInterface::GetSingleton()->GetCurrentContext();
        TFLOAT fOne = 1.0f;
        TVector4 oFogColour = pContext->m_FogColor;
        TFLOAT fStart = pContext->m_fFogDistanceStart;
        TFLOAT fEnd = pContext->m_fFogDistanceEnd;
        TFLOAT fFar = ARenderer::ms_pSingleton->m_fFogEnd;
        GXColor oColour = { (TUINT8)(oFogColour.x * 255.0f), (TUINT8)(oFogColour.y * 255.0f),
                            (TUINT8)(oFogColour.z * 255.0f), 0xFF };
        Unk8003DC98(2, fStart, fEnd, fOne, fFar, oColour);
        Unk8003DEAC(0, 0, 0);
    }
}

void AFXShaderHAL::EndFlush()
{
    GXColor oColour = { 0, 0, 0, 0 };
    Unk8003DC98(0, 0.0f, 1.0f, 0.1f, 1.0f, oColour);
    Unk8003E024(1);
    Unk8003E07C(1, 3, 1);
    Unk8003E0B0(1);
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

void AFXMaterialHAL::SetUVMode(TINT a_iUnk)
{
    m_iUVMode = a_iUnk;
}

void AFXMaterialHAL::SetUVOffset(TFLOAT a_fUnk0, TINT a_iIndex, TFLOAT a_fUnk1)
{
    m_aUVOffsets[a_iIndex].x = a_fUnk0;
    m_aUVOffsets[a_iIndex].y = a_fUnk1;
}

void AFXMaterialHAL::SetUVWrap(TINT a_iIndex, TINT a_iUnk)
{
    m_aUVWrap[a_iIndex] = a_iUnk;
}

void AFXMaterialHAL::PreRender()
{
    TTexture *pTexture1 = m_pTextures[1];
    TTexture *pTexture = m_pTextures[0];

    if (pTexture1 == TNULL && m_fFade <= 0.0f) {
        Unk8003D640(0, 0);
        pTexture->Bind(0, 0);
    } else {
        TINT iFade = (TINT)(m_fFade * 255.0f);
        GXColor oFade = { (TUINT8)iFade, (TUINT8)iFade, (TUINT8)iFade, (TUINT8)iFade };
        Unk8003D824(1, oFade);
        pTexture->Bind(0, 0);
        pTexture1->Bind(1, 0);
        Unk8003D640(0, 0);
        Unk8003D640(1, 0);
        Unk8003D640(2, 0);
        Unk8003DC70(3);
        Unk8003D6CC(0, 0xF, 0xF, 0xF, 8);
        Unk8003D754(0, 0, 0, 0, 1, 0);
        Unk8003D6CC(1, 0, 8, 2, 0xF);
        Unk8003D754(1, 0, 0, 0, 1, 0);
        Unk8003D6CC(2, 0xF, 0, 0xA, 0xF);
        Unk8003D754(2, 0, 0, 0, 1, 0);
        Unk8003D710(0, 7, 7, 7, 4);
        Unk8003D7BC(0, 0, 0, 0, 1, 0);
        Unk8003D710(1, 0, 4, 1, 7);
        Unk8003D7BC(1, 0, 0, 0, 1, 0);
        Unk8003D710(2, 7, 0, 5, 7);
        Unk8003D7BC(2, 0, 0, 0, 1, 0);
    }

    Unk8003BE80(1);
    switch (m_iUVMode) {
    case 0:
        Unk8003BEBC(0, 0, 0, 1, 1, 0, 2);
        Unk8003BEBC(2, 1, 0, 1, 1, 2, 2);
        break;
    case 1:
        Unk8003BEBC(0, 1, 0, 0, 1, 2, 2);
        Unk8003BEBC(2, 1, 0, 0, 1, 2, 2);
        break;
    case 2:
        break;
    }

    TBOOL bAlpha = TTRUE;
    if (!(m_Flags & 8))
        bAlpha = TFALSE;
    if (bAlpha) {
        Unk8003BEBC(0, 0, 1, 1, 1, 0, 2);
        Unk8003BEBC(2, 0, 1, 1, 1, 0, 2);
    }

    if (m_aUVWrap[0] == 0) {
        Unk8003A21C(1);
        Unk80039F9C(0, 1, 4, 0x3C, 0, 0x7D);
    } else {
        TFLOAT afMatrix[3][4];
        // DEADLOCAL: 48 bytes of the original's frame that no instruction
        // touches; the function matches only with an unused local here. Its
        // type and name are guesses.
        TVector4 vUnused1;
        TVector4 vUnused2;
        TVector4 vUnused3;
        Unk8001FB64(&afMatrix[0][0], m_aUVOffsets[0].x, m_aUVOffsets[0].y, 0.0f);
        Unk8003E58C(&afMatrix[0][0], 0x1E, 1);
        Unk8003A21C(1);
        Unk80039F9C(0, 1, 4, 0x1E, 0, 0x7D);
    }

    if (m_iUnk4C != 0)
        Unk8003AD0C(1);
    else
        Unk8003AD0C(0);
    Unk8003DAD4(0, 0, 0, 4);

    switch (m_eBlendMode) {
    case 0:
        if (pTexture != TNULL) {
            if (pTexture->GetGXFormat() == 5 || pTexture->GetGXFormat() == 6 || pTexture->GetGXFormat() == 14 ||
                ((pTexture->GetGXFormat() == 8 || pTexture->GetGXFormat() == 9) && (pTexture->GetGXTlutFormat() == 2 || pTexture->GetGXTlutFormat() == 0))) {
                Unk8003E0B0(0);
                Unk8003AD0C(0);
                Unk8003DA04(6, 0x80, 1, 0, 0);
                Unk8003E07C(1, 3, 1);
                return;
            }
        }
        Unk8003E0B0(1);
        return;
    case 4:
        Unk8003E0B0(0);
        Unk8003DA04(6, 1, 1, 0, 0);
        Unk8003E07C(1, 3, 0);
        Unk8003DFD0(1, 4, 1, 0xF);
        return;
    case 1:
        Unk8003E0B0(0);
        Unk8003DA04(6, 1, 1, 0, 0);
        Unk8003E07C(1, 3, 0);
        Unk8003DFD0(1, 4, 5, 0xF);
        return;
    case 2:
        Unk8003E0B0(0);
        Unk8003DA04(6, 1, 1, 0, 0);
        Unk8003E07C(1, 3, 0);
        Unk8003DFD0(1, 4, 5, 0xF);
        return;
    case 3:
        Unk8003E0B0(0);
        Unk8003DA04(6, 0x80, 1, 0, 0);
        Unk8003E07C(1, 3, 0);
        return;
    case 5:
        Unk8003E0B0(0);
        Unk8003DA04(6, 0x80, 1, 0, 0);
        Unk8003E07C(1, 3, 0);
        return;
    default:
        Unk8003E0B0(0);
        Unk8003DA04(6, 0x80, 1, 0, 0);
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
        Unk8003E4B8(&s_aUnk800EF8D0[b], i * 3);
        Unk8003E508(&s_aUnk800FE8D0[b], i * 3);
    }
    Unk8003E2D0(p->m_iDisplayList, p->m_iDisplayListSize);
}

AFXMeshHAL::AFXMeshHAL()
{
    m_pMeshData = TNULL;
}

TBOOL AFXMeshHAL::Render()
{
    TRenderInterface *pRenderer = TRenderInterface::GetSingleton();
    TRenderContext *pContext = pRenderer->GetCurrentContext();
    if (lbl_80195824 >= pContext->m_fAlphaBlend)
        return TTRUE;

    TRegMaterial *pReg = (TRegMaterial *)m_pMaterial->m_pRegMaterial;
    TRenderPacket *pPacket = pReg->AddRenderPacket(this);
    pPacket->SetModelViewMatrix(pContext->m_oModelViewMatrix);
    pPacket->m_uiSkeletonInstance = (TUINT32)pContext->m_pCurrentSkeletonInstance;
    pPacket->SetAmbientColour(pContext->m_AmbientColor.AsVector3());
    pPacket->SetLightColour(pRenderer->m_LightColour.AsBasisVector3(BASISVECTOR_RIGHT));
    pPacket->SetLightDirection(pRenderer->m_LightDirection.AsBasisVector3(BASISVECTOR_RIGHT));
    pPacket->SetAlpha(pContext->m_fAlphaBlend);
    s_aUnk800EF800 = pContext->m_oWorldViewMatrix;
    return TTRUE;
}

void AFXShaderHAL::Render(void *a_pRenderPacket)
{
    TRenderPacket *pPacket = (TRenderPacket *)a_pRenderPacket;
    Unk8003A2EC();
    Unk80039F8C();

    TBOOL bAlpha = TTRUE;
    AFXMeshHAL *pMesh = (AFXMeshHAL *)pPacket->m_pMesh;
    if (!(pPacket->m_pMaterial->m_Flags & 8))
        bAlpha = TFALSE;
    if (bAlpha)
        Unk8003E1E4(1, pPacket->m_ucAlpha);
    else
        Unk8003E1E4(1, 0);

    // A local static, not a literal: its .rodata word comes before the
    // 255.0f below, and its address is loaded here, ahead of the first call.
    static const TFLOAT s_fDistance = 1000000.0f;
    GXColor oWhite = { 0xFF, 0xFF, 0xFF, pPacket->m_ucAlpha };
    Unk8003BD98(4, oWhite);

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
    TMatrix44::RotateVector(vViewDir, s_aUnk800EF800, pPacket->m_oLightDirection);
    vViewDir.x = vViewDir.x * s_fDistance;
    vViewDir.y = -(vViewDir.y * s_fDistance);
    vViewDir.z = -(vViewDir.z * s_fDistance);

    Unk8003BC18(&oScratch.oLight, vViewDir.x, vViewDir.y, vViewDir.z);
    Unk8003BC28(&oScratch.oLight, oLight);
    Unk8003BC34(&oScratch.oLight, 1);
    Unk8003BCB0(0, oAmbient);
    Unk8003BCB0(2, oWhite);
    Unk8003BD98(4, oWhite);

    AFXMeshData *pData = (AFXMeshData *)pMesh->m_pMeshData;
    Unk8003972C();
    Unk80038EA4(0, 1);
    Unk80038EA4(9, pData->m_iPositionStride);
    Unk80038EA4(0xA, pData->m_iColourStride);
    Unk80038EA4(0xB, pData->m_iNormalStride);
    Unk80038EA4(0xD, pData->m_iUVStride);
    Unk80039764(0, 9, 1, 3, pData->m_iPositionFraction);
    Unk80039764(0, 0xA, 0, 1, 6);
    Unk80039764(0, 0xB, 1, 3, 0);
    Unk80039764(0, 0xD, 1, 3, 8);
    Unk80039F48(9, (const void *)pData->m_iPositions, 6);
    Unk80039F48(0xA, (const void *)pData->m_iColours, 3);
    Unk80039F48(0xB, (const void *)pData->m_iNormals, 2);
    Unk80039F48(0xD, (const void *)pData->m_iUVs, 4);

    const TMatrix44 &rModelView = pPacket->m_oModelViewMatrix;
    TSkeletonInstance *pSkeleton = (TSkeletonInstance *)pPacket->m_uiSkeletonInstance;
    TINT iNumBones = pSkeleton->m_pSkeleton->m_iBoneCount;
    for (TINT i = 0; i < iNumBones; i++) {
        TMatrix44 oMatrix;
        oMatrix.Multiply(rModelView, pSkeleton->m_pBones[i].m_Transform);
        MakeGXMatrix(&s_aUnk800EF8D0[i], &oMatrix);
        Unk8001FA6C(&s_aUnk800EF8D0[i], &oScratch.oInverse);
        for (TINT j = 0; j < 3; j++)
            for (TINT k = 0; k < 3; k++)
                s_aUnk800FE8D0[i].m_af[j][k] = oScratch.oInverse.m_af[k][j];
    }

    Unk80015744(s_aUnk800EF8D0, iNumBones * 0x30);
    Unk80015744(s_aUnk800FE8D0, iNumBones * 0x30);
    for (TINT i = 0; i < pData->m_iCount; i++)
        LoadMatrices(&pData->m_pNodes[i]);
}

TBOOL AFXMeshHAL::Create(void *a_pUnk)
{
    Validate();
    m_pMeshData = a_pUnk;
    TINT i = 0;
    TINT count = ((AFXMeshData *)m_pMeshData)->m_iCount;
    if (i < count) {
        do {
            AFXMeshData *pData = (AFXMeshData *)m_pMeshData;
            ADisplayListNode *pNode = &pData->m_pNodes[i];
            Unk80015714((void *)pNode->m_iDisplayList, (unsigned int)pNode->m_iDisplayListSize);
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
