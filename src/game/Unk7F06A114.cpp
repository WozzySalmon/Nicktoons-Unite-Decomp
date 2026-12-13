// Unit 0x7F06A114-0x7F06D3C0: the world that loads a level (TUnk7F06A114, lbl_80195918).
#include <new>
#include "game/AAINetwork.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AApplication.h"
#include "game/AGUITextureFactory.h"
#include "game/ALoadingScreenState.h"
#include "game/ASkinShader.h"
#include "game/ANTEntityManager.h"
#include "game/ASSeqController.h"
#include "game/TUnk80195AE0.h"
#include "game/TUnk80195C20.h"
#include "game/TUnk80195C50.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk80195D30.h"
#include "game/ANTCharEntity.h"
#include "game/APropPlatform.h"
#include "game/ATerrainInterface.h"
#include "toshi/TRenderInterface.h"
#include "game/TUnk7F06A114.h"
#include "toshi/TKernelInterface.h"
#include "game/TUnk7F1FFB9C.h"
#include "game/TUnk8019570C.h"
#include "game/TUnk7F23FA40.h"
#include "game/TUnk801956B4.h"
#include "game/TUnk8019565C.h"
#include "game/ACamera.h"
#include "game/APlayerEntity.h"
#include "game/ADanny.h"
#include "game/ABob.h"
#include "game/ATimmy.h"
#include "game/AJimmy.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/TUnk7F14A874.h"
#include "game/AGUISystem.h"
#include "game/AKeyFrameLibraryManager.h"
#include "game/TUnk7F05EF50.h"
#include "game/TUnk80195870.h"
#include "game/TUnk7F015928.h"
#include "game/TUnk7F14BA28.h"
#include "game/TUnk80195D08.h"
#include "game/AMultiViewportManager.h"
#include "game/TUnk7F068444.h"
#include "game/TUnk7F069A64.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk7F1808E0Base.h"
#include "game/TUnk801958E8.h"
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
#define MESH(a_i) (*(TUnk7F06741C **)((a_i) * 4 + (TUINT)m_pSet->GetMeshes()))


extern const TFLOAT lbl_801984F0;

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
void Unk7F23FA60(TUnk7F23FA40 *a_pLoader, const TCHAR *a_szFileName, TUnk7F06A114Lists *a_pLists, TBOOL a_bUnk,
                 TBOOL a_bUnk2) __asm__("Unk7F23FA60__FPviii");

TBOOL Unk7F23FBF0(void *a_pLoader);

// Loads the global TRB and its symbol (fn_7F006B28, game/Unk7F006B28.cpp).
void Unk7F006B28(TTRB **a_ppTRB, void **a_ppSymbol, const TCHAR *a_szName) __asm__("fn_7F006B28");

extern TTRB *lbl_80195A50 __asm__("lbl_80195A50");

extern void *lbl_80195A54 __asm__("lbl_80195A54");

extern const TCHAR *lbl_80195A58 __asm__("lbl_80195A58");

extern TINT lbl_80195920 __asm__("lbl_80195920");

// Clears the global TRB and its symbol (fn_7F006BC0, game/Unk7F006B28.cpp).
void Unk7F006BC0(TTRB **a_ppTRB, void **a_ppSymbol) __asm__("fn_7F006BC0");


// The skin textures of the two phase materials: the names of three textures
// for each slot.
struct TUnk7F06A114PhaseNames {
    const TCHAR *m_szSkin;
    const TCHAR *m_szTable;
    const TCHAR *m_szMask;
};

extern const TUnk7F06A114PhaseNames lbl_800504A0[2] __asm__("lbl_800504A0");

TUnk7F06A114::TUnk7F06A114(const TUnk7F06A114Params *a_pParams, TINT a_iUnk)
    : m_pTerrain(TNULL), m_pUnk58(TNULL), m_pTRB(TNULL), m_uiNumCameras(0), m_pCameras(TNULL),
      m_uiNumRegions(0), m_pRegions(TNULL), m_iUnkD4(0), m_iUnk1E0(a_iUnk), m_iUnk20C(0),
      m_iUnk210(0), m_pLoader(TNULL)
{
    TUtil::MemCopy(&m_oParams, a_pParams, sizeof(m_oParams));
    // Only the first 33 words: half the step table.
    TUtil::MemClear(m_aSteps, 33 * sizeof(TFLOAT));
    TUtil::MemClear(m_aPhases, sizeof(m_aPhases));
    new TUnk80195C50();
    if (m_oParams.m_szUnk04 != TNULL) {
        m_pTRB = new TTRB();
        TString8 strFileName;
        strFileName.Format("%slevelnfo.trb", m_oParams.m_szUnk04);
        if (m_pTRB->Load(strFileName.m_pBuffer, 0) == 0)
            m_pUnk58 = m_pTRB->GetSymbolAddress("Main");
    }
}

