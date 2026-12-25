// Unit 0x7F06A114-0x7F06D3C0: the world that loads a level (ALevelWorld, g_pLevelWorld).
#include <new>
#include "game/AAINetwork.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AApplication.h"
#include "game/AGUITextureFactory.h"
#include "game/ALoadingScreenState.h"
#include "game/ASkinShader.h"
#include "game/ANTEntityManager.h"
#include "game/ASSeqController.h"
#include "game/AEnemyManager.h"
#include "game/AProjectileManager.h"
#include "game/ALevelPieceManager.h"
#include "game/APlayerManager.h"
#include "game/AEffectManagers.h"
#include "game/ANTCharEntity.h"
#include "game/APropPlatform.h"
#include "game/ATerrainInterface.h"
#include "toshi/TRenderInterface.h"
#include "game/ALevelWorld.h"
#include "toshi/TKernelInterface.h"
#include "game/AWeatherManager.h"
#include "game/ASoundBankLoader.h"
#include "game/ALevelPackLoader.h"
#include "game/AJoinManager.h"
#include "game/AHudData.h"
#include "game/ACamera.h"
#include "game/APlayerEntity.h"
#include "game/ADanny.h"
#include "game/ABob.h"
#include "game/ATimmy.h"
#include "game/AJimmy.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/ARewardPickups.h"
#include "game/AGUISystem.h"
#include "game/AKeyFrameLibraryManager.h"
#include "game/AModelManager.h"
#include "game/AStaticMeshManager.h"
#include "game/AHudShownState.h"
#include "game/APowerupData.h"
#include "game/ASubquestItemManager.h"
#include "game/AMultiViewportManager.h"
#include "game/ACollisionObject.h"
#include "game/AEntityParamList.h"
#include "game/AEntityParams.h"
#include "game/ACollisionFunctor.h"
#include "game/ACollisionManager2.h"
#include "toshi/TMath.h"
#include "toshi/TDebug.h"
#include "toshi/TMemory.h"
#include "toshi/TModel.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TPlane.h"
#include "toshi/TPString8Static.h"
#include "toshi/TSkeleton.h"
#include "toshi/TStringManager.h"

// The mesh a_i of the list's set, with the offset first in the address
// as the original has it.
#define MESH(a_i) (*(ACollisionModelView **)((a_i) * 4 + (TUINT)m_pSet->GetMeshes()))


extern const TFLOAT g_fEpsilon;

void PrintMemInfo(const TCHAR *a_szName, TMemory::MemBlock *a_pMemBlock);

// The property names of the camera and region file (levelnfo.trb).
static TPString8Static s_strCameraControlPoints("cameracontrolpoints");

static TPString8Static s_strCameraCount("cameracount");

static TPString8Static s_strCameras("cameras");

static TPString8Static s_strCamera("camera");

static TPString8Static s_strRegionCount("regioncount");

static TPString8Static s_strRegions("regions");

static TPString8Static s_strRegion("region");

static TPString8Static s_strEye("eye");

static TPString8Static s_strTarget("target");

static TPString8Static s_strFov("fov");

static TPString8Static s_strId("id");

static TPString8Static s_strType("type");

static TPString8Static s_strCenter("center");

static TPString8Static s_strAxis0("axis0");

static TPString8Static s_strAxis1("axis1");

static TPString8Static s_strAxis2("axis2");

static TPString8Static s_strExtent0("extent0");

static TPString8Static s_strExtent1("extent1");

static TPString8Static s_strExtent2("extent2");

static TPString8Static s_strMulticam("multicam");

// The save-load unit's file reader (game/SaveLoad.cpp; its name lists four
// arguments, the code reads five).
void OpenPack(ALevelPackLoader *a_pLoader, const TCHAR *a_szFileName, ALevelPackLists *a_pLists, TBOOL a_bUnk,
                 TBOOL a_bUnk2) __asm__("OpenPack__FPviii");

TBOOL UpdatePack(void *a_pLoader);

// Loads the global TRB and its symbol (LoadTRB, game/ATRBLoad.cpp).
void LoadTRB(TTRB **a_ppTRB, void **a_ppSymbol, const TCHAR *a_szName) __asm__("LoadTRB__FPP4TTRBPPvPCc");

extern TTRB *g_pPlayerAIParamsTRB __asm__("g_pPlayerAIParamsTRB");

extern void *g_piPlayerAIParams __asm__("g_piPlayerAIParams");

extern const TCHAR *g_szPlayerAIParamsFile __asm__("g_szPlayerAIParamsFile");

extern TINT g_iUseCutsceneModels __asm__("g_iUseCutsceneModels");

// Clears the global TRB and its symbol (UnloadTRB, game/ATRBLoad.cpp).
void UnloadTRB(TTRB **a_ppTRB, void **a_ppSymbol) __asm__("UnloadTRB__FPP4TTRBPPv");


// The skin textures of the two phase materials: the names of three textures
// for each slot.
struct APhaseTextureNames {
    const TCHAR *m_szSkin;
    const TCHAR *m_szTable;
    const TCHAR *m_szMask;
};

extern const APhaseTextureNames g_aPhaseTextureNames[2] __asm__("g_aPhaseTextureNames");

ALevelWorld::ALevelWorld(const ALevelLoadParams *a_pParams, TINT a_iUnk)
    : m_pTerrain(TNULL), m_pLevelInfo(TNULL), m_pTRB(TNULL), m_uiNumCameras(0), m_pCameras(TNULL),
      m_uiNumRegions(0), m_pRegions(TNULL), m_iLoadingStep(0), m_iCreatesPlayers(a_iUnk), m_iPhaseTextures(0),
      m_iLevelTextures(0), m_pLoader(TNULL)
{
    TUtil::MemCopy(&m_oParams, a_pParams, sizeof(m_oParams));
    // Only the first 33 words: half the step table.
    TUtil::MemClear(m_aSteps, 33 * sizeof(TFLOAT));
    TUtil::MemClear(m_aPhases, sizeof(m_aPhases));
    new ALevelPieceManager();
    if (m_oParams.m_szDirectory != TNULL) {
        m_pTRB = new TTRB();
        TString8 strFileName;
        strFileName.Format("%slevelnfo.trb", m_oParams.m_szDirectory);
        if (m_pTRB->Load(strFileName.m_pBuffer, 0) == 0)
            m_pLevelInfo = m_pTRB->GetSymbolAddress("Main");
    }
}

