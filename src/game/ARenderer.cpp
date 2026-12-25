// Unit 0x7F055728-0x7F0574E4: ARenderer.
#include <new>
#include "toshi/TRenderName.h"
#include "game/AApplication.h"
#include "game/ANTEntityManager.h"
#include "game/ASkyDome.h"
#include "game/AStaticMeshManager.h"
#include "game/ACamera.h"
#include "game/AFXMaterial.h"
#include "game/AFXMesh.h"
#include "game/AFXShaderHAL.h"
#include "game/ANTWorldMaterial.h"
#include "game/ASkinMaterial.h"
#include "game/ASkinMaterialHAL.h"
#include "game/AWorldMaterial.h"
#include "toshi/TModel.h"
#include "toshi/TSkeleton.h"
#include "game/ASkinRenderData.h"
#include "game/TModelSceneObjectView.h"
#include "game/AModel.h"
#include "toshi/TManagedModel.h"
#include "toshi/TDebug.h"
#include "toshi/T2DList.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TStringManager.h"
#include "game/ACameraCollisionEdge.h"
#include "toshi/TModelSceneObject.h"
#include "toshi/TQuaternion.h"
#include "toshi/TVector2.h"
#include "game/ASysMesh.h"
#include "game/ALoadingScreenState.h"
#include "game/ASysMaterial.h"
#include "game/ArcCosine.h"
#include "toshi/TMath.h"
#include "toshi/TResource.h"
#include "toshi/TShader.h"
#include "toshi/TTRB.h"
#include "game/ASSeqController.h"
#include "game/ATerrainInterface.h"
#include "game/AProjectileManager.h"
#include "game/AFXShader.h"
#include "game/ASkinShader.h"
#include "game/AStaticInstanceShader.h"
#include "game/ASysShader.h"
#include "game/AWorldShader.h"
#include "game/ALetterBoxHudElement.h"
#include "game/AMultiViewportManager.h"
#include "game/AModelManager.h"
#include "game/T2GUIElement.h"
#include "game/AKeyFrameLibraryManager.h"
#include "game/AModelLoader.h"
#include "game/ASkinShaderHAL.h"
#include "game/ASpriteShaderHAL.h"
#include "game/ASysShaderHAL.h"
#include "game/AWorldShaderHAL.h"
#include "game/AModelInstance.h"
#include "game/AStaticMesh.h"
#include "game/ALightingData.h"
#include "toshi/TCameraObject.h"
#include "toshi/TPlane.h"
#include "toshi/TViewport.h"
#include "toshi/TRenderContext.h"
#include "toshi/TOrderTable.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TVector4.h"
#include "game/ALevelArea.h"

TBOOL CreateRenderer(ARenderer *) __asm__("CreateRenderer__14ARendererSetup");

// The movie player's slots up to the one this unit calls.
class AMoviePlayerSlots {
public:
    TUINT8 m_aUnk00[0x20];
    virtual ~AMoviePlayerSlots();
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual TBOOL Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk10(TFLOAT a_fDeltaTime) = 0;
    static AMoviePlayerSlots *ms_pSingleton __asm__("_t10TSingleton1Z12AMoviePlayer.ms_pSingleton");
};

extern ALightingData *g_pLightingData __asm__("g_pLightingData");

// The renderer's slots as the update uses them (slot 5 takes the frame time).
class TRenderInterfaceSlots {
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05(TFLOAT a_fDeltaTime) = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
};

class TGCBuffer {
public:
    static void Unk7F2B3964() __asm__("Unk7F2B3964__9TGCBuffer");
};

void TViewport_AllowDepthClear(TViewport *a_pViewport, TINT a_iUnk) __asm__("AllowDepthClear__9TViewporti");

void Unk7F2BA864(T2GUI *a_pGUI) __asm__("fn_7F2BA864");

void Update(AModelManager *a_pManager, TFLOAT a_fDeltaTime) __asm__("Update__13AModelManagerf");

// The viewport manager's update, which the original calls with the frame time in f1.
void Render(AMultiViewportManager *a_pManager, TFLOAT a_fDeltaTime) __asm__("Render__21AMultiViewportManager");

extern AModelManager *g_pModelManager __asm__("g_pModelManager");

void DestroyMaterials() __asm__("DestroyMaterials__13AModelManager");

template <class T>
static inline void DestroyShader(T *a_pShader)
{
    a_pShader->Invalidate();
    a_pShader->OnDestroy();
    delete a_pShader;
}

// What the GUI manager's render objects expose here (AGUIRenderObject.h
// itself can't be included: ProDG stops silently on it in this unit).
class AGUIRenderObject {
public:
    TViewport *GetViewport() __asm__("GetViewport__16AGUIRenderObject");
};

