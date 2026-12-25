// Unit 0x7F0550E4-END: AMultiViewportManager.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/AMultiViewportManager.h"
#include "game/ATerrainInterface.h"
#include "game/AModelLighting.h"
#include "game/ASkinRenderData.h"
#include "game/AModelInstance.h"
#include "game/AModel.h"
#include "game/TModelSceneObjectView.h"
#include "game/AFXShaderHAL.h"
#include "game/AWorldShaderHAL.h"
#include "game/ASkinMeshHAL.h"
#include "game/ALightingData.h"
#include "game/TUnk7F055258.h"
#include "game/AApplication.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AFreeCamera.h"
#include "toshi/TMath.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TTransformObject.h"
#include "toshi/TSkeleton.h"
#include "toshi/TVector4.h"
#include "toshi/TRenderContext.h"
#include "toshi/TMesh.h"
#include "toshi/TModel.h"

TDEFINE_CLASS(AMultiViewportManager, TObject, 0x10000, 4);

inline const TCHAR *AMultiViewportManager::UnkStripped() { return ""; }

// Other units' functions and data, kept under the original's names.
extern const TFLOAT g_fMaxFloat __asm__("g_fMaxFloat");

extern const TFLOAT g_fEpsilon __asm__("g_fEpsilon");

extern TINT lbl_80197304 __asm__("lbl_80197304");

extern TINT lbl_80197308 __asm__("lbl_80197308");

extern ALightingData *g_pLightingData __asm__("g_pLightingData");

extern AModelManager *g_pModelManager __asm__("g_pModelManager");

extern AParticleManager *g_pParticleManager __asm__("g_pParticleManager");

extern TMatrix44 lbl_8010D990 __asm__("lbl_8010D990");

extern TMatrix44 lbl_8010D9D0 __asm__("lbl_8010D9D0");

extern TMatrix44 lbl_8012EE50 __asm__("lbl_8012EE50");

extern TMaterial *g_pSkinMaterial __asm__("g_pSkinMaterial");

static const TUnk7F055258Colour s_oAMultiViewportManagerColour = { 0.4f, 0.4f, 0.4f, 0.0f };

TFLOAT Unk7F312088(TFLOAT a_fValue) __asm__("fn_7F312088");

void ForEachModel(void *, void (*)(AModel *)) __asm__("ForEachModel__13AModelManagerPFP6AModel_v");

extern TFLOAT lbl_80195848 __asm__("lbl_80195848");

AMultiViewportManager::AMultiViewportManager()
    : m_iNumViewports(0), m_iCurrentViewport(0)
{
    for (TINT i = 0; i < 4; i++) {
        m_apViewports[i] = TNULL;
        m_apCameras[i] = TNULL;
    }
}

// Stand-ins for functions the original linker removed; their constants are
// still in this file's .rodata (two int-to-float conversions with 0.5f, and
// -5.0f and 1.0f, before Render's 0.0f, and a -1.0f after
// SetUpCamera's 160.0f).
static TFLOAT UnkStripped0(TINT a_iValue) TSTRIPPED;
static TFLOAT UnkStripped0(TINT a_iValue)
{
    return a_iValue * 0.5f;
}

static TFLOAT UnkStripped1(TINT a_iValue) TSTRIPPED;
static TFLOAT UnkStripped1(TINT a_iValue)
{
    return a_iValue * -5.0f + 1.0f;
}

void AMultiViewportManager::DestroyViewports()
{
    for (TINT i = 0; i < m_iNumViewports; i++) {
        delete m_apViewports[i];
        delete m_apCameras[i];
    }
    m_iNumViewports = 0;
    m_iCurrentViewport = 0;
}

void AMultiViewportManager::Render()
{
    TRenderInterface *pRenderer = TRenderInterface::GetSingleton();
    for (TINT i = 0; i < m_iNumViewports; i++) {
        TViewport *pViewport = m_apViewports[i];
        TCameraObject *pCamera = m_apCameras[i];
        pViewport->AllowDepthClear(TTRUE);
        AFreeCamera *pFreeCamera = ACameraManager::GetSingleton()->GetCamera(i);
        TMatrix44 oMatrix = pFreeCamera->GetMatrix();
        pViewport->m_pRenderCtx->m_pCamera = m_apCameras[i];
        oMatrix.SetTranslation(pFreeCamera->GetMatrix().GetTranslation());
        SetUpCamera(pCamera, oMatrix, *pFreeCamera);
        TRenderContext *pOldContext = pRenderer->GetCurrentContext();
        pRenderer->SetCurrentContext(pViewport->m_pRenderCtx);
        pRenderer->m_oMatrixStack.Reset();
        pRenderer->m_oMatrixStack.Top().Identity();
        pViewport->m_pRenderCtx->m_AmbientColor.Set(s_oAMultiViewportManagerColour.x, s_oAMultiViewportManagerColour.y,
                                                    s_oAMultiViewportManagerColour.z, 0.0f);
        pViewport->Begin();
        pCamera->Render();
        pRenderer->m_oMatrixStack.Push(pViewport->m_pRenderCtx->m_oWorldViewMatrix);
        pViewport->m_pRenderCtx->m_pCamera = pCamera;
        g_pModelManager->Render();
        ATerrainInterface::GetSingleton()->UpdateSections();
        pRenderer->GetCurrentContext()->SetModelViewMatrix(pRenderer->GetCurrentContext()->m_oWorldViewMatrix);
        g_pParticleManager->Update();
        pRenderer->m_oMatrixStack.Pop();
        pViewport->End();
    }
}

TINT AMultiViewportManager::GetCurrentViewport() const { return m_iCurrentViewport; }

void AMultiViewportManager::SetUpCamera(TCameraObject *a_pCamera, const TMatrix44 &a_rMatrix,
                                        const AFreeCamera &a_rInfo)
{
    a_pCamera->SetProjectionCentreX(a_rInfo.m_oMatrix.m_fProjectionCentreX);
    a_pCamera->SetProjectionCentreY(a_rInfo.m_oMatrix.m_fProjectionCentreY);
    a_pCamera->SetFOV(a_rInfo.m_oMatrix.m_fFOV);
    a_pCamera->GetTransformObject().SetMatrix(a_rMatrix);
    a_pCamera->SetFar(160.0f);
    a_pCamera->SetNear(a_rInfo.m_oMatrix.m_fNear);
}

static TFLOAT UnkStripped2() TSTRIPPED;
static TFLOAT UnkStripped2()
{
    return -1.0f;
}

// Out of line: the original has it after SetUpCamera.
void AMultiViewportManager::DestroyAll()
{
    DestroyViewports();
}

void TMatrixStack::Reset()
{
    m_iTop = 0;
}

TMatrix44 &TMatrixStack::Top()
{
    return m_aMatrices[m_iTop];
}

void TMatrixStack::Push(const TMatrix44 &a_rMatrix)
{
    m_iTop++;
    if (m_iTop <= 0x13)
        m_aMatrices[m_iTop] = a_rMatrix;
}

TMatrix44 *TMatrixStack::Pop()
{
    m_iTop--;
    if (m_iTop < 0)
        m_iTop = 0;
    return &m_aMatrices[m_iTop];
}

inline AMultiViewportManager::~AMultiViewportManager() {}