void ALevelWorld::CreatePlayers()
{
    ANTEntityManager *pManager = ANTEntityManager::ms_pSingleton;
    APlayerEntity *pTimmy = TNULL;
    APlayerEntity *pJimmy = TNULL;
    APlayerEntity *pBob = TNULL;
    APlayerEntity *pDanny = TNULL;
    T2SList<ANTWorldEntity>::Iterator it = pManager->m_oEntities.Begin();
    T2SList<ANTWorldEntity>::Iterator end = pManager->m_oEntities.End();
    for (; it != end; it++) {
        if (((ANTWorldEntity *)it)->IsA(&AJimmy::ms_oClass) == TTRUE) {
            pJimmy = (APlayerEntity *)(ANTWorldEntity *)it;
            continue;
        }
        if (((ANTWorldEntity *)it)->IsA(&ATimmy::ms_oClass) == TTRUE) {
            pTimmy = (APlayerEntity *)(ANTWorldEntity *)it;
            continue;
        }
        if (((ANTWorldEntity *)it)->IsA(&ABob::ms_oClass) == TTRUE) {
            pBob = (APlayerEntity *)(ANTWorldEntity *)it;
            continue;
        }
        if (((ANTWorldEntity *)it)->IsA(&ADanny::ms_oClass) == TTRUE) {
            pDanny = (APlayerEntity *)(ANTWorldEntity *)it;
        }
    }
    if (pJimmy == TNULL) {
        pJimmy = (APlayerEntity *)pManager->CreateEntity(&AJimmy::ms_oClass);
        pJimmy->SetPosition(TVector4(0.0f, -2.5f, 0.0f, 1.0f));
    }
    if (pTimmy == TNULL) {
        pTimmy = (APlayerEntity *)pManager->CreateEntity(&ATimmy::ms_oClass);
        pTimmy->SetPosition(TVector4(1.0f, -2.5f, 0.0f, 1.0f));
    }
    if (pBob == TNULL) {
        pBob = (APlayerEntity *)pManager->CreateEntity(&ABob::ms_oClass);
        pBob->SetPosition(TVector4(2.0f, -2.5f, 0.0f, 1.0f));
    }
    if (pDanny == TNULL) {
        pDanny = (APlayerEntity *)pManager->CreateEntity(&ADanny::ms_oClass);
        pDanny->SetPosition(TVector4(3.0f, -2.5f, 0.0f, 1.0f));
    }
    APlayerManager::ms_pSingleton->SetPlayers(pJimmy, pTimmy, pBob, pDanny);
    AHudBarData *pHud = AHudData::ms_pSingleton->m_pBars;
    pJimmy->CreateMessageBox();
    pTimmy->CreateMessageBox();
    pDanny->CreateMessageBox();
    pBob->CreateMessageBox();
    AHudPair oPosJimmy(pHud->m_fJimmyX, pHud->m_fJimmyY);
    AHudPair oSizeJimmy(pHud->m_fJimmyNameX, pHud->m_fJimmyNameY);
    pJimmy->CreateHUD(oPosJimmy, oSizeJimmy, pHud->m_fHudWidth, pHud->m_fHudHeight, pHud->m_fJimmyAngle, 8, 8, 1);
    ((ACharacterHudElement *)pJimmy->m_iHudElement)->SetWeaponAttachment(7, 7);
    ((ACharacterHudElement *)pJimmy->m_iHudElement)->SetWeaponScale(pHud->m_fJimmyScale);
    AHudPair oPosTimmy(pHud->m_fTimmyX, pHud->m_fTimmyY);
    AHudPair oSizeTimmy(pHud->m_fTimmyNameX, pHud->m_fTimmyNameY);
    pTimmy->CreateHUD(oPosTimmy, oSizeTimmy, pHud->m_fHudWidth, pHud->m_fHudHeight, pHud->m_fTimmyAngle, 2, 2, 0);
    ((ACharacterHudElement *)pTimmy->m_iHudElement)->SetWeaponScale(pHud->m_fTimmyScale);
    AHudPair oPosDanny(pHud->m_fDannyX, pHud->m_fDannyY);
    AHudPair oSizeDanny(pHud->m_fDannyNameX, pHud->m_fDannyNameY);
    pDanny->CreateHUD(oPosDanny, oSizeDanny, pHud->m_fHudWidth, pHud->m_fHudHeight, pHud->m_fDannyAngle, 7, 7, 0);
    ((ACharacterHudElement *)pDanny->m_iHudElement)->SetWeaponScale(pHud->m_fDannyScale);
    AHudPair oPosBob(pHud->m_fBobX, pHud->m_fBobY);
    AHudPair oSizeBob(pHud->m_fBobNameX, pHud->m_fBobNameY);
    pBob->CreateHUD(oPosBob, oSizeBob, pHud->m_fHudWidth, pHud->m_fHudHeight, pHud->m_fBobAngle, 5, 5, 1);
    ((ACharacterHudElement *)pBob->m_iHudElement)->SetWeaponScale(pHud->m_fBobScale);
    pJimmy->SetHumanControlled(0);
    pBob->SetHumanControlled(0);
    pDanny->SetHumanControlled(0);
    pTimmy->SetHumanControlled(0);
    AJoinManager::ms_pSingleton->AssignPlayers();
}