class AGUIRenderHandler {
public:
    void SetRenderObject(AGUIRenderObject *a_pUnk4) __asm__("SetRenderObject__17AGUIRenderHandlerP16AGUIRenderObject");
    // Declared (empty): with it a local is an ordinary stack object and
    // each call forms its address again (addi r3,r1,8); without it the
    // 8-byte local is a DImode candidate whose address GCC keeps in a
    // saved register.
    ~AGUIRenderHandler() {}
    TUINT8 m_aUnk00[8];
};

void BeginGUI(AGUIRenderHandler *a_pThis, TViewport *a_pViewport) __asm__("BeginGUI__17AGUIRenderHandler");

void PaintGUI(AGUIRenderHandler *a_pThis, TViewport *a_pViewport) __asm__("PaintGUI__17AGUIRenderHandler");

void EndGUI(AGUIRenderHandler *a_pThis, TViewport *a_pViewport) __asm__("EndGUI__17AGUIRenderHandler");

void UpdateManagerBillboards(void *a_pThis) __asm__("UpdateManagerBillboards__15AEffectManagers");

void Render(AModelManager *a_pThis) __asm__("Render__13AModelManager");

void Update(void *a_pThis) __asm__("Update__16AParticleManager");

void UpdateMeshes(AStaticMeshManager *a_pThis) __asm__("UpdateMeshes__18AStaticMeshManager");

void Render(ASkyDome *a_pThis) __asm__("Render__8ASkyDome");

extern void *g_pEffectManagers __asm__("g_pEffectManagers");

extern void *g_pParticleManager __asm__("g_pParticleManager");

extern TINT g_iSceneInitialised __asm__("g_iSceneInitialised");

// The second viewport (the GUI's): the 0x540-byte object made by
// ALoadingScreenViewport::ALoadingScreenViewport.
class ALoadingScreenViewport : public TViewport {
public:
    ALoadingScreenViewport() __asm__("__22ALoadingScreenViewport");
    TUINT8 m_aUnk440[0x100];
};

extern const TFLOAT g_fMainViewportMaxZ __asm__("g_fMainViewportMaxZ");

extern const TFLOAT g_fMainViewportMinZ __asm__("g_fMainViewportMinZ");

ARenderer::ARenderer()
    : m_iUnk04(0), m_pViewport(TNULL), m_pCameraObject(TNULL), m_pViewport2(TNULL), m_fFogEnd(70.0f), m_iUnk18(0), m_iUnk1C(0), m_iUnk20(0),
      m_iUnk24(0), m_iUnk30(0), m_oEmitter(this)
{
    m_bRenderWorld = TTRUE;
    m_pFreedBlock = TNULL;
    m_pSky = TNULL;
    m_iUnk54 = 0;
    m_iDialogAnswered = 0;
}

ARenderer::~ARenderer()
{
    TRenderInterface::ms_pSingleton->FlushDyingResources();
    TRenderInterface::ms_pSingleton->FlushDyingResources();
    TRenderInterface::ms_pSingleton->FlushDyingResources();
    TRenderInterface::ms_pSingleton->Destroy();
    delete TRenderInterface::ms_pSingleton;
}

// Hands the camera's frustum planes (turned around) to the entity manager
// and the model manager.
void ARenderer::UpdateFrustumPlanes()
{
    TRenderContext *pContext = TRenderInterface::ms_pSingleton->GetCurrentContext();
    TPlane aPlanes[6];
    pContext->GetWorldPlanes(aPlanes, 6);
    for (TINT i = 0; i < 6; i++) {
        TVector4 &rPlane = aPlanes[i].AsVector4();
        rPlane.x = -rPlane.x;
        rPlane.y = -rPlane.y;
        rPlane.z = -rPlane.z;
        rPlane.w = -rPlane.w;
    }
    if (ANTEntityManager::ms_iUnk04 != 0)
        ANTEntityManager::ms_pSingleton->UpdateVisibility(aPlanes, 6);
    TBOOL bModels = TTRUE;
    if (AStaticMeshManager::ms_pSingleton == TNULL)
        bModels = TFALSE;
    if (bModels)
        AStaticMeshManager::ms_pSingleton->CullItems(aPlanes, 6);
}

