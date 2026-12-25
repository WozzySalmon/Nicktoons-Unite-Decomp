// Unit 0x7F04D634-0x7F04EA24: the GameCube world shader, its material and
// its mesh (include/game/AWorldShaderHAL.h).

#include <new>
// Nothing here uses it, but the original's .rodata has TRenderName.h's two
// strings and the two HAL names after "bad_alloc", so the file includes it
// or a header that does.
#include "toshi/TTextureFactory.h"
#include "toshi/TTextureResourceHAL.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TOrderTable.h"
#include "toshi/TMutex.h"
#include "toshi/TMemory.h"
#include "dolphin/gx.h"
#include "game/AApplication.h"
#include "game/ASysMesh.h"
#include "game/AWorldShaderHAL.h"
#include "game/AWorldMeshData.h"
#include "toshi/TRenderPacket.h"

TPlane g_aObjectFrustum[6];
extern TMutex *g_pWorldShaderMutex;
extern TINT g_iWorldTextureChanged;
extern TINT g_iWorldRenderState;
extern TINT g_iWorldForceStateReset;
extern TINT g_iUntexturedBlend0;
extern TINT g_iUntexturedBlend1;
extern TINT g_iUntexturedBlend2;
extern TINT g_iUntexturedBlend3;
extern TINT lbl_80195808;

TClass *AWorldShaderHAL::GetClass() const { return &ms_oClass; }
TObject *AWorldShaderHAL::CreateTObject() { return new AWorldShaderHAL(); }
TObject *AWorldShaderHAL::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AWorldShaderHAL(); }

TClass AWorldShaderHAL::ms_oClass("AWorldShaderHAL", &AWorldShader::ms_oClass, AWorldShaderHAL::CreateTObject,
                                  AWorldShaderHAL::CreateTObjectInPlace, AWorldShaderHAL::InitialiseClass,
                                  AWorldShaderHAL::DeinitialiseClass, 0x10000, sizeof(AWorldShaderHAL), 4);

TDEFINE_CLASS(AWorldMaterialHAL, AWorldMaterial, 0x10000, 4);
TDEFINE_CLASS(AWorldMeshHAL, AWorldMesh, 0x10000, 4);

void AWorldShaderHAL::InitialiseClass()
{
    g_pWorldShaderMutex = (TMutex *)TMalloc(0x18, TNULL, TNULL, -1);
    g_pWorldShaderMutex->Create();
}

void AWorldShaderHAL::DeinitialiseClass()
{
    g_pWorldShaderMutex->Destroy();
    TFree(g_pWorldShaderMutex);
}

AWorldShaderHAL::AWorldShaderHAL()
{
}

AWorldShaderHAL::~AWorldShaderHAL()
{
}

TBOOL AWorldShaderHAL::Create()
{
    TMutexLock oLock(g_pWorldShaderMutex);

    m_oOpaqueOrderTable.Create(this, -2000);
    m_oAlphaOrderTable.Create(this, 100);
    m_oAdditiveOrderTable.Create(this, 110);
    m_oLateOrderTable.Create(this, 150);

    m_uiUnk70 = 0;
    Validate();
    TShader::Create();
    m_pNoMaterial = CreateMaterial("no_mat");
    m_pNoMaterial->Create(0);
    return TTRUE;
}

void AWorldShaderHAL::OnDestroy()
{
    TMutexLock oLock(g_pWorldShaderMutex);
    TShader::OnDestroy();
}

AWorldMesh *AWorldShaderHAL::CreateMesh(const TCHAR *a_szName)
{
    TMutexLock oLock(g_pWorldShaderMutex);
    AWorldMeshHAL *pMesh = new AWorldMeshHAL();
    pMesh->m_pOwnerShader = this;
    return pMesh;
}

AWorldMaterial *AWorldShaderHAL::CreateMaterial(const TCHAR *a_szName)
{
    TMutexLock oLock(g_pWorldShaderMutex);
    AWorldMaterialHAL *pMaterial = new AWorldMaterialHAL();
    pMaterial->m_pShader = this;
    return pMaterial;
}

void AWorldShaderHAL::Flush()
{
    TMutexLock oLock(g_pWorldShaderMutex);
    TRenderInterface::GetSingleton()->GetCurrentContext();
    GXSetZMode(1, 3, 1);
    GXSetBlendMode(1, 4, 5, 0xF);
    m_oOpaqueOrderTable.Render();
    m_oAlphaOrderTable.Render();
    GXSetZCompLoc(1);
}