ALevelWorld::~ALevelWorld()
{
    if (m_pCameras != TNULL) {
        delete[] m_pCameras;
        m_pCameras = TNULL;
        m_uiNumCameras = 0;
    }
    if (m_pRegions != TNULL) {
        delete[] m_pRegions;
        m_pRegions = TNULL;
        m_uiNumRegions = 0;
    }
    UnloadTRB(&g_pPlayerAIParamsTRB, &g_piPlayerAIParams);
    delete APlayerManager::ms_pSingleton;
    ARewardPickups::ms_pSingleton->DestroyPickups();
    delete ARewardPickups::ms_pSingleton;
    ARenderer::ms_pSingleton->DestroyLoadingScreen();
    delete ASubquestItemManager::ms_pSingleton;
    delete APowerupData::ms_pSingleton;
    delete AMultiViewportManager::ms_pSingleton;
    delete AProjectileManager::ms_pSingleton;
    delete AEnemyManager::ms_pSingleton;
    delete ASSeqController::ms_pSingleton;
    delete ANTEntityManager::ms_pSingleton;
    delete AAINetwork::ms_pSingleton;
    delete AHudShownState::ms_pSingleton;
    delete AEffectManagers::ms_pSingleton;
    ARenderer::UnloadLighting();
    AStaticMeshManager::ms_pSingleton->ClearItems();
    DestroyPhaseMaterials();
    if (m_iPhaseTextures != 0) {
        ATextureLibraryManager::ms_pSingleton->UnloadLibrary(m_iPhaseTextures);
        m_iPhaseTextures = 0;
    }
    AParticleManager::ms_pSingleton->Clear();
    ALevelPieceManager::ms_pSingleton->UnloadPieces();
    if (m_pTerrain != TNULL) {
        m_pTerrain->DestroyResource();
        m_pTerrain = TNULL;
    }
    AAnimatableObjectManager::ms_pSingleton->DeleteTypes();
    for (TINT i = 0; i < m_oLists.m_oModels.Size(); i++)
        AModelManager::ms_pSingleton->UnloadModel(m_oLists.m_oModels[i]);
    m_oLists.m_oModels.Clear();
    AModelManager::ms_pSingleton->UnloadAll();
    AAnimatableObjectManager::ms_pSingleton->RemoveAllTypes();
    for (TINT i = 0; i < m_oLists.m_oKeyLibraries.Size(); i++)
        AKeyFrameLibraryManager::ms_pSingleton->UnrefLibrary(m_oLists.m_oKeyLibraries[i]);
    m_oLists.m_oKeyLibraries.Clear();
    if (m_iLevelTextures != 0) {
        ATextureLibraryManager::ms_pSingleton->UnloadLibrary(m_iLevelTextures);
        m_iLevelTextures = 0;
    }
    ALevelPieceManager::ms_pSingleton->UnloadPieceLibraries();
    delete ALevelPieceManager::ms_pSingleton;
    for (TINT i = 0; i < m_oLists.m_oTextureLibraries.Size(); i++)
        ATextureLibraryManager::ms_pSingleton->UnloadLibrary((TINT)m_oLists.m_oTextureLibraries.At(i));
    m_oLists.m_oTextureLibraries.Clear();
    TRenderInterface::ms_pSingleton->FlushDyingResources();
    delete ACollisionManager2::ms_pSingleton;
    AGUISystem::ms_pSingleton->Shutdown();
    AGUISystem::ms_pSingleton->m_pTextureFactory->InvalidateAll();
    if (m_pTRB != TNULL) {
        delete m_pTRB;
        m_pLevelInfo = TNULL;
    }
}

void ALevelWorld::Update(TFLOAT a_fDeltaTime)
{
    ALevelPieceManager *pUnk80195C50 = ALevelPieceManager::ms_pSingleton;
    pUnk80195C50->Update(ACameraManager::ms_pSingleton->GetCurrentCamera());
    AAINetwork::ms_pSingleton->Unk7F1AFBB8(a_fDeltaTime);
    ANTEntityManager::ms_pSingleton->Update(a_fDeltaTime);
    APlayerManager::ms_pSingleton->Update(a_fDeltaTime);
    AProjectileManager::ms_pSingleton->Update(a_fDeltaTime);
    AEnemyManager::ms_pSingleton->Update(a_fDeltaTime);
    AEffectManagers::ms_pSingleton->UpdateManagers(a_fDeltaTime);
    ASSeqController::ms_pSingleton->Update(a_fDeltaTime);
}

void ALevelWorld::RebuildTerrain(const ALevelLoadParams *a_pParams, T2DynamicVector<TString8> *a_pNames)
{
    if (m_pTerrain != TNULL) {
        m_pTerrain->DestroyResource();
        m_pTerrain = TNULL;
    }
    TRenderInterface::GetSingleton()->FlushDyingResources();
    AModelNameList oNames;
    oNames.m_apszNames00 = (const TCHAR **)a_pParams->m_iTerrainNames;
    oNames.m_iNumNames04 = a_pParams->m_iNumTerrainNames;
    oNames.m_pNameVector08 = a_pNames;
    TResource &rResource = *TRenderInterface::GetSingleton()->CreateResource(&ATerrainInterface::ms_oClass, TNULL, TNULL);
    m_pTerrain = &static_cast<ATerrainInterface &>(rResource);
    m_pTerrain->LoadSections(&oNames);
}

TBOOL ALevelWorld::LoadLevelInfo(const TString8 &a_rcFileName)
{
    // Unused, as in ASSeqController's loader: their constructors zero two
    // stack words.
    TQList<PProperty>::Iterator it;
    TQList<PProperty>::Iterator itEnd;
    PPropertyReader *pReader = new PPropertyReader();
    PProperties oProperties;
    if (!pReader->Load(a_rcFileName, oProperties, TFALSE)) {
        if (pReader != TNULL)
            delete pReader;
        return TFALSE;
    }
    PProperties *pControlPoints = oProperties.GetPropertiesNamed(s_strCameraControlPoints.m_oString);
    pControlPoints->GetOptionalPropertyValue(m_uiNumCameras, s_strCameraCount.m_oString);
    m_pCameras = new ALevelCamera[m_uiNumCameras];
    LoadCameras(pControlPoints->GetProperty(s_strCameras.m_oString)->GetProperties());
    pControlPoints->GetOptionalPropertyValue(m_uiNumRegions, s_strRegionCount.m_oString);
    m_pRegions = new ACameraRegion[m_uiNumRegions];
    LoadRegions(pControlPoints->GetProperty(s_strRegions.m_oString)->GetProperties());
    if (pReader != TNULL)
        delete pReader;
    FindNeighbours();
    return TTRUE;
}