// The per-frame update: renders the world through the camera (or the
// split-screen viewports) and the GUI.
void ARenderer::Update(TFLOAT a_fDeltaTime)
{
    if (m_iDialogAnswered != 0) {
        m_iDialogAnswered = 0;
        return;
    }
    TINT iUnk74 = g_oTheApp.m_iInGame;
    TRenderInterfaceSlots *pRenderer = (TRenderInterfaceSlots *)TRenderInterface::ms_pSingleton;
    TBOOL bPlayer = TTRUE;
    AMoviePlayerSlots *pSingleton = AMoviePlayerSlots::ms_pSingleton;
    if (pSingleton == TNULL)
        bPlayer = TFALSE;
    AMoviePlayerSlots *pPlayer = TNULL;
    if (bPlayer)
        pPlayer = pSingleton;
    TINT iMovie = 0;
    if (pPlayer != TNULL) {
        if (pPlayer->Unk05() != 0)
            iMovie = 1;
    }
    ThrowFrameEvent();
    TGCBuffer::Unk7F2B3964();
    pRenderer->Unk05(a_fDeltaTime);
    pRenderer->Unk06();
    if (iMovie == 1)
        RenderMovie(a_fDeltaTime);
    if (iUnk74 == 1 && iMovie == 0) {
        TBOOL bMulti = TTRUE;
        if (AMultiViewportManager::ms_pSingleton == TNULL)
            bMulti = TFALSE;
        if (bMulti && AMultiViewportManager::ms_pSingleton->GetCurrentViewport() != 0) {
            if (g_oTheApp.m_iPaused == 0) {
                TINT iData;
                m_oEmitter.Throw(&iData);
                ::Update(g_pModelManager, a_fDeltaTime);
            }
            Render(AMultiViewportManager::ms_pSingleton, a_fDeltaTime);
        } else {
            AFreeCamera *pCamera = ACameraManager::ms_pSingleton->GetCurrentCamera();
            TMatrix44 mView = ((ACamera *)pCamera)->GetMatrix();
            mView.Multiply(((ACamera *)pCamera)->m_oMatrix.m_mShakeMatrix);
            SetCameraObject(&mView, (ACamera *)pCamera);
            TViewport_AllowDepthClear(m_pViewport, 0);
            RenderMainScene(a_fDeltaTime);
        }
    }
    if (m_bRenderWorld != 0) {
        TBOOL bGUI = TTRUE;
        if (AGUISystemView::ms_pSingleton == TNULL)
            bGUI = TFALSE;
        if (bGUI) {
            RenderGUIObject(0, a_fDeltaTime);
            if (iMovie == 0)
                Unk7F056808(a_fDeltaTime);
            TBOOL bUnk = TTRUE;
            if (*(TINT *)((TUINT8 *)AGUISystemView::ms_pSingleton->m_pUnk4 + 0x144) == 0)
                bUnk = TFALSE;
            if (bUnk)
                RenderGUIObject(1, a_fDeltaTime);
        }
        Unk7F2BA864(g_pT2GUI);
    }
    pRenderer->Unk07();
}

TBOOL ARenderer::Init()
{
    TOrderTable::CreateStaticData(0x244, 0x7D0);
    return CreateRenderer(this) == 1;
}

// The fog colour from 0 to 255. The name is made up.
static inline void SetFogColour(TRenderContext *a_pContext, TINT a_iR, TINT a_iG, TINT a_iB)
{
    a_pContext->m_FogColor.Set(a_iR / 255.0f, a_iG / 255.0f, a_iB / 255.0f, 0.0f);
}

// Creates the shaders, the model loader and the keyframe library manager,
// then sets the fog and the ambient colour from the lighting object.
TBOOL ARenderer::CreateShaders()
{
    (new AWorldShaderHAL)->Create();
    (new ASkinShaderHAL)->Create();
    (new AFXShaderHAL)->Create();
    (new ASysShaderHAL)->Create();
    (new ASpriteShaderHAL)->Create();
    CreateMainViewport();
    new AModelLoader;
    AModelLoader::CreateMaterials();
    new AKeyFrameLibraryManager;
    ALightingData *pLight = g_pLightingData;
    TINT iR = pLight->m_aucFogColour[0];
    TINT iG = pLight->m_aucFogColour[1];
    TINT iB = pLight->m_aucFogColour[2];
    TRenderContext *pContext = m_pViewport->m_pRenderCtx;
    SetFogColour(pContext, iR, iG, iB);
    pContext->SetFogDistance(m_fFogEnd * pLight->m_fFogScale, m_fFogEnd * pLight->m_fFogEndScale);
    TBOOL bFog = TTRUE;
    if (pLight->m_ucFogEnabled == 0)
        bFog = TFALSE;
    if (bFog)
        pContext->m_eFlags |= TRenderContext::FLAG_FOG;
    else
        pContext->m_eFlags &= ~TRenderContext::FLAG_FOG;
    SetAmbientColour();
    return TTRUE;
}