void TUnk7F06A114::Unk7F06A2F8()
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
        pJimmy = (APlayerEntity *)pManager->Unk7F080774(&AJimmy::ms_oClass);
        pJimmy->Unk7F084118(TVector4(0.0f, -2.5f, 0.0f, 1.0f));
    }
    if (pTimmy == TNULL) {
        pTimmy = (APlayerEntity *)pManager->Unk7F080774(&ATimmy::ms_oClass);
        pTimmy->Unk7F084118(TVector4(1.0f, -2.5f, 0.0f, 1.0f));
    }
    if (pBob == TNULL) {
        pBob = (APlayerEntity *)pManager->Unk7F080774(&ABob::ms_oClass);
        pBob->Unk7F084118(TVector4(2.0f, -2.5f, 0.0f, 1.0f));
    }
    if (pDanny == TNULL) {
        pDanny = (APlayerEntity *)pManager->Unk7F080774(&ADanny::ms_oClass);
        pDanny->Unk7F084118(TVector4(3.0f, -2.5f, 0.0f, 1.0f));
    }
    TUnk80195D14::ms_pSingleton->Unk7F1C5AD4(pJimmy, pTimmy, pBob, pDanny);
    TUnk8019565C00 *pHud = TUnk8019565C::ms_pSingleton->m_pUnk00;
    pJimmy->Unk7F09F8C8();
    pTimmy->Unk7F09F8C8();
    pDanny->Unk7F09F8C8();
    pBob->Unk7F09F8C8();
    TUnkHudPair oPosJimmy(pHud->m_fUnk00, pHud->m_fUnk04);
    TUnkHudPair oSizeJimmy(pHud->m_fUnk230, pHud->m_fUnk234);
    pJimmy->Unk7F0A00C4(oPosJimmy, oSizeJimmy, pHud->m_fUnk34, pHud->m_fUnk38, pHud->m_fUnk08, 8, 8, 1);
    ((TUnk7F01D234 *)pJimmy->m_iUnk310)->Unk7F01D570(7, 7);
    ((TUnk7F01D234 *)pJimmy->m_iUnk310)->Unk7F01D59C(pHud->m_fUnkE4);
    TUnkHudPair oPosTimmy(pHud->m_fUnk0C, pHud->m_fUnk10);
    TUnkHudPair oSizeTimmy(pHud->m_fUnk238, pHud->m_fUnk23C);
    pTimmy->Unk7F0A00C4(oPosTimmy, oSizeTimmy, pHud->m_fUnk34, pHud->m_fUnk38, pHud->m_fUnk14, 2, 2, 0);
    ((TUnk7F01D234 *)pTimmy->m_iUnk310)->Unk7F01D59C(pHud->m_fUnkE8);
    TUnkHudPair oPosDanny(pHud->m_fUnk18, pHud->m_fUnk1C);
    TUnkHudPair oSizeDanny(pHud->m_fUnk240, pHud->m_fUnk244);
    pDanny->Unk7F0A00C4(oPosDanny, oSizeDanny, pHud->m_fUnk34, pHud->m_fUnk38, pHud->m_fUnk20, 7, 7, 0);
    ((TUnk7F01D234 *)pDanny->m_iUnk310)->Unk7F01D59C(pHud->m_fUnkF0);
    TUnkHudPair oPosBob(pHud->m_fUnk24, pHud->m_fUnk28);
    TUnkHudPair oSizeBob(pHud->m_fUnk248, pHud->m_fUnk24C);
    pBob->Unk7F0A00C4(oPosBob, oSizeBob, pHud->m_fUnk34, pHud->m_fUnk38, pHud->m_fUnk2C, 5, 5, 1);
    ((TUnk7F01D234 *)pBob->m_iUnk310)->Unk7F01D59C(pHud->m_fUnkEC);
    pJimmy->Unk7F09FC4C(0);
    pBob->Unk7F09FC4C(0);
    pDanny->Unk7F09FC4C(0);
    pTimmy->Unk7F09FC4C(0);
    TUnk801956B4::ms_pSingleton->Unk7F02ED38();
}