void ALevelWorld::LoadCameras(const PProperties *a_pCameras)
{
    TQList<PProperty>::Iterator it = a_pCameras->m_llProperties.Begin();
    TQList<PProperty>::Iterator itEnd = (PProperty *)a_pCameras->m_llProperties.End();
    for (TINT i = 0; it != itEnd; ++it, i++) {
        const PProperties *pProperties = it->GetValue().GetProperties();
        TVector4 vTarget;
        TVector4 vEye;
        TPString8 strType;
        TFLOAT fFov;
        TINT iId;
        pProperties->GetOptionalPropertyValue(vTarget, s_strTarget.m_oString);
        pProperties->GetOptionalPropertyValue(vEye, s_strEye.m_oString);
        pProperties->GetOptionalPropertyValue(fFov, s_strFov.m_oString);
        pProperties->GetOptionalPropertyValue(strType, s_strType.m_oString);
        pProperties->GetOptionalPropertyValue(iId, s_strRegion.m_oString);
        m_pCameras[i].m_vTarget.Set((const TVector3 &)vTarget);
        m_pCameras[i].m_vEye.Set((const TVector3 &)vEye);
        TFLOAT fRadians = fFov * 0.017453294f;
        m_pCameras[i].m_fFov = fRadians;
        m_pCameras[i].m_iId = iId;
        if (TStringManager::String8CompareNoCase(strType.GetString(), "fixed", -1) == 0)
            m_pCameras[i].m_iType = 1;
        else if (TStringManager::String8CompareNoCase(strType.GetString(), "freeni", -1) == 0)
            m_pCameras[i].m_iType = 4;
        else if (TStringManager::String8CompareNoCase(strType.GetString(), "free", -1) == 0)
            m_pCameras[i].m_iType = 2;
        else if (TStringManager::String8CompareNoCase(strType.GetString(), "staticni", -1) == 0)
            m_pCameras[i].m_iType = 3;
        else if (TStringManager::String8CompareNoCase(strType.GetString(), "static", -1) == 0)
            m_pCameras[i].m_iType = 0;
        else if (TStringManager::String8CompareNoCase(strType.GetString(), "ni", -1) == 0)
            m_pCameras[i].m_iType = 5;
        else
            m_pCameras[i].m_iType = 1;
        if (pProperties->GetProperty(s_strMulticam.m_oString) != TNULL) {
            ALevelCameraBase *pChild = new ALevelCameraBase();
            const PProperties *pChildProperties = pProperties->GetProperty(s_strMulticam.m_oString)->GetProperties();
            pChildProperties->GetOptionalPropertyValue(*(TQuaternion *)&pChild->m_vTarget, s_strTarget.m_oString);
            pChildProperties->GetOptionalPropertyValue(*(TQuaternion *)&pChild->m_vEye, s_strEye.m_oString);
            pChildProperties->GetOptionalPropertyValue(fFov, s_strFov.m_oString);
            pChildProperties->GetOptionalPropertyValue(pChild->m_iType, s_strType.m_oString);
            pChild->m_fFov = fFov * 0.017453294f;
            pChild->m_iId = iId;
            m_pCameras[i].m_pChild = pChild;
        }
    }
}

void ALevelWorld::LoadRegions(const PProperties *a_pRegions)
{
    TQList<PProperty>::Iterator it = a_pRegions->m_llProperties.Begin();
    TQList<PProperty>::Iterator itEnd = (PProperty *)a_pRegions->m_llProperties.End();
    for (TINT i = 0; it != itEnd; ++it, i++) {
        const PProperties *pProperties = it->GetValue().GetProperties();
        // DEADLOCAL: 32 bytes of the original's frame that no instruction
        // touches; the function matches only with an unused local here. Its
        // type and name are guesses (the camera reader (fn_7F06B158) has its
        // target and eye at these offsets).
        TVector4 vTarget;
        TVector4 vEye;
        TVector4 vCenter;
        TVector4 vAxis0;
        TVector4 vAxis1;
        TVector4 vAxis2;
        TINT iId;
        TFLOAT fExtent0;
        TFLOAT fExtent1;
        TFLOAT fExtent2;
        pProperties->GetOptionalPropertyValue(iId, s_strId.m_oString);
        pProperties->GetOptionalPropertyValue(vCenter, s_strCenter.m_oString);
        pProperties->GetOptionalPropertyValue(vAxis0, s_strAxis0.m_oString);
        pProperties->GetOptionalPropertyValue(vAxis1, s_strAxis1.m_oString);
        pProperties->GetOptionalPropertyValue(vAxis2, s_strAxis2.m_oString);
        pProperties->GetOptionalPropertyValue(fExtent0, s_strExtent0.m_oString);
        pProperties->GetOptionalPropertyValue(fExtent1, s_strExtent1.m_oString);
        pProperties->GetOptionalPropertyValue(fExtent2, s_strExtent2.m_oString);
        m_pRegions[i].m_vCenter.Set((const TVector3 &)vCenter);
        m_pRegions[i].m_avAxes[0].Set((const TVector3 &)vAxis0);
        m_pRegions[i].m_avAxes[1].Set((const TVector3 &)vAxis1);
        m_pRegions[i].m_avAxes[2].Set((const TVector3 &)vAxis2);
        m_pRegions[i].m_avAxes[0].Normalise();
        m_pRegions[i].m_avAxes[1].Normalise();
        m_pRegions[i].m_avAxes[2].Normalise();
        m_pRegions[i].m_afExtents[0] = fExtent0;
        m_pRegions[i].m_afExtents[1] = fExtent1;
        m_pRegions[i].m_afExtents[2] = fExtent2;
        m_pRegions[i].m_iId = iId;
    }
    for (TUINT i = 0; i < m_uiNumCameras; i++) {
        if (m_pCameras[i].m_iType == 0 || m_pCameras[i].m_iType == 3) {
            for (TUINT j = 0; j < m_uiNumRegions; j++) {
                if (m_pRegions[j].m_iId == m_pCameras[i].m_iId) {
                    m_pRegions[j].m_iCamera = i;
                    break;
                }
            }
        }
    }
}