void ARenderer::CreateLoadingScreen(const TCHAR *a_szUnk)
{
    m_pSky = new ASkyDome;
    m_pSky->Init(a_szUnk);
}

void ARenderer::DestroyLoadingScreen()
{
    if (m_pSky)
        delete m_pSky;
    m_pSky = TNULL;
}

// Frees everything the render manager owns: the viewports, the camera
// object, the model loader, the keyframe library manager and the shaders.
void ARenderer::Shutdown()
{
    TFree(m_pFreedBlock);
    if (m_pSky)
        delete m_pSky;
    m_pSky = TNULL;
    if (m_pViewport)
        delete m_pViewport;
    if (m_pCameraObject)
        delete m_pCameraObject;
    if (m_pViewport2)
        delete m_pViewport2;
    DestroyMaterials();
    if (AModelLoader::ms_pSingleton)
        delete AModelLoader::ms_pSingleton;
    if (AKeyFrameLibraryManager::ms_pSingleton)
        delete AKeyFrameLibraryManager::ms_pSingleton;
    DestroyShader(AWorldShader::ms_pSingleton);
    DestroyShader(ASkinShader::ms_pSingleton);
    if (AFXShader::IsSingletonCreated())
        DestroyShader(AFXShader::ms_pSingleton);
    DestroyShader(AStaticInstanceShader::ms_pSingleton);
    DestroyShader(ASysShader::ms_pSingleton);
    DestroyShader(ASpriteShader::ms_pSingleton);
}

void ARenderer::ThrowFrameEvent()
{
    TINT iData;
    m_oEmitter.Throw(&iData);
}

// Two stripped functions' constants (1/30, 0.1, 0; 0.1, 0) sit here in the
// original's .rodata.
static TSTRIPPED TFLOAT ARenderer_StrippedStep(TFLOAT a_fTime)
{
    if (a_fTime > 1.0f / 30.0f)
        return 0.1f;
    return 0.0f;
}

static TSTRIPPED TFLOAT ARenderer_StrippedStep2(TBOOL a_bOn)
{
    return a_bOn ? 0.1f : 0.0f;
}

// Renders the world through the camera object into the main viewport:
// sets the camera and the fog up, then lets the managers draw.
void ARenderer::RenderMainScene(TFLOAT a_fDeltaTime)
{
    TViewport_AllowDepthClear(m_pViewport, 1);
    if (g_oTheApp.m_iPaused == 0) {
        TINT iData;
        m_oEmitter.Throw(&iData);
        ::Update(g_pModelManager, a_fDeltaTime);
    }
    TRenderInterface *pRenderer = TRenderInterface::ms_pSingleton;
    TViewport *pViewport = m_pViewport;
    TCameraObject *pCamera = m_pCameraObject;
    TMatrixStack *pStack = &pRenderer->m_oMatrixStack;
    TRenderContext *pOld = pRenderer->GetCurrentContext();
    pRenderer->SetCurrentContext(pViewport->m_pRenderCtx);
    pStack->Reset();
    pStack->Top().Identity();
    pViewport->Begin();
    pCamera->Render();
    pStack->Push(pViewport->m_pRenderCtx->m_oWorldViewMatrix);
    TCameraObject *pOldCamera = pViewport->m_pRenderCtx->m_pCamera;
    pViewport->m_pRenderCtx->m_pCamera = pCamera;
    TINT iUnk74 = g_oTheApp.m_iInGame;
    TRenderContext *pContext = TRenderInterface::ms_pSingleton->GetCurrentContext();
    pContext->SetModelViewMatrix(pContext->m_oWorldViewMatrix);
    TPlane aPlanes[6];
    pContext->GetWorldPlanes(aPlanes, 6);
    ACameraManager::ms_pSingleton->GetCurrentCamera()->SetViewPlanes(aPlanes, 6);
    if (iUnk74 != 0) {
        ALightingData *pLight = g_pLightingData;
        TINT iR = pLight->m_aucFogColour[0];
        TINT iG = pLight->m_aucFogColour[1];
        TINT iB = pLight->m_aucFogColour[2];
        TVector4 &rFog = pContext->m_FogColor;
        rFog.x = (TFLOAT)iR * (1.0f / 255.0f);
        rFog.w = 0.0f;
        rFog.y = (TFLOAT)iG * (1.0f / 255.0f);
        rFog.z = (TFLOAT)iB * (1.0f / 255.0f);
        pContext->SetFogDistance(m_fFogEnd * pLight->m_fFogScale, m_fFogEnd * pLight->m_fFogEndScale);
        TBOOL bFog = TTRUE;
        if (pLight->m_ucFogEnabled == 0)
            bFog = TFALSE;
        if (bFog)
            pContext->m_eFlags |= TRenderContext::FLAG_FOG;
        else
            pContext->m_eFlags &= ~TRenderContext::FLAG_FOG;
        TBOOL bSeq = TTRUE;
        if (ASSeqController::ms_pSingleton == TNULL)
            bSeq = TFALSE;
        if (bSeq && ASSeqController::ms_pSingleton->m_iOverridesFog != 0)
            pContext->SetFogDistance(m_fFogEnd * ASSeqController::ms_pSingleton->m_fFogStart,
                                     m_fFogEnd * ASSeqController::ms_pSingleton->m_fFogEnd);
        m_pViewport->SetBackgroundColor(pLight->m_aucSource1[0], pLight->m_aucSource1[1], pLight->m_aucSource1[2], 0x80);
        UpdateFrustumPlanes();
        TBOOL bUnk1 = TTRUE;
        if (AProjectileManager::ms_pSingleton == TNULL)
            bUnk1 = TFALSE;
        if (bUnk1)
            AProjectileManager::ms_pSingleton->UpdateBillboards();
        TBOOL bUnk2 = TTRUE;
        if (g_pEffectManagers == TNULL)
            bUnk2 = TFALSE;
        if (bUnk2)
            UpdateManagerBillboards(g_pEffectManagers);
        Render(g_pModelManager);
        TBOOL bModels = TTRUE;
        if (AStaticMeshManager::ms_pSingleton == TNULL)
            bModels = TFALSE;
        if (bModels)
            UpdateMeshes(AStaticMeshManager::ms_pSingleton);
        ATerrainInterface::ms_pSingleton->UpdateSections();
        if (m_pSky != TNULL && g_pLightingData->m_ucShowsSky != 0) {
            m_pSky->Update(a_fDeltaTime);
            Render(m_pSky);
        }
    }
    if (g_iSceneInitialised == 0) {
        TBOOL bTerrain = TTRUE;
        if (ATerrainInterface::ms_pSingleton == TNULL)
            bTerrain = TFALSE;
        if (bTerrain == TTRUE)
            ATerrainInterface::ms_pSingleton->UpdateSections();
    }
    ::Update(g_pParticleManager);
    pViewport->m_pRenderCtx->m_pCamera = pOldCamera;
    pStack->Pop();
    pViewport->End();
    pRenderer->BeginEndSceneHAL();
    m_pViewport2->Begin();
    m_pViewport2->End();
    pRenderer->SetCurrentContext(pOld);
}