TUnk7F06A114::~TUnk7F06A114()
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
    Unk7F006BC0(&lbl_80195A50, &lbl_80195A54);
    delete TUnk80195D14::ms_pSingleton;
    TUnk7F14A874::ms_pSingleton->Unk7F14A9E8();
    delete TUnk7F14A874::ms_pSingleton;
    TUnk7F055728::ms_pSingleton->Unk7F055F70();
    delete TUnk80195D08::ms_pSingleton;
    delete TUnk7F14BA28::ms_pSingleton;
    delete AMultiViewportManager::ms_pSingleton;
    delete TUnk80195C20::ms_pSingleton;
    delete TUnk80195AE0::ms_pSingleton;
    delete ASSeqController::ms_pSingleton;
    delete ANTEntityManager::ms_pSingleton;
    delete AAINetwork::ms_pSingleton;
    delete TUnk7F015928::ms_pSingleton;
    delete TUnk80195D30::ms_pSingleton;
    TUnk7F055728::Unk7F0578B0();
    TUnk80195870::ms_pSingleton->Unk7F059E74();
    Unk7F06CC6C();
    if (m_iUnk20C != 0) {
        TUnk7F05A498::ms_pSingleton->Unk7F05A778(m_iUnk20C);
        m_iUnk20C = 0;
    }
    TUnk7F21D4E8::ms_pSingleton->Unk7F21E78C();
    TUnk80195C50::ms_pSingleton->Unk7F1ABD64();
    if (m_pTerrain != TNULL) {
        m_pTerrain->DestroyResource();
        m_pTerrain = TNULL;
    }
    TUnk7F02132C::ms_pSingleton->Unk7F021478();
    for (TINT i = 0; i < m_oLists.m_oUnk00.Size(); i++)
        TUnk7F05EF50::ms_pSingleton->Unk7F05FC38(m_oLists.m_oUnk00[i]);
    m_oLists.m_oUnk00.Clear();
    TUnk7F05EF50::ms_pSingleton->Unk7F05F45C();
    TUnk7F02132C::ms_pSingleton->Unk7F021A2C();
    for (TINT i = 0; i < m_oLists.m_oUnk18.Size(); i++)
        AKeyFrameLibraryManager::ms_pSingleton->UnrefLibrary(m_oLists.m_oUnk18[i]);
    m_oLists.m_oUnk18.Clear();
    if (m_iUnk210 != 0) {
        TUnk7F05A498::ms_pSingleton->Unk7F05A778(m_iUnk210);
        m_iUnk210 = 0;
    }
    TUnk80195C50::ms_pSingleton->Unk7F1ABDD8();
    delete TUnk80195C50::ms_pSingleton;
    for (TINT i = 0; i < m_oLists.m_oUnk30.Size(); i++)
        TUnk7F05A498::ms_pSingleton->Unk7F05A778((TINT)m_oLists.m_oUnk30.At(i));
    m_oLists.m_oUnk30.Clear();
    TRenderInterface::ms_pSingleton->FlushDyingResources();
    delete TUnk801958E8::ms_pSingleton;
    AGUISystem::ms_pSingleton->Shutdown();
    AGUISystem::ms_pSingleton->m_pTextureFactory->Unk7F037080();
    if (m_pTRB != TNULL) {
        delete m_pTRB;
        m_pUnk58 = TNULL;
    }
}

void TUnk7F06A114::Unk7F06ADE0(TFLOAT a_fDeltaTime)
{
    TUnk80195C50 *pUnk80195C50 = TUnk80195C50::ms_pSingleton;
    pUnk80195C50->Unk7F1AC0D4(TUnk7F01FCE8::ms_pSingleton->GetUnk4());
    AAINetwork::ms_pSingleton->Unk7F1AFBB8(a_fDeltaTime);
    ANTEntityManager::ms_pSingleton->Unk7F0809E4(a_fDeltaTime);
    TUnk80195D14::ms_pSingleton->Unk7F1C63F8(a_fDeltaTime);
    TUnk80195C20::ms_pSingleton->Unk7F16D41C(a_fDeltaTime);
    TUnk80195AE0::ms_pSingleton->Unk7F0C4028(a_fDeltaTime);
    TUnk80195D30::ms_pSingleton->Unk7F1D8C40(a_fDeltaTime);
    ASSeqController::ms_pSingleton->Unk7F23A4AC(a_fDeltaTime);
}

void TUnk7F06A114::Unk7F06AE7C(const TUnk7F06A114Params *a_pParams, T2DynamicVector<TString8> *a_pNames)
{
    if (m_pTerrain != TNULL) {
        m_pTerrain->DestroyResource();
        m_pTerrain = TNULL;
    }
    TRenderInterface::GetSingleton()->FlushDyingResources();
    TUnk7F04616C oNames;
    oNames.m_apszNames00 = (const TCHAR **)a_pParams->m_iUnk14;
    oNames.m_iNumNames04 = a_pParams->m_iUnk18;
    oNames.m_pNameVector08 = a_pNames;
    TResource &rResource = *TRenderInterface::GetSingleton()->CreateResource(&ATerrainInterface::ms_oClass, TNULL, TNULL);
    m_pTerrain = &static_cast<ATerrainInterface &>(rResource);
    m_pTerrain->Unk7F046124(&oNames);
}

