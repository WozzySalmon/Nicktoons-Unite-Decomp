// Unit 0x7F038FFC-0x7F039648: TUnk7F038FFC.
#include <new>
#include "game/ASoundManager.h"
#include "game/AApplication.h"
#include "toshi/TKernelInterface.h"
#include "toshi/TStringManager.h"
#include "game/TUnk80195710.h"
#include "game/ARandom.h"
#include "game/TUnkGUIElement.h"
#include "game/TUnk7F038FFC.h"
#include "game/ALoadingScreenState.h"
#include "toshi/TUtil.h"
#include "toshi/T2GlobalAllocator.h"
#include "game/TUnk8019570C.h"
#include "game/ASoundBank.h"
#include "game/TUnk7F037D6C.h"
#include "game/TUnk7F038C88.h"
#include "game/TUnk7F038DD8.h"
#include "game/T2GUIFont.h"
#include "toshi/TMatrix44.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TMaterial.h"
#include "game/ASpriteMaterial.h"
#include "game/TUnk7F2AE338.h"
#include "game/ASpriteShader.h"
#include "game/AGUIDisplayContext.h"
#include "game/TUnk7F20EFA4.h"
#include "game/AFreeCamera.h"
#include "game/AGUITextureFactory.h"
#include "toshi/TMath.h"
#include "toshi/TTRB.h"
#include "toshi/PBProperties.h"
#include "toshi/TFile.h"
#include "game/TUnk80195718.h"
#include "game/Unk7F28E5DC.h"
#include "game/TUnk7F2AE5C0.h"

// ---- TUnk7F038FFC: the GUI renderer ----

TUnk7F038FFC::TUnk7F038FFC(AGUIDisplayContext *a_pDisplayContext)
    : m_pDisplayContext(a_pDisplayContext), m_pShader(a_pDisplayContext->m_pShader)
{
}

TUnk7F038FFC::~TUnk7F038FFC()
{
}

void *TUnk7F038FFC::CreateMaterial(void *a_pTexture)
{
    TMaterial *pMaterial = m_pShader->CreateMaterial(TNULL);
    pMaterial->Create();
    pMaterial->SetTexture(0, (TTexture *)a_pTexture);
    pMaterial->m_iNumTex = 1;
    return pMaterial;
}

void *TUnk7F038FFC::CreateMaterialFromName(const TCHAR *a_szName)
{
    void *pTexture = GetTexture(a_szName);
    return CreateMaterial(pTexture);
}

void TUnk7F038FFC::DestroyMaterial(void *a_pMaterial)
{
    TMaterial *pMaterial = (TMaterial *)a_pMaterial;
    if (pMaterial) {
        pMaterial->OnDestroy();
        delete pMaterial;
    }
}

void *TUnk7F038FFC::GetTexture(const TCHAR *a_szName)
{
    TUnk7F05A510 *pRecord = TUnk7F05A498::ms_pSingleton->Unk7F05A510(a_szName);
    if (pRecord)
        return pRecord->m_pTexture;
    return TNULL;
}

TINT TUnk7F038FFC::GetWidth(void *a_pMaterial)
{
    return ((ASpriteTexture *)((TMaterial *)a_pMaterial)->m_pTextures[0])->m_iWidth;
}

TINT TUnk7F038FFC::GetHeight(void *a_pMaterial)
{
    return ((ASpriteTexture *)((TMaterial *)a_pMaterial)->m_pTextures[0])->m_iHeight;
}

void TUnk7F038FFC::Unk7F0391F8(TFLOAT *a_pfX, TFLOAT *a_pfY)
{
    TRenderDisplayMode *pMode = TRenderInterface::ms_pSingleton->GetCurrentDisplayParams();
    TFLOAT fWidth, fHeight;
    lbl_80196140->m_pRootElement->GetDimensions(fWidth, fHeight);
    TFLOAT fScaleX = (TFLOAT)pMode->m_iWidth / fWidth;
    TFLOAT fScaleY = (TFLOAT)pMode->m_iHeight / fHeight;
    *a_pfX /= fScaleX;
    *a_pfY /= fScaleY;
}

void TUnk7F038FFC::Unk7()
{
    m_fScaleX = m_pDisplayContext->m_fScaleX;
    m_fScaleY = m_pDisplayContext->m_fScaleY;
    TRenderDisplayMode *pMode = TRenderInterface::ms_pSingleton->GetCurrentDisplayParams();
    TFLOAT fWidth, fHeight;
    lbl_80196140->m_pRootElement->GetDimensions(fWidth, fHeight);
    TFLOAT fScaleX = (TFLOAT)pMode->m_iWidth / fWidth;
    TFLOAT fScaleY = (TFLOAT)pMode->m_iHeight / fHeight;
    m_pDisplayContext->m_fScaleX = fScaleX;
    m_pDisplayContext->m_fScaleY = fScaleY;
    m_pDisplayContext->BeginScene();
}

void TUnk7F038FFC::Unk8()
{
    m_pDisplayContext->EndScene();
    m_pDisplayContext->m_fScaleX = m_fScaleX;
    m_pDisplayContext->m_fScaleY = m_fScaleY;
}

void TUnk7F038FFC::SetMaterial(void *a_pMaterial)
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

void TUnk7F038FFC::SetTransform(const T2GUITransform &a_rTransform)
{
    TUnk7F2AE894::SetTransform(a_rTransform);
    TMatrix44 mTransform;
    MakeGUITransformMatrix(mTransform, m_oTransform);
    m_pShader->SetTransform(mTransform);
}

void TUnk7F038FFC::RenderRectangle(const TVector2 &a_rMin, const TVector2 &a_rMax, const TVector2 &a_rUV0,
                                   const TVector2 &a_rUV1)
{
    m_pShader->Unk7F04BF28(m_iUnk18);
    m_pShader->Unk7F04AE44(a_rMin, a_rUV0, a_rMax, a_rUV1, 0.0f);
}

void TUnk7F038FFC::RenderTriStrip(TVector2 *a_pVertices, TVector2 *a_pUVs, TUINT32 a_uiCount)
{
    m_pShader->Unk7F04BF28(m_iUnk18);
    m_pShader->Unk7F04B288(a_pVertices, a_pUVs, a_uiCount);
}