// Draws one of the GUI manager's render objects (a_iIndex picks it).
void ARenderer::RenderGUIObject(TINT a_iIndex, TFLOAT)
{
    AGUIRenderObject *pObject = AGUISystemView::ms_pSingleton->m_apUnkC4[a_iIndex];
    TViewport *pViewport = pObject->GetViewport();
    TRenderInterface *pRenderer = TRenderInterface::ms_pSingleton;
    TRenderContext *pOld = pRenderer->GetCurrentContext();
    pRenderer->SetCurrentContext(pViewport->m_pRenderCtx);
    pViewport->m_pRenderCtx->SetAmbientColour(1.0f, 1.0f, 1.0f);
    pViewport->Begin();
    AGUIRenderHandler oUnk;
    oUnk.SetRenderObject(pObject);
    BeginGUI(&oUnk, pViewport);
    PaintGUI(&oUnk, pViewport);
    EndGUI(&oUnk, pViewport);
    pViewport->End();
    pRenderer->BeginEndSceneHAL();
    pRenderer->SetCurrentContext(pOld);
}

void ARenderer::RenderMovie(TFLOAT a_fDeltaTime)
{
    TBOOL bPlayer = AMoviePlayerSlots::ms_pSingleton != TNULL;
    AMoviePlayerSlots *pPlayer = TNULL;
    if (bPlayer)
        pPlayer = AMoviePlayerSlots::ms_pSingleton;
    if (pPlayer != TNULL)
        pPlayer->Unk10(a_fDeltaTime);
}

void ARenderer::Unk7F056808(TFLOAT) {}

// Sets the camera object up from a camera's matrix and projection settings.
void ARenderer::SetCameraObject(const TMatrix44 *a_pMatrix, ACamera *a_pCamera)
{
    m_pCameraObject->SetProjectionCentreX(a_pCamera->m_oMatrix.m_fProjectionCentreX);
    m_pCameraObject->SetProjectionCentreY(a_pCamera->m_oMatrix.m_fProjectionCentreY);
    m_pCameraObject->SetFOV(a_pCamera->m_oMatrix.m_fFOV);
    m_pCameraObject->GetTransformObject().SetMatrix(*a_pMatrix);
    m_pCameraObject->SetFar(m_fFogEnd);
    m_pCameraObject->SetNear(a_pCamera->m_oMatrix.m_fNear);
}