void AWorldShaderHAL::StartFlush()
{
    g_iWorldRenderState = 1;
    GXSetDstAlpha(1, 0);
    GXSetZMode(1, 3, 1);
    GXSetBlendMode(1, 4, 5, 0xF);
    GXSetNumChans(1);
    GXSetChanCtrl(0, 0, 0, 1, 1, 0, 2);
    GXSetChanCtrl(2, 0, 1, 1, 0, 0, 2);
    GXSetCullMode(1);
    GXSetZMode(1, 3, 1);
    GXSetCurrentMtx(0);

    TRenderContext *pContext = TRenderInterface::GetSingleton()->GetCurrentContext();
    TVector4 oFog = pContext->m_FogColor;
    TFLOAT fStart = pContext->m_fFogDistanceStart;
    TFLOAT fEnd = pContext->m_fFogDistanceEnd;
    const TFLOAT fNear = 1.0f;
    TFLOAT fFar = ARenderer::ms_pSingleton->m_fFogEnd;
    GXColor oColour = { (TUINT8)(oFog.x * 255.0f), (TUINT8)(oFog.y * 255.0f), (TUINT8)(oFog.z * 255.0f), 0xFF };

    GXSetFog(2, fStart, fEnd, fNear, fFar, oColour);
    GXSetFogRangeAdj(0, 0, 0);
}

void AWorldShaderHAL::EndFlush()
{
    GXSetClipMode(0);
    GXColor oColour = { 0, 0, 0, 0 };
    GXSetFog(0, 0.0f, 1.0f, 0.1f, 1.0f, oColour);
    GXColor oColour2 = { 0xFF, 0xFF, 0xFF, 0xFF };
    GXSetTevColor(1, oColour2);
    GXSetColorUpdate(1);
    GXSetZMode(1, 3, 1);
    GXSetBlendMode(1, 4, 5, 0xF);
    GXSetZCompLoc(1);
}

AWorldMaterialHAL::AWorldMaterialHAL()
{
    m_pOrderTable = TNULL;
}

TBOOL AWorldMaterialHAL::Create(BLENDMODE a_eBlendMode)
{
    SetBlendMode(a_eBlendMode);
    return AWorldMaterial::Create(a_eBlendMode);
}

void AWorldMaterialHAL::OnDestroy()
{
    SetOrderTable(TNULL);
    TMaterial::OnDestroy();
}

void AWorldMaterialHAL::SetOrderTable(TOrderTable *a_pOrderTable, TINT a_iUnk)
{
    if (a_pOrderTable != m_pOrderTable) {
        if (m_pOrderTable != TNULL) {
            m_pOrderTable->DeregisterMaterial(m_pRegMaterial);
        }
        if (a_pOrderTable != TNULL)
            a_pOrderTable->RegisterMaterial(this);
        m_pOrderTable = a_pOrderTable;
    }
}

void AWorldMaterialHAL::SetBlendMode(BLENDMODE a_eBlendMode)
{
    TINT iMode = a_eBlendMode;

    switch (iMode) {
    case 0:
        SetOrderTable(&((AWorldShaderHAL *)AWorldShader::GetSingleton())->m_oOpaqueOrderTable);
        break;
    case 1:
        SetOrderTable(&((AWorldShaderHAL *)AWorldShader::GetSingleton())->m_oAlphaOrderTable);
        break;
    case 2:
        SetOrderTable(&((AWorldShaderHAL *)AWorldShader::GetSingleton())->m_oAdditiveOrderTable);
        break;
    case 3:
        SetOrderTable(&((AWorldShaderHAL *)AWorldShader::GetSingleton())->m_oAlphaOrderTable);
        break;
    case 4:
        SetOrderTable(&((AWorldShaderHAL *)AWorldShader::GetSingleton())->m_oAlphaOrderTable);
        break;
    case 5:
        SetOrderTable(&((AWorldShaderHAL *)AWorldShader::GetSingleton())->m_oAlphaOrderTable);
        break;
    case 6:
        SetOrderTable(&((AWorldShaderHAL *)AWorldShader::GetSingleton())->m_oLateOrderTable);
        break;
    }
    AWorldMaterial::SetBlendMode(iMode);
}