// The separating-axis test of two oriented boxes, in the shape of Eberly's
// (Wild Magic) box-box test: the three axes of each box, then the nine
// cross products of one axis of each. A pair of axes that is nearly
// parallel makes the cross products useless, so the test stops after the
// six face axes (the boxes then overlap). The dot products go through
// DotProduct3: its reference parameters keep &D in one saved register.
TBOOL ACameraRegion::Overlaps(const ACameraRegion &a_rOther) const
{
    const TFLOAT fCutoff = 1.0f - g_fEpsilon;
    TBOOL bExistsParallelPair = TFALSE;
    TINT i;

    const TVector4 *A = m_avAxes;
    const TVector4 *B = a_rOther.m_avAxes;
    const TFLOAT *EA = m_afExtents;
    const TFLOAT *EB = a_rOther.m_afExtents;

    TVector4 D = m_vCenter - a_rOther.m_vCenter;

    TFLOAT C[3][3];
    TFLOAT AbsC[3][3];
    TFLOAT AD[3];
    TFLOAT r0, r1, r;
    TFLOAT r01;

    for (i = 0; i < 3; i++) {
        C[0][i] = TVector4::DotProduct3(A[0], B[i]);
        AbsC[0][i] = __builtin_fabsf(C[0][i]);
        if (AbsC[0][i] > fCutoff)
            bExistsParallelPair = TTRUE;
    }
    AD[0] = TVector4::DotProduct3(A[0], D);
    r = __builtin_fabsf(AD[0]);
    r1 = EB[0] * AbsC[0][0] + EB[1] * AbsC[0][1] + EB[2] * AbsC[0][2];
    r01 = EA[0] + r1;
    if (r > r01)
        return TFALSE;

    for (i = 0; i < 3; i++) {
        C[1][i] = TVector4::DotProduct3(A[1], B[i]);
        AbsC[1][i] = __builtin_fabsf(C[1][i]);
        if (AbsC[1][i] > fCutoff)
            bExistsParallelPair = TTRUE;
    }
    AD[1] = TVector4::DotProduct3(A[1], D);
    r = __builtin_fabsf(AD[1]);
    r1 = EB[0] * AbsC[1][0] + EB[1] * AbsC[1][1] + EB[2] * AbsC[1][2];
    r01 = EA[1] + r1;
    if (r > r01)
        return TFALSE;

    for (i = 0; i < 3; i++) {
        C[2][i] = TVector4::DotProduct3(A[2], B[i]);
        AbsC[2][i] = __builtin_fabsf(C[2][i]);
        if (AbsC[2][i] > fCutoff)
            bExistsParallelPair = TTRUE;
    }
    AD[2] = TVector4::DotProduct3(A[2], D);
    r = __builtin_fabsf(AD[2]);
    r1 = EB[0] * AbsC[2][0] + EB[1] * AbsC[2][1] + EB[2] * AbsC[2][2];
    r01 = EA[2] + r1;
    if (r > r01)
        return TFALSE;

    r = __builtin_fabsf(TVector4::DotProduct3(B[0], D));
    r0 = EA[0] * AbsC[0][0] + EA[1] * AbsC[1][0] + EA[2] * AbsC[2][0];
    r01 = r0 + EB[0];
    if (r > r01)
        return TFALSE;

    r = __builtin_fabsf(TVector4::DotProduct3(B[1], D));
    r0 = EA[0] * AbsC[0][1] + EA[1] * AbsC[1][1] + EA[2] * AbsC[2][1];
    r01 = r0 + EB[1];
    if (r > r01)
        return TFALSE;

    r = __builtin_fabsf(TVector4::DotProduct3(B[2], D));
    r0 = EA[0] * AbsC[0][2] + EA[1] * AbsC[1][2] + EA[2] * AbsC[2][2];
    r01 = r0 + EB[2];
    if (r > r01)
        return TFALSE;

    if (bExistsParallelPair)
        return TTRUE;

    r = __builtin_fabsf(AD[2] * C[1][0] - AD[1] * C[2][0]);
    r0 = EA[1] * AbsC[2][0] + EA[2] * AbsC[1][0];
    r1 = EB[1] * AbsC[0][2] + EB[2] * AbsC[0][1];
    r01 = r0 + r1;
    if (r > r01)
        return TFALSE;

    r = __builtin_fabsf(AD[2] * C[1][1] - AD[1] * C[2][1]);
    r0 = EA[1] * AbsC[2][1] + EA[2] * AbsC[1][1];
    r1 = EB[0] * AbsC[0][2] + EB[2] * AbsC[0][0];
    r01 = r0 + r1;
    if (r > r01)
        return TFALSE;

    r = __builtin_fabsf(AD[2] * C[1][2] - AD[1] * C[2][2]);
    r0 = EA[1] * AbsC[2][2] + EA[2] * AbsC[1][2];
    r1 = EB[0] * AbsC[0][1] + EB[1] * AbsC[0][0];
    r01 = r0 + r1;
    if (r > r01)
        return TFALSE;

    r = __builtin_fabsf(AD[0] * C[2][0] - AD[2] * C[0][0]);
    r0 = EA[0] * AbsC[2][0] + EA[2] * AbsC[0][0];
    r1 = EB[1] * AbsC[1][2] + EB[2] * AbsC[1][1];
    r01 = r0 + r1;
    if (r > r01)
        return TFALSE;

    r = __builtin_fabsf(AD[0] * C[2][1] - AD[2] * C[0][1]);
    r0 = EA[0] * AbsC[2][1] + EA[2] * AbsC[0][1];
    r1 = EB[0] * AbsC[1][2] + EB[2] * AbsC[1][0];
    r01 = r0 + r1;
    if (r > r01)
        return TFALSE;

    r = __builtin_fabsf(AD[0] * C[2][2] - AD[2] * C[0][2]);
    r0 = EA[0] * AbsC[2][2] + EA[2] * AbsC[0][2];
    r1 = EB[0] * AbsC[1][1] + EB[1] * AbsC[1][0];
    r01 = r0 + r1;
    if (r > r01)
        return TFALSE;

    r = __builtin_fabsf(AD[1] * C[0][0] - AD[0] * C[1][0]);
    r0 = EA[0] * AbsC[1][0] + EA[1] * AbsC[0][0];
    r1 = EB[1] * AbsC[2][2] + EB[2] * AbsC[2][1];
    r01 = r0 + r1;
    if (r > r01)
        return TFALSE;

    r = __builtin_fabsf(AD[1] * C[0][1] - AD[0] * C[1][1]);
    r0 = EA[0] * AbsC[1][1] + EA[1] * AbsC[0][1];
    r1 = EB[0] * AbsC[2][2] + EB[2] * AbsC[2][0];
    r01 = r0 + r1;
    if (r > r01)
        return TFALSE;

    r = __builtin_fabsf(AD[1] * C[0][2] - AD[0] * C[1][2]);
    r0 = EA[0] * AbsC[1][2] + EA[1] * AbsC[0][2];
    r1 = EB[0] * AbsC[2][1] + EB[1] * AbsC[2][0];
    r01 = r0 + r1;
    return r <= r01;
}