void ARenderer::GetScreenSize(TFLOAT *a_pOut)
{
    TFLOAT *pParams = (TFLOAT *)&m_pViewport->m_pRenderCtx->m_oParams;
    a_pOut[0] = pParams[2];
    a_pOut[1] = pParams[3];
}

// Two stripped functions' constants (the int-to-float double, 0; 0).
static TSTRIPPED TFLOAT ARenderer_StrippedToFloat(TINT a_iValue)
{
    TFLOAT fValue = (TFLOAT)a_iValue;
    return fValue > 0.0f ? fValue : 0.0f;
}

static TSTRIPPED TFLOAT ARenderer_StrippedZero()
{
    return 0.0f;
}

// Projects a view-space point to the screen (x and y of the point are
// replaced; both are 0 if it is in front of the near plane).
void ARenderer::ProjectToScreen(TVector3 *a_pPoint)
{
    TRenderContext *pOld = TRenderInterface::ms_pSingleton->GetCurrentContext();
    TRenderInterface::ms_pSingleton->SetCurrentContext(m_pViewport->m_pRenderCtx);
    m_pCameraObject->Render();
    TRenderInterface::ms_pSingleton->SetCurrentContext(pOld);
    TRenderContext *pContext = m_pViewport->m_pRenderCtx;
    TVector3 vView;
    const TRenderContext::PROJECTIONPARAMS &rProj = pContext->m_ProjParams;
    TMatrix44::TransformVector(vView, pContext->m_oWorldViewMatrix, *a_pPoint);
    if (vView.z < rProj.m_fNearClip) {
        a_pPoint->x = -100.0f;
        a_pPoint->y = -100.0f;
    } else {
        TFLOAT fInv = 1.0f / vView.z;
        TFLOAT fX = vView.x * fInv;
        TFLOAT fY = vView.y * fInv;
        TFLOAT fOutX = rProj.m_Proj.x * fX + pContext->m_ProjParams.m_Centre.x;
        TFLOAT fOutY = rProj.m_Proj.y * fY + rProj.m_Centre.y;
        a_pPoint->x = fOutX;
        a_pPoint->y = fOutY;
    }
}

// The screen position of a world point, as seen from a camera; TFALSE if it
// is behind the near plane.
TBOOL ARenderer::ProjectToScreen(void *a_pCamera, TVector4 *a_pPoint, TVector4 *a_pOut)
{
    TRenderContext *pOld = TRenderInterface::ms_pSingleton->GetCurrentContext();
    TRenderInterface::ms_pSingleton->SetCurrentContext(m_pViewport->m_pRenderCtx);
    m_pCameraObject->Render();
    TRenderInterface::ms_pSingleton->SetCurrentContext(pOld);
    TRenderContext::PROJECTIONPARAMS *pProj = &m_pViewport->m_pRenderCtx->m_ProjParams;
    TMatrix44 mView = ((ACamera *)a_pCamera)->GetMatrix();
    mView.InvertOrthogonal();
    TVector3 vView;
    TMatrix44::TransformVector(vView, mView, *(TVector3 *)a_pPoint);
    TFLOAT fInv = 1.0f / vView.z;
    a_pOut->x = pProj->m_Proj.x * (vView.x * fInv) + pProj->m_Centre.x;
    a_pOut->y = pProj->m_Proj.y * (vView.y * fInv) + pProj->m_Centre.y;
    if (vView.z < pProj->m_fNearClip || vView.z > pProj->m_fFarClip)
        return TFALSE;
    return TTRUE;
}

TBOOL ARenderer::IsOnScreen(TVector4 *a_pUnk1, TVector4 *a_pUnk2)
{
    return ConvertWorldToScreenClipped(a_pUnk1, a_pUnk2, 0.0f, 0.0f, 0.0f, 0.0f) == 0;
}

