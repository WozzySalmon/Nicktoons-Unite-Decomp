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
TINT g_iWorldTextureChanged = 0;
TMutex *g_pWorldShaderMutex = TNULL;
TINT g_iWorldRenderState = 1;
TINT g_iWorldForceStateReset = 0;
TINT g_iUntexturedBlend0 = 0;
TINT g_iUntexturedBlend1 = 0;
TINT g_iUntexturedBlend2 = 0;
TINT g_iUntexturedBlend3 = 0;
TINT lbl_80195808 = 1;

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
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
    m_oOpaqueOrderTable.Render();
    m_oAlphaOrderTable.Render();
    GXSetZCompLoc(GX_TRUE);
}

void AWorldShaderHAL::StartFlush()
{
    g_iWorldRenderState = 1;
    GXSetDstAlpha(GX_TRUE, 0);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT0, GX_DF_NONE, GX_AF_NONE);
    GXSetChanCtrl(GX_ALPHA0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetCullMode(GX_CULL_FRONT);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetCurrentMtx(GX_PNMTX0);

    TRenderContext *pContext = TRenderInterface::GetSingleton()->GetCurrentContext();
    TVector4 oFog = pContext->m_FogColor;
    TFLOAT fStart = pContext->m_fFogDistanceStart;
    TFLOAT fEnd = pContext->m_fFogDistanceEnd;
    const TFLOAT fNear = 1.0f;
    TFLOAT fFar = ARenderer::ms_pSingleton->m_fFogEnd;
    GXColor oColour = { (TUINT8)(oFog.x * 255.0f), (TUINT8)(oFog.y * 255.0f), (TUINT8)(oFog.z * 255.0f), 0xFF };

    GXSetFog(GX_FOG_PERSP_LIN, fStart, fEnd, fNear, fFar, oColour);
    GXSetFogRangeAdj(GX_FALSE, 0, TNULL);
}

void AWorldShaderHAL::EndFlush()
{
    GXSetClipMode(GX_CLIP_ENABLE);
    GXColor oColour = { 0, 0, 0, 0 };
    GXSetFog(GX_FOG_NONE, 0.0f, 1.0f, 0.1f, 1.0f, oColour);
    GXColor oColour2 = { 0xFF, 0xFF, 0xFF, 0xFF };
    GXSetTevColor(GX_TEVREG0, oColour2);
    GXSetColorUpdate(GX_TRUE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
    GXSetZCompLoc(GX_TRUE);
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
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    pTexture->Bind(0, 0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    if (g_iWorldForceStateReset != 0)
        g_iWorldRenderState = 1;

    switch (m_eBlendMode) {
    case 0: {
        if (pTexture != TNULL) {
            if (pTexture->GetGXFormat() == GX_TF_RGB5A3 || pTexture->GetGXFormat() == GX_TF_RGBA8 || pTexture->GetGXFormat() == GX_TF_CMPR ||
                ((pTexture->GetGXFormat() == GX_TF_C4 || pTexture->GetGXFormat() == GX_TF_C8) &&
                 (pTexture->GetGXTlutFormat() == GX_TL_RGB5A3 || pTexture->GetGXTlutFormat() == GX_TL_IA8))) {
                if (g_iWorldRenderState != 2) {
                    GXSetZCompLoc(GX_FALSE);
                    GXSetAlphaCompare(GX_GREATER, 0x7F, GX_AOP_OR, GX_NEVER, 0);
                    g_iWorldRenderState = 2;
                }
            } else if (g_iWorldRenderState != 8) {
                GXSetZCompLoc(GX_TRUE);
                g_iWorldRenderState = 8;
            }
        } else if (g_iWorldRenderState != 4) {
            GXSetZCompLoc(GX_TRUE);
            g_iWorldRenderState = 4;
        }
        if (g_iUntexturedBlend0 != 0)
            GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
        return;
    }
    case 4:
        if (g_iWorldRenderState != 0x10) {
            GXSetZCompLoc(GX_FALSE);
            GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_OR, GX_NEVER, 0);
            GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
            GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
            g_iWorldRenderState = 0x10;
        }
        return;
    case 1: {
        if (g_iWorldRenderState != 0x20) {
            GXSetZCompLoc(GX_FALSE);
            GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_OR, GX_NEVER, 0);
            GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
            GXSetCullMode(GX_CULL_NONE);
            GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
            TINT iFlag = g_iUntexturedBlend1;
            g_iWorldRenderState = 0x20;
            if (iFlag != 0)
                GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
        }
        return;
    }
    case 2: {
        if (g_iWorldRenderState != 0x40) {
            GXSetZCompLoc(GX_FALSE);
            GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_OR, GX_NEVER, 0);
            GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
            GXSetCullMode(GX_CULL_NONE);
            GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
            GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
            GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            TINT iFlag = g_iUntexturedBlend2;
            g_iWorldRenderState = 0x40;
            if (iFlag != 0)
                GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
        }
        return;
    }
    case 6: {
        if (g_iWorldRenderState != 0x80) {
            GXSetZCompLoc(GX_FALSE);
            GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_OR, GX_NEVER, 0);
            GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
            GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
            TINT iFlag = g_iUntexturedBlend3;
            g_iWorldRenderState = 0x80;
            if (iFlag != 0)
                GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
        }
        return;
    }
    case 3:
        if (g_iWorldRenderState != 0x100) {
            GXSetZCompLoc(GX_FALSE);
            GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_OR, GX_NEVER, 0);
            GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
            g_iWorldRenderState = 0x100;
        }
        return;
    case 5:
        if (g_iWorldRenderState != 0x200) {
            GXSetZCompLoc(GX_FALSE);
            GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_OR, GX_NEVER, 0);
            GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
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
            GXSetClipMode(GX_CLIP_DISABLE);
        else
            GXSetClipMode(GX_CLIP_ENABLE);
    }

    AWorldMeshData *pUnk = ((AWorldMeshHAL *)pPacket->m_pMesh)->m_pMeshData;
    TBOOL bFlag = TTRUE;
    if ((pPacket->m_pMaterial->m_Flags & 8) == 0)
        bFlag = TFALSE;
    if (bFlag)
        GXSetDstAlpha(GX_TRUE, 0xFF);
    else
        GXSetDstAlpha(GX_TRUE, 0);

    TMatrix44 *pMatrix = &pPacket->m_oModelViewMatrix;
    GXColor oColour = { 0xFF, 0xFF, 0xFF, pPacket->m_ucAlpha };
    GXSetTevColor(GX_TEVREG0, oColour);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, pUnk->m_auiArrayStrides[1]);
    GXSetVtxDesc(GX_VA_CLR0, pUnk->m_auiArrayStrides[2]);
    GXSetVtxDesc(GX_VA_TEX0, pUnk->m_auiArrayStrides[3]);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, pUnk->m_auiArrayStrides[0]);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGB, GX_RGB565, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_S16, 8);
    GXSetArray(GX_VA_POS, pUnk->m_apVertexArrays[0], 6);
    GXSetArray(GX_VA_CLR0, pUnk->m_apVertexArrays[2], 2);
    GXSetArray(GX_VA_TEX0, pUnk->m_apVertexArrays[1], 4);
    GXInvalidateVtxCache();

    TGXMatrix oModelView;
    MakeGXMatrix(&oModelView, pMatrix);
    GXLoadPosMtxImm(&oModelView, GX_PNMTX0);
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