TBOOL TUnk7F06A114::Unk7F06AF1C(const TString8 &a_rcFileName)
{
    // Unused, as in ASSeqController's loader: their constructors zero two
    // stack words.
    TDList<PProperty>::Iterator it;
    TDList<PProperty>::Iterator itEnd;
    PPropertyReader *pReader = new PPropertyReader();
    PProperties oProperties;
    if (!pReader->Load(a_rcFileName, oProperties, TFALSE)) {
        if (pReader != TNULL)
            delete pReader;
        return TFALSE;
    }
    PProperties *pControlPoints = oProperties.Unk7F2862CC(s_strCameraControlPoints.m_oString);
    pControlPoints->GetOptionalPropertyValue(m_uiNumCameras, s_strCameraCount.m_oString);
    m_pCameras = new TUnk7F06A114Camera[m_uiNumCameras];
    Unk7F06B158(pControlPoints->GetProperty(s_strCameras.m_oString)->GetProperties());
    pControlPoints->GetOptionalPropertyValue(m_uiNumRegions, s_strRegionCount.m_oString);
    m_pRegions = new TUnk7F06A114Region[m_uiNumRegions];
    Unk7F06B528(pControlPoints->GetProperty(s_strRegions.m_oString)->GetProperties());
    if (pReader != TNULL)
        delete pReader;
    Unk7F06BEF8();
    return TTRUE;
}

