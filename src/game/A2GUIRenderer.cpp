// Unit 0x7F038FFC-0x7F039648: A2GUIRenderer.
#include <new>
#include "game/ASoundManager.h"
#include "game/AApplication.h"
#include "toshi/TKernelInterface.h"
#include "toshi/TStringManager.h"
#include "game/AMusicManager.h"
#include "game/ARandom.h"
#include "game/T2GUIElement.h"
#include "game/A2GUIRenderer.h"
#include "game/ALoadingScreenState.h"
#include "toshi/TUtil.h"
#include "toshi/T2GlobalAllocator.h"
#include "game/ASoundBankLoader.h"
#include "game/ASoundBank.h"
#include "game/AGUIAnimatedPicture.h"
#include "game/AGUIPicture.h"
#include "game/AGUIText.h"
#include "game/T2GUIFont.h"
#include "toshi/TMatrix44.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TMaterial.h"
#include "game/ASpriteMaterial.h"
#include "game/T2GUIPolygon.h"
#include "game/ASpriteShader.h"
#include "game/AGUIDisplayContext.h"
#include "game/AGUIMenu.h"
#include "game/AFreeCamera.h"
#include "game/AGUITextureFactory.h"
#include "toshi/TMath.h"
#include "toshi/TTRB.h"
#include "toshi/PBProperties.h"
#include "toshi/TFile.h"
#include "game/AVoiceData.h"
#include "game/TLoadingCallback.h"
#include "game/T2GUIRectangle.h"
#include "game/AT2TextureNode.h"
#include "toshi/TTextureResourceHAL.h"

// ---- A2GUIRenderer: the GUI renderer ----

A2GUIRenderer::A2GUIRenderer(AGUIDisplayContext *a_pDisplayContext)
    : m_pDisplayContext(a_pDisplayContext), m_pShader(a_pDisplayContext->m_pShader)
{
}

A2GUIRenderer::~A2GUIRenderer()
{
}

void *A2GUIRenderer::CreateMaterial(void *a_pTexture)
{
    TMaterial *pMaterial = m_pShader->CreateMaterial(TNULL);
    pMaterial->Create();
    pMaterial->SetTexture(0, (TTextureResourceHAL *)a_pTexture);
    pMaterial->m_iNumTex = 1;
    return pMaterial;
}

void *A2GUIRenderer::CreateMaterialFromName(const TCHAR *a_szName)
{
    void *pTexture = GetTexture(a_szName);
    return CreateMaterial(pTexture);
}

void A2GUIRenderer::DestroyMaterial(void *a_pMaterial)
{
    TMaterial *pMaterial = (TMaterial *)a_pMaterial;
    if (pMaterial) {
        pMaterial->OnDestroy();
        delete pMaterial;
    }
}

void *A2GUIRenderer::GetTexture(const TCHAR *a_szName)
{
    AT2TextureNode *pRecord = ATextureLibraryManager::ms_pSingleton->FindTexture(a_szName);
    if (pRecord)
        return pRecord->m_pTextureHAL;
    return TNULL;
}

TINT A2GUIRenderer::GetWidth(void *a_pMaterial)
{
    return (((TMaterial *)a_pMaterial)->m_pTextures[0])->m_uiWidth;
}

TINT A2GUIRenderer::GetHeight(void *a_pMaterial)
{
    return (((TMaterial *)a_pMaterial)->m_pTextures[0])->m_uiHeight;
}

void A2GUIRenderer::ScaleCoords(TFLOAT *a_pfX, TFLOAT *a_pfY)
{
    TRenderDisplayMode *pMode = TRenderInterface::ms_pSingleton->GetCurrentDisplayParams();
    TFLOAT fWidth, fHeight;
    g_pT2GUI->m_pRootElement->GetDimensions(fWidth, fHeight);
    TFLOAT fScaleX = (TFLOAT)pMode->m_iWidth / fWidth;
    TFLOAT fScaleY = (TFLOAT)pMode->m_iHeight / fHeight;
    *a_pfX /= fScaleX;
    *a_pfY /= fScaleY;
}

void A2GUIRenderer::BeginScene()
{
    m_fScaleX = m_pDisplayContext->m_fScaleX;
    m_fScaleY = m_pDisplayContext->m_fScaleY;
    TRenderDisplayMode *pMode = TRenderInterface::ms_pSingleton->GetCurrentDisplayParams();
    TFLOAT fWidth, fHeight;
    g_pT2GUI->m_pRootElement->GetDimensions(fWidth, fHeight);
    TFLOAT fScaleX = (TFLOAT)pMode->m_iWidth / fWidth;
    TFLOAT fScaleY = (TFLOAT)pMode->m_iHeight / fHeight;
    m_pDisplayContext->m_fScaleX = fScaleX;
    m_pDisplayContext->m_fScaleY = fScaleY;
    m_pDisplayContext->BeginScene();
}

void A2GUIRenderer::EndScene()
{
    m_pDisplayContext->EndScene();
    m_pDisplayContext->m_fScaleX = m_fScaleX;
    m_pDisplayContext->m_fScaleY = m_fScaleY;
}

void A2GUIRenderer::SetMaterial(void *a_pMaterial)
{
    if (!a_pMaterial)
        a_pMaterial = m_pShader->m_pFillMaterial;
    m_pShader->SetMaterial((ASpriteMaterial *)a_pMaterial);
}

static inline void MakeGUITransformMatrix(TMatrix44 &mTransform, const T2GUITransform &a_rTransform)
{
    mTransform.Set(a_rTransform.m_aVectors[0].x, a_rTransform.m_aVectors[0].y, 0.0f, 0.0f,
                   a_rTransform.m_aVectors[1].x, a_rTransform.m_aVectors[1].y, 0.0f, 0.0f,
                   0.0f, 0.0f, 1.0f, 0.0f,
                   a_rTransform.m_aVectors[2].x, a_rTransform.m_aVectors[2].y, 0.0f, 1.0f);
}

void A2GUIRenderer::SetTransform(const T2GUITransform &a_rTransform)
{
    T2GUIRenderer::SetTransform(a_rTransform);
    TMatrix44 mTransform;
    MakeGUITransformMatrix(mTransform, m_oTransform);
    m_pShader->SetTransform(mTransform);
}

void A2GUIRenderer::RenderRectangle(const TVector2 &a_rMin, const TVector2 &a_rMax, const TVector2 &a_rUV0,
                                   const TVector2 &a_rUV1)
{
    m_pShader->SetColourWord(m_iColour);
    m_pShader->RenderRectangle(a_rMin, a_rUV0, a_rMax, a_rUV1, 0.0f);
}

void A2GUIRenderer::RenderTriStrip(TVector2 *a_pVertices, TVector2 *a_pUVs, TUINT32 a_uiCount)
{
    m_pShader->SetColourWord(m_iColour);
    m_pShader->RenderTriStrip(a_pVertices, a_pUVs, a_uiCount);
}