// The side codes: 1/2 off the left/right edge, 3/4 off the top/bottom, 5-8
// the corners (top left, top right, bottom left, bottom right).
TINT ARenderer::ConvertWorldToScreenClipped(TVector4 *a_pPoint, TVector4 *a_pScreen, TFLOAT a_fLeft, TFLOAT a_fRight, TFLOAT a_fTop,
                               TFLOAT a_fBottom)
{
    TRenderContext *pOld = TRenderInterface::ms_pSingleton->GetCurrentContext();
    TRenderInterface::ms_pSingleton->SetCurrentContext(m_pViewport->m_pRenderCtx);
    m_pCameraObject->Render();
    TRenderInterface::ms_pSingleton->SetCurrentContext(pOld);
    const TRenderContext::VIEWPORTPARAMS &rParams = m_pViewport->m_pRenderCtx->GetViewportParams();
    TFLOAT fWidth = rParams.fWidth;
    TFLOAT fHeight = rParams.fHeight;

    TVector4 vCamera = ACameraManager::ms_pSingleton->GetCurrentCamera()->GetMatrix().AsBasisVector4(BASISVECTOR_TRANSLATION);
    TVector4 vForward = ACameraManager::ms_pSingleton->GetCurrentCamera()->GetMatrix().AsBasisVector4(BASISVECTOR_FORWARD);
    vForward.w = 1.0f;
    TVector4 vDown = ACameraManager::ms_pSingleton->GetCurrentCamera()->GetMatrix().AsBasisVector4(BASISVECTOR_UP);
    vDown.Negate3();
    vDown.w = 1.0f;
    TVector4 vDelta;
    vDelta.Substract(*a_pPoint, vCamera);
    vDelta.Normalise();
    if (vDelta.AsVector3().MagnitudeSq() < 0.1f * 0.1f) {
        a_pScreen->y = a_pScreen->x = -1.0f;
        return 9;
    }

    TBOOL bInX;
    TBOOL bInY;
    TBOOL bLeft = TFALSE;
    TBOOL bTop = TFALSE;
    TFLOAT fHalfFOV = ACameraManager::ms_pSingleton->GetCurrentCamera()->m_oMatrix.m_fFOV * 0.5f;
    TFLOAT fHalfFOVY = fHalfFOV * fHeight / fWidth;
    TFLOAT fHalfHeight = fHeight * 0.5f;
    TFLOAT fHalfWidth = fWidth * 0.5f;
    TFLOAT fMaxLeft = fHalfFOV * (fHalfWidth - a_fLeft) / fHalfWidth;
    TFLOAT fMaxRight = fHalfFOV * (fHalfWidth - a_fRight) / fHalfWidth;
    TFLOAT fMaxTop = fHalfFOVY * (fHalfHeight - a_fTop) / fHalfHeight;
    TFLOAT fMaxBottom = fHalfFOVY * (fHalfHeight - a_fBottom) / fHalfHeight;
    TFLOAT fUp = TVector4::DotProduct3(vDown, vDelta);
    TVector4 vFlat = vDelta - vDown * fUp;
    if (vFlat.MagnitudeSq() < 0.0001f) {
        a_pScreen->x = fHalfWidth;
        bInX = TFALSE;
        bInY = TFALSE;
        if (fUp > 0.0f)
            a_pScreen->y = a_fTop;
        else
            a_pScreen->y = fHeight - a_fBottom;
    } else {
        vFlat.Normalise();
        TFLOAT fCos = TVector4::DotProduct3(vFlat, vForward);
        TMath::Clip(fCos, -1.0f, 1.0f);
        TVector4 vSide;
        vSide.CrossProduct(vFlat, vForward);
        TFLOAT fSide = vSide.DotProduct3(vDown);
        TFLOAT fAngle = acosf(fCos) * TMath::Sign(fSide);
        if (fAngle >= -fMaxLeft && fAngle <= fMaxRight) {
            bInX = TTRUE;
            a_pScreen->x = (fWidth * fAngle / fHalfFOV + fWidth) * 0.5f;
        } else if (fAngle < 0.0f) {
            a_pScreen->x = a_fLeft;
            bInX = TFALSE;
            bLeft = TTRUE;
        } else {
            a_pScreen->x = fWidth - a_fRight;
            bInX = TFALSE;
        }

        TFLOAT fCosY = TVector4::DotProduct3(vFlat, vDelta);
        TMath::Clip(fCosY, -1.0f, 1.0f);
        TFLOAT fAngleY = acosf(fCosY) * TMath::Sign(-fUp);
        if (fAngleY >= -fMaxTop && fAngleY <= fMaxBottom) {
            bInY = TTRUE;
            a_pScreen->y = (fHeight * fAngleY / fHalfFOVY + fHeight) * 0.5f;
        } else if (fAngleY < 0.0f) {
            a_pScreen->y = a_fTop;
            bTop = TTRUE;
            bInY = TFALSE;
        } else {
            a_pScreen->y = fHeight - a_fBottom;
            bInY = TFALSE;
        }
    }

    if (!bInX && bInY)
        return bLeft ? 1 : 2;
    if (bInX && !bInY)
        return bTop ? 3 : 4;
    if (!bInX && !bInY) {
        if (bTop)
            return bLeft ? 5 : 6;
        return !bLeft ? 8 : 7;
    }
    return 0;
}