TBOOL ACameraRegion::ContainsPoint(const TVector4 &a_rPoint) const
{
    TVector4 vDelta = a_rPoint - m_vCenter;
    TINT i = 0;
    TVector4 *pDelta = &vDelta;
    for (; i <= 2; i++) {
        if (__builtin_fabsf(pDelta->DotProduct3(m_avAxes[i])) > m_afExtents[i])
            return TFALSE;
    }
    return TTRUE;
}

TUINT ALevelWorld::FindRegion(const TVector4 &a_rPoint)
{
    TUINT i = 0;
    for (; i < m_uiNumRegions; i++) {
        if (m_pRegions[i].m_iCamera != -1 && m_pRegions[i].ContainsPoint(a_rPoint) == TTRUE)
            return i;
    }
    return -1;
}

void ALevelWorld::FindNeighbours()
{
    for (TUINT i = 0; i < m_uiNumRegions; i++) {
        for (TUINT j = 0; j < m_uiNumRegions; j++) {
            if (i != j && m_pRegions[i].Overlaps(m_pRegions[j])) {
                TINT iIndex = j;
                m_pRegions[i].m_oNeighbours.PushBack(iIndex);
            }
        }
    }
}

TBOOL ALevelWorld::UpdateLoading(TFLOAT a_fDeltaTime)
{
    TKernelInterface::ms_pSingleton->GetSystemTimer()->Update();
    TMemory::MemInfo oInfo;
    TMemory::GetMemInfo(oInfo, TNULL);
    TUINT uiUsed = oInfo.m_uiTotalUsed;
    switch (m_iLoadingStep) {
    case LOADINGSTATE_Collision:
        m_oUnk218.Unk7F028164();
        new ACollisionManager2();
        PrintMemInfo("LOADINGSTATE_Collision", TNULL);
        break;
    case LOADINGSTATE_NTARead1a:
    {
        m_pLoader = new ALevelPackLoader();
        TBOOL bNoDirectory = m_oParams.m_szDirectory == TNULL;
        if (g_iUseCutsceneModels == 0)
            OpenPack(m_pLoader, m_oParams.m_apszPacks[0], &m_oLists, bNoDirectory, TFALSE);
        else
            OpenPack(m_pLoader, m_oParams.m_apszPacks[1], &m_oLists, bNoDirectory, TFALSE);
    }
        break;
    case LOADINGSTATE_NTARead2: {
        ALevelPackLoader oLoader;
        OpenPack(&oLoader, m_oParams.m_apszPacks[2], &m_oLists, m_oParams.m_szDirectory == TNULL, TTRUE);
        break;
    }
    case LOADINGSTATE_NTARead3a:
        m_pLoader = new ALevelPackLoader();
        OpenPack(m_pLoader, m_oParams.m_apszPacks[3], &m_oLists, m_oParams.m_szDirectory == TNULL, TFALSE);
        break;
    case LOADINGSTATE_NTARead1b:
    case LOADINGSTATE_NTARead1c:
    case LOADINGSTATE_NTARead1d:
    case LOADINGSTATE_NTARead1e:
    case LOADINGSTATE_NTARead1f:
    case LOADINGSTATE_NTARead1g:
    case LOADINGSTATE_NTARead1h:
    case LOADINGSTATE_NTARead3b:
    case LOADINGSTATE_NTARead3c:
    case LOADINGSTATE_NTARead3d:
    case LOADINGSTATE_NTARead3e:
    case LOADINGSTATE_NTARead3f:
    case LOADINGSTATE_NTARead3g:
    case LOADINGSTATE_NTARead3h:
        UpdatePack(m_pLoader);
        break;
    case LOADINGSTATE_NTARead1i:
    case LOADINGSTATE_NTARead3i:
        UpdatePack(m_pLoader);
        delete m_pLoader;
        m_pLoader = TNULL;
        break;
    case LOADINGSTATE_LoadPhaseMats:
        m_iPhaseTextures = ATextureLibraryManager::ms_pSingleton->LoadLibrary("data/common/phasettl.ttl");
        CreatePhaseMaterials();
        PrintMemInfo("LOADINGSTATE_LoadPhaseMats", TNULL);
        break;
    case LOADINGSTATE_LoadWorld:
        RebuildTerrain(&m_oParams, m_oLists.m_oTerrainSections.Size() > 0 ? &m_oLists.m_oTerrainSections : TNULL);
        if (m_oParams.m_szLightingFile != TNULL)
            ARenderer::LoadLighting(m_oParams.m_szLightingFile);
        if (m_oParams.m_szTextures != TNULL)
            m_iLevelTextures = ATextureLibraryManager::ms_pSingleton->LoadLibrary(m_oParams.m_szTextures);
        if (m_pLevelInfo != TNULL)
            ALevelPieceManager::ms_pSingleton->LoadPieceNow(((const TCHAR **)m_pLevelInfo)[4]);
        PrintMemInfo("LOADINGSTATE_LoadWorld", TNULL);
        break;
    case LOADINGSTATE_LoadCameras:
        LoadLevelInfo(TString8(m_oParams.m_szLevelInfo));
        PrintMemInfo("LOADINGSTATE_LoadCameras", TNULL);
        break;
    case LOADINGSTATE_Particles:
        AParticleManager::ms_pSingleton->LoadLibrary(m_oParams.m_szParticles);
        PrintMemInfo("LOADINGSTATE_Particles", TNULL);
        break;
    case LOADINGSTATE_CommonSound:
        m_oUnk218.Unk7F02816C();
        ASoundBankLoader::ms_pSingleton->UnloadLevelBanks(1);
        ASoundBankLoader::ms_pSingleton->UnloadCommonBanks(1);
        ASoundBankLoader::ms_pSingleton->LoadLevelBanks(m_oParams.m_apszCommonSounds, m_oParams.m_iNumCommonSounds);
        PrintMemInfo("LOADINGSTATE_CommonSound", TNULL);
        break;
    case LOADINGSTATE_LevelSound:
        ASoundBankLoader::ms_pSingleton->LoadCommonBanks(m_oParams.m_apszLevelSounds, m_oParams.m_iNumLevelSounds);
        PrintMemInfo("LOADINGSTATE_LevelSound", TNULL);
        break;
    case LOADINGSTATE_EntityManager:
        m_oUnk218.Unk7F028164();
        new ANTEntityManager();
        new AEffectManagers();
        AWeatherManager::ms_pSingleton->SetWeather(m_oParams.m_iWeather);
        PrintMemInfo("LOADINGSTATE_EntityManager", TNULL);
        break;
    case LOADINGSTATE_SS:
        new ASSeqController();
        ASSeqController::ms_pSingleton->LoadScript(m_oParams.m_szSequences);
        PrintMemInfo("LOADINGSTATE_SS", TNULL);
        break;
    case LOADINGSTATE_PathFinding:
        (new AAINetwork())->Load(TString8(m_oParams.m_szNetwork));
        PrintMemInfo("LOADINGSTATE_PathFinding", TNULL);
        break;
    case LOADINGSTATE_Projectile:
        new AProjectileManager(m_oParams.m_piProjectileCounts);
        PrintMemInfo("LOADINGSTATE_Projectile", TNULL);
        break;
    case LOADINGSTATE_EnemyFactory:
        new AEnemyManager();
        new APowerupData();
        PrintMemInfo("LOADINGSTATE_EnemyFactory", TNULL);
        break;
    case LOADINGSTATE_CreateEntities:
        ANTEntityManager::ms_pSingleton->LoadEntities(TString8(m_oParams.m_szEntities));
        PrintMemInfo("LOADINGSTATE_CreateEntities", TNULL);
        break;
    case LOADINGSTATE_Misc:
        new APlayerManager();
        new AHudShownState();
        if (m_iCreatesPlayers != 0)
            CreatePlayers();
        new AMultiViewportManager();
        new ASubquestItemManager();
        ARenderer::ms_pSingleton->CreateLoadingScreen(m_oParams.m_szLoadingScreen);
        LoadTRB(&g_pPlayerAIParamsTRB, &g_piPlayerAIParams, g_szPlayerAIParamsFile);
        (new ARewardPickups())->CreatePickups();
        m_oUnk218.Unk7F02816C();
        PrintMemInfo("LOADINGSTATE_Misc", TNULL);
        break;
    default:
        return TFALSE;
    }
    TKernelInterface::ms_pSingleton->GetSystemTimer()->Update();
    TMemory::GetMemInfo(oInfo, TNULL);
    m_aSteps[m_iLoadingStep].m_fTime = TKernelInterface::ms_pSingleton->GetSystemTimer()->GetDelta();
    m_aSteps[m_iLoadingStep].m_uiMem = oInfo.m_uiTotalUsed - uiUsed;
    m_iLoadingStep++;
    return m_iLoadingStep > LOADINGSTATE_Misc;
}