void TUnk7F06A114::Unk7F06B158(const PProperties *a_pCameras)
{
    TDList<PProperty>::Iterator it = a_pCameras->m_llProperties.IteratorBegin();
    TDList<PProperty>::Iterator itEnd = (PProperty *)a_pCameras->m_llProperties.End();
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
            TUnk7F06A114CameraBase *pChild = new TUnk7F06A114CameraBase();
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

void TUnk7F06A114::Unk7F06B528(const PProperties *a_pRegions)
{
    TDList<PProperty>::Iterator it = a_pRegions->m_llProperties.IteratorBegin();
    TDList<PProperty>::Iterator itEnd = (PProperty *)a_pRegions->m_llProperties.End();
    for (TINT i = 0; it != itEnd; ++it, i++) {
        const PProperties *pProperties = it->GetValue().GetProperties();
        // FRAMEGAP: the original's frame has 32 bytes here that no
        // instruction touches. The camera reader (fn_7F06B158) keeps its
        // target and eye at the same offsets, so they may be leftover
        // vTarget/vEye locals. An unused local here matches but is not
        // written (no padding locals); see docs/prodg_notes.md "Frame
        // gaps".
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

// The separating-axis test of two oriented boxes: the three axes of each
// box, then the nine cross products of one axis of each. A pair of axes
// that is nearly parallel makes the cross products useless, so the test
// stops after the six face axes (the boxes then overlap).
TBOOL TUnk7F06A114Region::Unk7F06B7FC(const TUnk7F06A114Region &a_rOther) const
{
    const TUnk7F06A114Region *pA = this;
    const TUnk7F06A114Region *pB = &a_rOther;
    TFLOAT afR[3][3];
    TFLOAT afAbsR[3][3];
    TFLOAT afT[3];
    TVector4 vDelta = pA->m_vCenter - pB->m_vCenter;
    TBOOL bParallel = TFALSE;
    TFLOAT fLimit = 1.0f - lbl_801984F0;
    TINT i;
    const TVector4 *pAxis;
    for (i = 0, pAxis = pB->m_avAxes; pAxis <= &pB->m_avAxes[2]; pAxis++, i++) {
        afR[0][i] = pA->m_avAxes[0].Unk7F299154(*pAxis);
        afAbsR[0][i] = __builtin_fabsf(afR[0][i]);
        if (!(afAbsR[0][i] <= fLimit))
            bParallel = TTRUE;
    }
    afT[0] = pA->m_avAxes[0].Unk7F299154(vDelta);
    if (__builtin_fabsf(afT[0]) > pA->m_afExtents[0] + (pB->m_afExtents[2] * afAbsR[0][2] + (pB->m_afExtents[0] * afAbsR[0][0] + pB->m_afExtents[1] * afAbsR[0][1])))
        return TFALSE;
    for (i = 0, pAxis = pB->m_avAxes; pAxis <= &pB->m_avAxes[2]; pAxis++, i++) {
        afR[1][i] = pA->m_avAxes[1].Unk7F299154(*pAxis);
        afAbsR[1][i] = __builtin_fabsf(afR[1][i]);
        if (!(afAbsR[1][i] <= fLimit))
            bParallel = TTRUE;
    }
    afT[1] = pA->m_avAxes[1].Unk7F299154(vDelta);
    if (__builtin_fabsf(afT[1]) > pA->m_afExtents[1] + (pB->m_afExtents[2] * afAbsR[1][2] + (pB->m_afExtents[0] * afAbsR[1][0] + pB->m_afExtents[1] * afAbsR[1][1])))
        return TFALSE;
    for (i = 0, pAxis = pB->m_avAxes; pAxis <= &pB->m_avAxes[2]; pAxis++, i++) {
        afR[2][i] = pA->m_avAxes[2].Unk7F299154(*pAxis);
        afAbsR[2][i] = __builtin_fabsf(afR[2][i]);
        if (!(afAbsR[2][i] <= fLimit))
            bParallel = TTRUE;
    }
    afT[2] = pA->m_avAxes[2].Unk7F299154(vDelta);
    if (__builtin_fabsf(afT[2]) > pA->m_afExtents[2] + (pB->m_afExtents[2] * afAbsR[2][2] + (pB->m_afExtents[0] * afAbsR[2][0] + pB->m_afExtents[1] * afAbsR[2][1])))
        return TFALSE;
    if (__builtin_fabsf(pB->m_avAxes[0].Unk7F299154(vDelta)) > (pA->m_afExtents[2] * afAbsR[2][0] + (pA->m_afExtents[0] * afAbsR[0][0] + pA->m_afExtents[1] * afAbsR[1][0]) + pB->m_afExtents[0]))
        return TFALSE;
    if (__builtin_fabsf(pB->m_avAxes[1].Unk7F299154(vDelta)) > (pA->m_afExtents[2] * afAbsR[2][1] + (pA->m_afExtents[0] * afAbsR[0][1] + pA->m_afExtents[1] * afAbsR[1][1]) + pB->m_afExtents[1]))
        return TFALSE;
    if (__builtin_fabsf(pB->m_avAxes[2].Unk7F299154(vDelta)) > (pA->m_afExtents[2] * afAbsR[2][2] + (pA->m_afExtents[0] * afAbsR[0][2] + pA->m_afExtents[1] * afAbsR[1][2]) + pB->m_afExtents[2]))
        return TFALSE;
    if (bParallel)
        return TTRUE;
    if (__builtin_fabsf(afT[2] * afR[1][0] - afT[1] * afR[2][0]) > (pA->m_afExtents[1] * afAbsR[2][0] + pA->m_afExtents[2] * afAbsR[1][0] + (pB->m_afExtents[1] * afAbsR[0][2] + pB->m_afExtents[2] * afAbsR[0][1])))
        return TFALSE;
    if (__builtin_fabsf(afT[2] * afR[1][1] - afT[1] * afR[2][1]) > (pA->m_afExtents[1] * afAbsR[2][1] + pA->m_afExtents[2] * afAbsR[1][1] + (pB->m_afExtents[0] * afAbsR[0][2] + pB->m_afExtents[2] * afAbsR[0][0])))
        return TFALSE;
    if (__builtin_fabsf(afT[2] * afR[1][2] - afT[1] * afR[2][2]) > (pA->m_afExtents[1] * afAbsR[2][2] + pA->m_afExtents[2] * afAbsR[1][2] + (pB->m_afExtents[0] * afAbsR[0][1] + pB->m_afExtents[1] * afAbsR[0][0])))
        return TFALSE;
    if (__builtin_fabsf(afT[0] * afR[2][0] - afT[2] * afR[0][0]) > (pA->m_afExtents[0] * afAbsR[2][0] + pA->m_afExtents[2] * afAbsR[0][0] + (pB->m_afExtents[1] * afAbsR[1][2] + pB->m_afExtents[2] * afAbsR[1][1])))
        return TFALSE;
    if (__builtin_fabsf(afT[0] * afR[2][1] - afT[2] * afR[0][1]) > (pA->m_afExtents[0] * afAbsR[2][1] + pA->m_afExtents[2] * afAbsR[0][1] + (pB->m_afExtents[0] * afAbsR[1][2] + pB->m_afExtents[2] * afAbsR[1][0])))
        return TFALSE;
    if (__builtin_fabsf(afT[0] * afR[2][2] - afT[2] * afR[0][2]) > (pA->m_afExtents[0] * afAbsR[2][2] + pA->m_afExtents[2] * afAbsR[0][2] + (pB->m_afExtents[0] * afAbsR[1][1] + pB->m_afExtents[1] * afAbsR[1][0])))
        return TFALSE;
    if (__builtin_fabsf(afT[1] * afR[0][0] - afT[0] * afR[1][0]) > (pA->m_afExtents[0] * afAbsR[1][0] + pA->m_afExtents[1] * afAbsR[0][0] + (pB->m_afExtents[1] * afAbsR[2][2] + pB->m_afExtents[2] * afAbsR[2][1])))
        return TFALSE;
    if (!(__builtin_fabsf(afT[1] * afR[0][1] - afT[0] * afR[1][1]) > (pA->m_afExtents[0] * afAbsR[1][1] + pA->m_afExtents[1] * afAbsR[0][1] + (pB->m_afExtents[0] * afAbsR[2][2] + pB->m_afExtents[2] * afAbsR[2][0]))))
        return __builtin_fabsf(afT[1] * afR[0][2] - afT[0] * afR[1][2]) <= (pA->m_afExtents[0] * afAbsR[1][2] + pA->m_afExtents[1] * afAbsR[0][2] + (pB->m_afExtents[0] * afAbsR[2][1] + pB->m_afExtents[1] * afAbsR[2][0]));
    return TFALSE;
}

TBOOL TUnk7F06A114Region::Unk7F06BDA4(const TVector4 &a_rPoint) const
{
    TVector4 vDelta = a_rPoint - m_vCenter;
    TINT i = 0;
    TVector4 *pDelta = &vDelta;
    for (; i <= 2; i++) {
        if (!(__builtin_fabsf(pDelta->Unk7F299154(m_avAxes[i])) <= m_afExtents[i]))
            return TFALSE;
    }
    return TTRUE;
}

TUINT TUnk7F06A114::Unk7F06BE74(const TVector4 &a_rPoint)
{
    TUINT i = 0;
    for (; i < m_uiNumRegions; i++) {
        if (m_pRegions[i].m_iCamera != -1 && m_pRegions[i].Unk7F06BDA4(a_rPoint) == TTRUE)
            return i;
    }
    return -1;
}

void TUnk7F06A114::Unk7F06BEF8()
{
    for (TUINT i = 0; i < m_uiNumRegions; i++) {
        for (TUINT j = 0; j < m_uiNumRegions; j++) {
            if (i != j && m_pRegions[i].Unk7F06B7FC(m_pRegions[j])) {
                TINT iIndex = j;
                m_pRegions[i].m_oNeighbours.Add(iIndex);
            }
        }
    }
}

TBOOL TUnk7F06A114::Unk7F06BFA4(TFLOAT a_fDeltaTime)
{
    TKernelInterface::ms_pSingleton->GetSystemTimer()->Update();
    TMemory::MemInfo oInfo;
    TMemory::GetMemInfo(oInfo, TNULL);
    TUINT uiUsed = oInfo.m_uiTotalUsed;
    switch (m_iUnkD4) {
    case LOADINGSTATE_Collision:
        m_oUnk218.Unk7F028164();
        new TUnk801958E8();
        PrintMemInfo("LOADINGSTATE_Collision", TNULL);
        break;
    case LOADINGSTATE_NTARead1a:
    {
        m_pLoader = new TUnk7F23FA40();
        TBOOL bNoDirectory = m_oParams.m_szUnk04 == TNULL;
        if (lbl_80195920 == 0)
            Unk7F23FA60(m_pLoader, m_oParams.m_apszUnk0C[0], &m_oLists, bNoDirectory, TFALSE);
        else
            Unk7F23FA60(m_pLoader, m_oParams.m_apszUnk0C[1], &m_oLists, bNoDirectory, TFALSE);
    }
        break;
    case LOADINGSTATE_NTARead2: {
        TUnk7F23FA40 oLoader;
        Unk7F23FA60(&oLoader, m_oParams.m_apszUnk0C[2], &m_oLists, m_oParams.m_szUnk04 == TNULL, TTRUE);
        break;
    }
    case LOADINGSTATE_NTARead3a:
        m_pLoader = new TUnk7F23FA40();
        Unk7F23FA60(m_pLoader, m_oParams.m_apszUnk0C[3], &m_oLists, m_oParams.m_szUnk04 == TNULL, TFALSE);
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
        Unk7F23FBF0(m_pLoader);
        break;
    case LOADINGSTATE_NTARead1i:
    case LOADINGSTATE_NTARead3i:
        Unk7F23FBF0(m_pLoader);
        delete m_pLoader;
        m_pLoader = TNULL;
        break;
    case LOADINGSTATE_LoadPhaseMats:
        m_iUnk20C = TUnk7F05A498::ms_pSingleton->Unk7F05A5E4("data/common/phasettl.ttl");
        Unk7F06CAD4();
        PrintMemInfo("LOADINGSTATE_LoadPhaseMats", TNULL);
        break;
    case LOADINGSTATE_LoadWorld:
        Unk7F06AE7C(&m_oParams, m_oLists.m_oUnk48.Size() > 0 ? &m_oLists.m_oUnk48 : TNULL);
        if (m_oParams.m_szUnk44 != TNULL)
            TUnk7F055728::Unk7F0574E4(m_oParams.m_szUnk44);
        if (m_oParams.m_szUnk08 != TNULL)
            m_iUnk210 = TUnk7F05A498::ms_pSingleton->Unk7F05A5E4(m_oParams.m_szUnk08);
        if (m_pUnk58 != TNULL)
            TUnk80195C50::ms_pSingleton->Unk7F1AC5BC(((const TCHAR **)m_pUnk58)[4]);
        PrintMemInfo("LOADINGSTATE_LoadWorld", TNULL);
        break;
    case LOADINGSTATE_LoadCameras:
        Unk7F06AF1C(TString8(m_oParams.m_szUnk20));
        PrintMemInfo("LOADINGSTATE_LoadCameras", TNULL);
        break;
    case LOADINGSTATE_Particles:
        TUnk7F21D4E8::ms_pSingleton->Unk7F21DF2C(m_oParams.m_szUnk28);
        PrintMemInfo("LOADINGSTATE_Particles", TNULL);
        break;
    case LOADINGSTATE_CommonSound:
        m_oUnk218.Unk7F02816C();
        TUnk8019570C::ms_pSingleton->Unk7F039A84(1);
        TUnk8019570C::ms_pSingleton->Unk7F039B20(1);
        TUnk8019570C::ms_pSingleton->Unk7F0397A4(m_oParams.m_apszUnk30, m_oParams.m_iUnk34);
        PrintMemInfo("LOADINGSTATE_CommonSound", TNULL);
        break;
    case LOADINGSTATE_LevelSound:
        TUnk8019570C::ms_pSingleton->Unk7F039884(m_oParams.m_apszUnk38, m_oParams.m_iUnk3C);
        PrintMemInfo("LOADINGSTATE_LevelSound", TNULL);
        break;
    case LOADINGSTATE_EntityManager:
        m_oUnk218.Unk7F028164();
        new ANTEntityManager();
        new TUnk80195D30();
        TUnk7F1FFB9C::ms_pSingleton->Unk7F1FFC58(m_oParams.m_iUnk00);
        PrintMemInfo("LOADINGSTATE_EntityManager", TNULL);
        break;
    case LOADINGSTATE_SS:
        new ASSeqController();
        ASSeqController::ms_pSingleton->Unk7F23A89C(m_oParams.m_szUnk40);
        PrintMemInfo("LOADINGSTATE_SS", TNULL);
        break;
    case LOADINGSTATE_PathFinding:
        (new AAINetwork())->Load(TString8(m_oParams.m_szUnk1C));
        PrintMemInfo("LOADINGSTATE_PathFinding", TNULL);
        break;
    case LOADINGSTATE_Projectile:
        new TUnk80195C20(m_oParams.m_piUnk48);
        PrintMemInfo("LOADINGSTATE_Projectile", TNULL);
        break;
    case LOADINGSTATE_EnemyFactory:
        new TUnk80195AE0();
        new TUnk7F14BA28();
        PrintMemInfo("LOADINGSTATE_EnemyFactory", TNULL);
        break;
    case LOADINGSTATE_CreateEntities:
        ANTEntityManager::ms_pSingleton->Unk7F080B88(TString8(m_oParams.m_szUnk24));
        PrintMemInfo("LOADINGSTATE_CreateEntities", TNULL);
        break;
    case LOADINGSTATE_Misc:
        new TUnk80195D14();
        new TUnk7F015928();
        if (m_iUnk1E0 != 0)
            Unk7F06A2F8();
        new AMultiViewportManager();
        new TUnk80195D08();
        TUnk7F055728::ms_pSingleton->Unk7F055F20(m_oParams.m_szUnk2C);
        Unk7F006B28(&lbl_80195A50, &lbl_80195A54, lbl_80195A58);
        (new TUnk7F14A874())->Unk7F14A8BC();
        m_oUnk218.Unk7F02816C();
        PrintMemInfo("LOADINGSTATE_Misc", TNULL);
        break;
    default:
        return TFALSE;
    }
    TKernelInterface::ms_pSingleton->GetSystemTimer()->Update();
    TMemory::GetMemInfo(oInfo, TNULL);
    m_aSteps[m_iUnkD4].m_fTime = TKernelInterface::ms_pSingleton->GetSystemTimer()->GetDelta();
    m_aSteps[m_iUnkD4].m_uiMem = oInfo.m_uiTotalUsed - uiUsed;
    m_iUnkD4++;
    return m_iUnkD4 > LOADINGSTATE_Misc;
}

// The loading steps' times (the table at 0xD8 holds a time and the memory
// used for each step).
#define PRINT_STEP(a_i, a_szName) \
    TDebug_FinalPrintf("\t[%s] - time: %.2f, used mem: %d kbytes\n", a_szName, m_aSteps[a_i].m_fTime, \
                       m_aSteps[a_i].m_uiMem >> 10)

void TUnk7F06A114::Unk7F06C644()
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

void TUnk7F06A114::Unk7F06CAD4()
{
    for (TINT i = 0; i < 2; i++) {
        m_aPhases[i].m_pTexture08 = TUnk7F05A498::ms_pSingleton->Unk7F05A510(lbl_800504A0[i].m_szSkin);
        m_aPhases[i].m_pTexture0C = TUnk7F05A498::ms_pSingleton->Unk7F05A510(lbl_800504A0[i].m_szTable);
        m_aPhases[i].m_pTexture10 = TUnk7F05A498::ms_pSingleton->Unk7F05A510(lbl_800504A0[i].m_szMask);
        ASpriteTexture *pSkinTexture = m_aPhases[i].m_pTexture08->m_pTexture;
        ASpriteTexture *pTableTexture = m_aPhases[i].m_pTexture0C->m_pTexture;
        ASpriteTexture *pMaskTexture = m_aPhases[i].m_pTexture10->m_pTexture;
        m_aPhases[i].m_pTexture08->m_iUnk18++;
        m_aPhases[i].m_pTexture0C->m_iUnk18++;
        m_aPhases[i].m_pTexture10->m_iUnk18++;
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

void TUnk7F06A114::Unk7F06CC6C()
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
        TUnk7F05A510 *pTexture08 = m_aPhases[i].m_pTexture08;
        if (pTexture08 != TNULL)
            pTexture08->m_iUnk18--;
        TUnk7F05A510 *pTexture0C = m_aPhases[i].m_pTexture0C;
        if (pTexture0C != TNULL)
            pTexture0C->m_iUnk18--;
        TUnk7F05A510 *pTexture10 = m_aPhases[i].m_pTexture10;
        if (pTexture10 != TNULL)
            pTexture10->m_iUnk18--;
        m_aPhases[i].m_pTexture08 = TNULL;
        m_aPhases[i].m_pTexture0C = TNULL;
        m_aPhases[i].m_pTexture10 = TNULL;
    }
}

TUnk7F06A114Phase *TUnk7F06A114::Unk7F06CDA0(TINT a_iIndex)
{
    return &m_aPhases[a_iIndex];
}

TUnk7F06A114CameraBase *TUnk7F06A114::Unk7F06CDB0(TINT a_iIndex, TINT a_iMode)
{
    if (a_iMode == 1 && m_pCameras[a_iIndex].m_pChild != TNULL)
        return m_pCameras[a_iIndex].m_pChild;
    return &m_pCameras[a_iIndex];
}

// The ptr list's size, which the world's destructor loops over (fn_7F06CDE4).
template TINT T2DynamicVector<TUnk7F05A510 *>::Size() const;

void TUnk7F06A114Neighbours::Add(const TINT &a_rIndex)
{
    m_aIndices[m_iCount] = a_rIndex;
    m_iCount++;
}

inline TUnk7F06A114Lists::~TUnk7F06A114Lists() {}

inline TUnk7F06A114Camera::~TUnk7F06A114Camera()
{
    delete m_pChild;
    m_pChild = TNULL;
}

// The table is defined after the functions: the original writes its strings
// after every function's constants.
const TUnk7F06A114PhaseNames lbl_800504A0[2] = {
    { "char\\danny_phase.tga", "char\\danny_phase_table.tga", "char\\danny_phase_mask.tga" },
    { "char\\Gen_phase.tga", "char\\danny_phase_table.tga", "char\\Gen_phase_mask.tga" },
};

// The original's last constant, -1.0f, is read by no code: a constant of a
// function the linker removed (TSTRIPPED). This stand-in gives it.
static TSTRIPPED TFLOAT Unk7F06A114_StrippedConstant()
{
    return -1.0f;
}