void AWorldMaterialHAL::PreRender()
{
    TTextureResourceHAL *pTexture = m_pTextures[0];

    g_iWorldTextureChanged = 0;
    GXSetNumTevStages(1);
    GXSetTevOp(0, 0);
    GXSetTevOrder(0, 0, 0, 4);
    pTexture->Bind(0, 0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    if (g_iWorldForceStateReset != 0)
        g_iWorldRenderState = 1;

    switch (m_eBlendMode) {
    case 0: {
        if (pTexture != TNULL) {
            if (pTexture->GetGXFormat() == 5 || pTexture->GetGXFormat() == 6 || pTexture->GetGXFormat() == 14 ||
                ((pTexture->GetGXFormat() == 8 || pTexture->GetGXFormat() == 9) &&
                 (pTexture->GetGXTlutFormat() == 2 || pTexture->GetGXTlutFormat() == 0))) {
                if (g_iWorldRenderState != 2) {
                    GXSetZCompLoc(0);
                    GXSetAlphaCompare(4, 0x7F, 1, 0, 0);
                    g_iWorldRenderState = 2;
                }
            } else if (g_iWorldRenderState != 8) {
                GXSetZCompLoc(1);
                g_iWorldRenderState = 8;
            }
        } else if (g_iWorldRenderState != 4) {
            GXSetZCompLoc(1);
            g_iWorldRenderState = 4;
        }
        if (g_iUntexturedBlend0 != 0)
            GXSetTevOrder(0, 0xFF, 0xFF, 4);
        return;
    }
    case 4:
        if (g_iWorldRenderState != 0x10) {
            GXSetZCompLoc(0);
            GXSetAlphaCompare(6, 1, 1, 0, 0);
            GXSetZMode(1, 3, 0);
            GXSetBlendMode(1, 4, 5, 0xF);
            g_iWorldRenderState = 0x10;
        }
        return;
    case 1: {
        if (g_iWorldRenderState != 0x20) {
            GXSetZCompLoc(0);
            GXSetAlphaCompare(6, 1, 1, 0, 0);
            GXSetZMode(1, 3, 0);
            GXSetCullMode(0);
            GXSetBlendMode(1, 4, 5, 0xF);
            TINT iFlag = g_iUntexturedBlend1;
            g_iWorldRenderState = 0x20;
            if (iFlag != 0)
                GXSetTevOrder(0, 0xFF, 0xFF, 4);
        }
        return;
    }
    case 2: {
        if (g_iWorldRenderState != 0x40) {
            GXSetZCompLoc(0);
            GXSetAlphaCompare(6, 1, 1, 0, 0);
            GXSetZMode(1, 3, 1);
            GXSetCullMode(0);
            GXSetBlendMode(1, 4, 5, 0xF);
            GXSetTevAlphaIn(0, 7, 4, 1, 7);
            GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
            TINT iFlag = g_iUntexturedBlend2;
            g_iWorldRenderState = 0x40;
            if (iFlag != 0)
                GXSetTevOrder(0, 0xFF, 0xFF, 4);
        }
        return;
    }
    case 6: {
        if (g_iWorldRenderState != 0x80) {
            GXSetZCompLoc(0);
            GXSetAlphaCompare(6, 1, 1, 0, 0);
            GXSetZMode(1, 3, 1);
            GXSetBlendMode(1, 4, 5, 0xF);
            TINT iFlag = g_iUntexturedBlend3;
            g_iWorldRenderState = 0x80;
            if (iFlag != 0)
                GXSetTevOrder(0, 0xFF, 0xFF, 4);
        }
        return;
    }
    case 3:
        if (g_iWorldRenderState != 0x100) {
            GXSetZCompLoc(0);
            GXSetAlphaCompare(6, 1, 1, 0, 0);
            GXSetZMode(1, 3, 0);
            g_iWorldRenderState = 0x100;
        }
        return;
    case 5:
        if (g_iWorldRenderState != 0x200) {
            GXSetZCompLoc(0);
            GXSetAlphaCompare(6, 1, 1, 0, 0);
            GXSetZMode(1, 3, 0);
            g_iWorldRenderState = 0x200;
        }
        return;
    }
}

void AWorldMaterialHAL::PostRender()
{
}

AWorldMeshHAL::AWorldMeshHAL()
{
    m_pMeshData = TNULL;
}

TBOOL AWorldMeshHAL::Render()
{
    TRenderInterface *pRenderer = TRenderInterface::GetSingleton();
    TINT iClip = 0x3F;
    TRenderContext *pContext = pRenderer->GetCurrentContext();
    TBOOL bUnk = TTRUE;
    if ((m_bNoCulling & 1) == 0)
        bUnk = TFALSE;
    TMatrix44 *pMatrix = &pContext->m_oModelViewMatrix;

    if (!bUnk) {
        {
            TMatrix44 oInverse;
            oInverse.InvertOrthogonal(*pMatrix);

            TPlane *pPlane = g_aObjectFrustum;
            TPlane *pWorldPlane = &pContext->m_aFrustumPlanes[0];
            for (TINT i = 0; i < TRenderContext::NUM_PLANES; i++) {
                TMatrix44::TransformPlane(pPlane[i], oInverse, pWorldPlane[i]);
            }
        }

        g_iWorldTextureChanged = 1;
        TSphere oSphere(m_pMeshData->m_oSphere.m_Origin.x, m_pMeshData->m_oSphere.m_Origin.y,
                        m_pMeshData->m_oSphere.m_Origin.z, m_pMeshData->m_oSphere.m_fRadius);
        iClip = TRenderContext::CullSphereToFrustum(oSphere, g_aObjectFrustum, 0x3F, -1);
        if (iClip == -1)
            return TTRUE;
    }

    TRegMaterial *pReg = m_pMaterial->m_pRegMaterial;
    TRenderPacket *pPacket = pReg->AddRenderPacket(this);
    pPacket->SetModelViewMatrix(*pMatrix);

    pPacket->m_uiSkeletonInstance = (TUINT32)pContext->m_pCurrentSkeletonInstance;
    pPacket->SetAmbientColour(pContext->m_AmbientColor.AsVector3());
    pPacket->SetLightColour(pRenderer->m_LightColour.AsBasisVector3(BASISVECTOR_RIGHT));
    if (iClip == 0)
        pPacket->SetLightDirection(TVector3(1.0f, 0.0f, 0.0f));
    else
        pPacket->SetLightDirection(TVector3(0.0f, 0.0f, 0.0f));
    pPacket->SetAlpha(pContext->m_fAlphaBlend);
    return TTRUE;
}

void AWorldShaderHAL::ApplyLight()
{
    GXCallDisplayList(m_oOpaqueOrderTable.m_pNext, (TUINT)m_oOpaqueOrderTable.m_pPrev);
}

void AWorldShaderHAL::Render(void *a_pRenderPacket)
{
    TRenderPacket *pPacket = (TRenderPacket *)a_pRenderPacket;
    TMutexLock oLock(g_pWorldShaderMutex);

    if (lbl_80195808 != 0) {
        if (pPacket->m_oLightDirection.x != 0.0f)
            GXSetClipMode(1);
        else
            GXSetClipMode(0);
    }

    AWorldMeshData *pUnk = ((AWorldMeshHAL *)pPacket->m_pMesh)->m_pMeshData;
    TBOOL bFlag = TTRUE;
    if ((pPacket->m_pMaterial->m_Flags & 8) == 0)
        bFlag = TFALSE;
    if (bFlag)
        GXSetDstAlpha(1, 0xFF);
    else
        GXSetDstAlpha(1, 0);

    TMatrix44 *pMatrix = &pPacket->m_oModelViewMatrix;
    GXColor oColour = { 0xFF, 0xFF, 0xFF, pPacket->m_ucAlpha };
    GXSetTevColor(1, oColour);
    GXClearVtxDesc();
    GXSetVtxDesc(9, pUnk->m_auiArrayStrides[1]);
    GXSetVtxDesc(0xB, pUnk->m_auiArrayStrides[2]);
    GXSetVtxDesc(0xD, pUnk->m_auiArrayStrides[3]);
    GXSetVtxAttrFmt(0, 9, 1, 3, pUnk->m_auiArrayStrides[0]);
    GXSetVtxAttrFmt(0, 0xB, 0, 0, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 3, 8);
    GXSetArray(9, pUnk->m_apVertexArrays[0], 6);
    GXSetArray(0xB, pUnk->m_apVertexArrays[2], 2);
    GXSetArray(0xD, pUnk->m_apVertexArrays[1], 4);
    GXInvalidateVtxCache();

    TGXMatrix oModelView;
    MakeGXMatrix(&oModelView, pMatrix);
    GXLoadPosMtxImm(&oModelView, 0);
    ((AWorldShaderHAL *)pUnk)->ApplyLight();
}

TBOOL AWorldMeshHAL::Create(AWorldMeshData *a_pMeshData)
{
    m_bNoCulling = 0;
    Validate();
    m_pMeshData = a_pMeshData;
    DCFlushRange(a_pMeshData->m_pCacheStart, a_pMeshData->m_uiCacheSize);
    m_State |= State_Created;
    return TTRUE;
}

void AWorldMeshHAL::OnDestroy()
{
    AWorldMesh::OnDestroy();
}