// The loading steps' times (the table at 0xD8 holds a time and the memory
// used for each step).
#define PRINT_STEP(a_i, a_szName) \
    TDebug_FinalPrintf("\t[%s] - time: %.2f, used mem: %d kbytes\n", a_szName, m_aSteps[a_i].m_fTime, \
                       m_aSteps[a_i].m_uiMem >> 10)

void ALevelWorld::PrintLoadingTimes()
{
    PRINT_STEP(0, "LOADINGSTATE_Collision");
    PRINT_STEP(1, "LOADINGSTATE_NTARead1a");
    PRINT_STEP(2, "LOADINGSTATE_NTARead1b");
    PRINT_STEP(3, "LOADINGSTATE_NTARead1c");
    PRINT_STEP(4, "LOADINGSTATE_NTARead1d");
    PRINT_STEP(5, "LOADINGSTATE_NTARead1e");
    PRINT_STEP(6, "LOADINGSTATE_NTARead1f");
    PRINT_STEP(7, "LOADINGSTATE_NTARead1g");
    PRINT_STEP(8, "LOADINGSTATE_NTARead1h");
    PRINT_STEP(9, "LOADINGSTATE_NTARead1i");
    PRINT_STEP(10, "LOADINGSTATE_NTARead2");
    PRINT_STEP(11, "LOADINGSTATE_NTARead3a");
    PRINT_STEP(12, "LOADINGSTATE_NTARead3b");
    PRINT_STEP(13, "LOADINGSTATE_NTARead3c");
    PRINT_STEP(14, "LOADINGSTATE_NTARead3d");
    PRINT_STEP(15, "LOADINGSTATE_NTARead3e");
    PRINT_STEP(16, "LOADINGSTATE_NTARead3f");
    PRINT_STEP(17, "LOADINGSTATE_NTARead3g");
    PRINT_STEP(18, "LOADINGSTATE_NTARead3h");
    PRINT_STEP(19, "LOADINGSTATE_NTARead3i");
    PRINT_STEP(20, "LOADINGSTATE_LoadPhaseMats");
    PRINT_STEP(21, "LOADINGSTATE_LoadWorld");
    PRINT_STEP(22, "LOADINGSTATE_LoadCameras");
    PRINT_STEP(23, "LOADINGSTATE_Particles");
    PRINT_STEP(24, "LOADINGSTATE_CommonSound");
    PRINT_STEP(25, "LOADINGSTATE_LevelSound");
    PRINT_STEP(26, "LOADINGSTATE_EntityManager");
    PRINT_STEP(31, "LOADINGSTATE_SS");
    PRINT_STEP(27, "LOADINGSTATE_PathFinding");
    PRINT_STEP(28, "LOADINGSTATE_Projectile");
    PRINT_STEP(29, "LOADINGSTATE_EnemyFactory");
    PRINT_STEP(30, "LOADINGSTATE_CreateEntities");
    PRINT_STEP(32, "LOADINGSTATE_Misc");
    TFLOAT fTotal = 0.0f;
    for (TINT i = 0; i < 33; i++)
        fTotal += m_aSteps[i].m_fTime;
    TDebug_FinalPrintf("\tTotal time: %.2f\n", fTotal);
    PrintMemInfo("IG", TNULL);
}