// A ray from a camera through a screen position: the origin and the
// direction in world space.
void ARenderer::GetScreenRay(ACamera *a_pCamera, const TVector2 *a_pScreen, TVector3 *a_pOrigin, TVector3 *a_pDir)
{
    TQuaternion oRot;
    TQuaternion *pRot = &oRot;
    const TVector3 *pPos = (const TVector3 *)&a_pCamera->GetMatrix().AsBasisVector4(BASISVECTOR_TRANSLATION);
    TMatrix44::MatToQuat(*pRot, a_pCamera->GetMatrix());
    GetScreenRay(pPos, pRot, a_pScreen, a_pOrigin, a_pDir);
}

void ARenderer::GetScreenRay(const TVector3 *a_pPos, const TQuaternion *a_pRot, const TVector2 *a_pScreen,
                               TVector3 *a_pOrigin, TVector3 *a_pDir)
{
    TRenderContext *pOld = TRenderInterface::ms_pSingleton->GetCurrentContext();
    TRenderInterface::ms_pSingleton->SetCurrentContext(m_pViewport->m_pRenderCtx);
    m_pCameraObject->Render();
    TRenderInterface::ms_pSingleton->SetCurrentContext(pOld);
    TRenderContext::PROJECTIONPARAMS *pProj = &m_pViewport->m_pRenderCtx->m_ProjParams;
    TVector3 vRay;
    vRay.x = (a_pScreen->x - pProj->m_Centre.x) / pProj->m_Proj.x;
    vRay.y = (a_pScreen->y - pProj->m_Centre.y) / pProj->m_Proj.y;
    vRay.z = 1.0f;
    TMatrix44 mRot;
    mRot.SetFromQuaternion(*a_pRot);
    *(TVector3 *)&mRot.GetTranslation() = *a_pPos;
    TMatrix44::TransformVector(*a_pDir, mRot, vRay);
    *a_pOrigin = TVector3::VEC_ZERO;
    TMatrix44::TransformVector(*a_pOrigin, mRot, *a_pOrigin);
    *a_pDir -= *a_pOrigin;
    a_pDir->Normalize();
}

// A stripped function's constants (4, 0.5).
static TSTRIPPED TFLOAT ARenderer_StrippedScale(TBOOL a_bOn)
{
    return a_bOn ? 4.0f : 0.5f;
}

// Makes the two viewports and the camera object.
void ARenderer::CreateMainViewport()
{
    TRenderDisplayMode *pMode = TRenderInterface::ms_pSingleton->GetCurrentDisplayParams();
    m_pViewport = new TViewport(TTRUE);
    m_pViewport->SetX(0.0f);
    m_pViewport->SetY(0.0f);
    m_pViewport->SetWidth((TFLOAT)((TINT *)pMode)[0]);
    m_pViewport->SetHeight((TFLOAT)((TINT *)pMode)[1]);
    TFLOAT fMinZ = g_fMainViewportMinZ;
    m_pViewport->SetMinZ(fMinZ);
    TFLOAT fMaxZ = g_fMainViewportMaxZ;
    m_pViewport->SetMaxZ(fMaxZ);
    m_pViewport->AllowBackgroundClear(TTRUE);
    m_pViewport->AllowDepthClear(TTRUE);
    m_pViewport->SetBackgroundColor(g_pLightingData->m_aucSource1[0], g_pLightingData->m_aucSource1[1],
                                g_pLightingData->m_aucSource1[2], g_pLightingData->m_aucSource1[3]);
    m_pViewport->m_aUnk18 = TTRUE;
    m_pViewport->EnableDefaultBeginRender(TTRUE);
    m_pCameraObject = new TCameraObject;
    m_pViewport2 = new ALoadingScreenViewport;
    m_pViewport2->SetX(0.0f);
    m_pViewport2->SetY(0.0f);
    m_pViewport2->SetWidth((TFLOAT)((TINT *)pMode)[0]);
    m_pViewport2->SetHeight((TFLOAT)((TINT *)pMode)[1]);
    m_pViewport2->SetMinZ(fMinZ);
    m_pViewport2->SetMaxZ(fMaxZ);
    m_pViewport2->AllowBackgroundClear(TFALSE);
    m_pViewport2->AllowDepthClear(TFALSE);
    m_pViewport2->m_aUnk18 = TTRUE;
    m_pViewport2->EnableDefaultBeginRender(TTRUE);
}

void ARenderer::Unk7F057484()
{
    m_pViewport2->Unk01();
    m_pViewport->Unk01();
}

// The original's last function constant, -1.0f, belongs to no function left
// in the file (a stripped one).
static TSTRIPPED TFLOAT ARenderer_StrippedMinusOne() { return -1.0f; }
