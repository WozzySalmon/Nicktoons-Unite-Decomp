// Unit 0x7F0550E4-END: AMultiViewportManager.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/AMultiViewportManager.h"
#include "game/ATerrainInterface.h"
#include "game/TUnk7F053798.h"
#include "game/TUnk7F054400.h"
#include "game/AModelInstance.h"
#include "game/TUnk7F05ABDC.h"
#include "game/TUnk7F2A7624.h"
#include "game/AFXShaderHAL.h"
#include "game/AWorldShaderHAL.h"
#include "game/ASkinMeshHAL.h"
#include "game/TUnk80195864.h"
#include "game/TUnk7F055258.h"
#include "game/AApplication.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/TUnk80195670.h"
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
extern const TFLOAT lbl_801984EC __asm__("lbl_801984EC");

extern const TFLOAT lbl_801984F0 __asm__("lbl_801984F0");

extern TINT lbl_80197304 __asm__("lbl_80197304");

extern TINT lbl_80197308 __asm__("lbl_80197308");

extern TUnk80195864 *lbl_80195864 __asm__("lbl_80195864");

extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");

extern TUnk7F21D4E8 *lbl_80195DF0 __asm__("lbl_80195DF0");

extern TMatrix44 lbl_8010D990 __asm__("lbl_8010D990");

extern TMatrix44 lbl_8010D9D0 __asm__("lbl_8010D9D0");

extern TMatrix44 lbl_8012EE50 __asm__("lbl_8012EE50");

extern TMaterial *lbl_801958B4 __asm__("lbl_801958B4");

static const TUnk7F055258Colour s_oAMultiViewportManagerColour = { 0.4f, 0.4f, 0.4f, 0.0f };

TFLOAT Unk7F312088(TFLOAT a_fValue) __asm__("fn_7F312088");

void Unk7F05FF4C(void *, void (*)(TUnk7F05ABDC *)) __asm__("Unk7F05FF4C__12TUnk7F05EF50PFP12TUnk7F05ABDC_v");

extern TFLOAT lbl_80195848 __asm__("lbl_80195848");

AMultiViewportManager::AMultiViewportManager()
    : m_iUnk68(0), m_iUnk70(0)
{
    for (TINT i = 0; i < 4; i++) {
        m_apViewports[i] = TNULL;
        m_apCameras[i] = TNULL;
    }
}

// Stand-ins for functions the original linker removed; their constants are
// still in this file's .rodata (two int-to-float conversions with 0.5f, and
// -5.0f and 1.0f, before Unk7F055258's 0.0f, and a -1.0f after
// Unk7F055488's 160.0f).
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

void AMultiViewportManager::Unk7F0551C0()
{
    for (TINT i = 0; i < m_iUnk68; i++) {
        delete m_apViewports[i];
        delete m_apCameras[i];
    }
    m_iUnk68 = 0;
    m_iUnk70 = 0;
}

void AMultiViewportManager::Unk7F055258()
{
    TRenderInterface *pRenderer = TRenderInterface::GetSingleton();
    for (TINT i = 0; i < m_iUnk68; i++) {
        TViewport *pViewport = m_apViewports[i];
        TCameraObject *pCamera = m_apCameras[i];
        pViewport->AllowDepthClear(TTRUE);
        AFreeCamera *pFreeCamera = TUnk7F01FCE8::GetSingleton()->GetCamera(i);
        TMatrix44 oMatrix = pFreeCamera->GetMatrix();
        pViewport->m_pRenderCtx->m_pCamera = m_apCameras[i];
        oMatrix.SetTranslation(pFreeCamera->GetMatrix().GetTranslation());
        Unk7F055488(pCamera, oMatrix, *pFreeCamera);
        TRenderContext *pOldContext = pRenderer->GetCurrentContext();
        pRenderer->SetCurrentContext(pViewport->m_pRenderCtx);
        pRenderer->m_oMatrixStack.Unk7F055528();
        pRenderer->m_oMatrixStack.Top().Identity();
        pViewport->m_pRenderCtx->m_AmbientColor.Set(s_oAMultiViewportManagerColour.x, s_oAMultiViewportManagerColour.y,
                                                    s_oAMultiViewportManagerColour.z, 0.0f);
        pViewport->Begin();
        pCamera->Render();
        pRenderer->m_oMatrixStack.Unk7F055548(pViewport->m_pRenderCtx->m_oWorldViewMatrix);
        pViewport->m_pRenderCtx->m_pCamera = pCamera;
        lbl_801958A0->Unk7F05FE2C();
        ATerrainInterface::GetSingleton()->Unk7F046804();
        pRenderer->GetCurrentContext()->SetModelViewMatrix(pRenderer->GetCurrentContext()->m_oWorldViewMatrix);
        lbl_80195DF0->Unk7F21F6E0();
        pRenderer->m_oMatrixStack.Pop();
        pViewport->End();
    }
}

TINT AMultiViewportManager::Unk7F055480() const { return m_iUnk70; }

void AMultiViewportManager::Unk7F055488(TCameraObject *a_pCamera, const TMatrix44 &a_rMatrix,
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

// Out of line: the original has it after Unk7F055488.
void AMultiViewportManager::Unk03()
{
    Unk7F0551C0();
}

void TMatrixStack::Unk7F055528()
{
    m_iTop = 0;
}

TMatrix44 &TMatrixStack::Top()
{
    return m_aMatrices[m_iTop];
}

void TMatrixStack::Unk7F055548(const TMatrix44 &a_rMatrix)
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