void ALevelWorld::CreatePhaseMaterials()
{
    for (TINT i = 0; i < 2; i++) {
        m_aPhases[i].m_pTexture08 = ATextureLibraryManager::ms_pSingleton->FindTexture(g_aPhaseTextureNames[i].m_szSkin);
        m_aPhases[i].m_pTexture0C = ATextureLibraryManager::ms_pSingleton->FindTexture(g_aPhaseTextureNames[i].m_szTable);
        m_aPhases[i].m_pTexture10 = ATextureLibraryManager::ms_pSingleton->FindTexture(g_aPhaseTextureNames[i].m_szMask);
        ASpriteTexture *pSkinTexture = m_aPhases[i].m_pTexture08->m_pTexture;
        ASpriteTexture *pTableTexture = m_aPhases[i].m_pTexture0C->m_pTexture;
        ASpriteTexture *pMaskTexture = m_aPhases[i].m_pTexture10->m_pTexture;
        m_aPhases[i].m_pTexture08->m_iUseCount++;
        m_aPhases[i].m_pTexture0C->m_iUseCount++;
        m_aPhases[i].m_pTexture10->m_iUseCount++;
        ASkinShader *pShader = ASkinShader::GetSingleton();
        m_aPhases[i].m_pMaterialA = (ASkinMaterialHAL *)pShader->CreateMaterial(TNULL);
        m_aPhases[i].m_pMaterialA->Create(7);
        m_aPhases[i].m_pMaterialA->SetTextureNum(3);
        m_aPhases[i].m_pMaterialA->SetTexture(0, (TTexture *)pSkinTexture);
        m_aPhases[i].m_pMaterialA->SetTexture(1, TNULL);
        m_aPhases[i].m_pMaterialA->SetTexture(2, (TTexture *)pTableTexture);
        m_aPhases[i].m_pMaterialA->SetFlags(8, 1);
        m_aPhases[i].m_pMaterialA->m_iUnk60 = 1;
        m_aPhases[i].m_pMaterialB = (ASkinMaterialHAL *)pShader->CreateMaterial(TNULL);
        m_aPhases[i].m_pMaterialB->Create(8);
        m_aPhases[i].m_pMaterialB->SetTextureNum(1);
        m_aPhases[i].m_pMaterialB->SetTexture(0, (TTexture *)pMaskTexture);
    }
}

void ALevelWorld::DestroyPhaseMaterials()
{
    for (TINT i = 0; i < 2; i++) {
        TMaterial *pMaterialA = m_aPhases[i].m_pMaterialA;
        if (pMaterialA != TNULL) {
            pMaterialA->OnDestroy();
            delete pMaterialA;
            m_aPhases[i].m_pMaterialA = TNULL;
        }
        TMaterial *pMaterialB = m_aPhases[i].m_pMaterialB;
        if (pMaterialB != TNULL) {
            pMaterialB->OnDestroy();
            delete pMaterialB;
            m_aPhases[i].m_pMaterialB = TNULL;
        }
        ATextureLibrary *pTexture08 = m_aPhases[i].m_pTexture08;
        if (pTexture08 != TNULL)
            pTexture08->m_iUseCount--;
        ATextureLibrary *pTexture0C = m_aPhases[i].m_pTexture0C;
        if (pTexture0C != TNULL)
            pTexture0C->m_iUseCount--;
        ATextureLibrary *pTexture10 = m_aPhases[i].m_pTexture10;
        if (pTexture10 != TNULL)
            pTexture10->m_iUseCount--;
        m_aPhases[i].m_pTexture08 = TNULL;
        m_aPhases[i].m_pTexture0C = TNULL;
        m_aPhases[i].m_pTexture10 = TNULL;
    }
}

APhaseMaterialSlot *ALevelWorld::GetPhase(TINT a_iIndex)
{
    return &m_aPhases[a_iIndex];
}

ALevelCameraBase *ALevelWorld::GetCamera(TINT a_iIndex, TINT a_iMode)
{
    if (a_iMode == 1 && m_pCameras[a_iIndex].m_pChild != TNULL)
        return m_pCameras[a_iIndex].m_pChild;
    return &m_pCameras[a_iIndex];
}

// The ptr list's size, which the world's destructor loops over (fn_7F06CDE4).
template TINT T2DynamicVector<ATextureLibrary *>::Size() const;

inline ALevelCamera::~ALevelCamera()
{
    delete m_pChild;
    m_pChild = TNULL;
}

// The table is defined after the functions: the original writes its strings
// after every function's constants.
const APhaseTextureNames g_aPhaseTextureNames[2] = {
    { "char\\danny_phase.tga", "char\\danny_phase_table.tga", "char\\danny_phase_mask.tga" },
    { "char\\Gen_phase.tga", "char\\danny_phase_table.tga", "char\\Gen_phase_mask.tga" },
};

// The original's last constant, -1.0f, is read by no code: a constant of a
// function the linker removed (TSTRIPPED). This stand-in gives it.
static TSTRIPPED TFLOAT Unk7F06A114_StrippedConstant()
{
    return -1.0f;
}
