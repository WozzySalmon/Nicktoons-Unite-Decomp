// Unit 0x7F014118-0x7F0147DC (the first file of the old game/AModelViewState.cpp):
// AModelViewState, a debug state that loads the "worldmodel" terrain and
// model and shows it through the free camera. Its name is the
// "ModelViewState" text in the unit's .rodata. Nothing makes one (its
// constructor was stripped), so it has no TClass of its own.
#include <new>
// The original's .rodata has TRenderName.h's "[ERROR]" message and
// TTextureFactory.h's two names after "bad_alloc".
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/AGameState.h"
#include "game/AApplication.h"
#include "game/AFreeCamera.h"
#include "game/AGUISystem.h"
#include "game/AKeyFrameLibraryManager.h"
#include "game/ALoadingScreenState.h"
#include "game/AMultiViewportManager.h"
#include "game/ANTEntityManager.h"
#include "game/ATerrainInterface.h"
#include "game/AModelManager.h"
#include "game/ACollisionManager2.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TFile.h"
#include "toshi/TGUIScreen.h"
#include "toshi/TString8.h"
#include "toshi/TVector2.h"

extern T2GlobalAllocator g_oGlobalAllocator;

class AModelViewState : public AGameState {
public:
    TSTRIPPED AModelViewState();
    virtual ~AModelViewState();

    // Moves the free camera.
    virtual TBOOL ProcessInput(const TInputInterface::InputEvent *a_pInputEvent);
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    // Creates the collision world and the entity manager, loads the model
    // and the terrain, and points the camera at the origin.
    virtual void OnInsertion();
    // Destroys what OnInsertion made.
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();

    TSTRIPPED const TCHAR *GetName() const;

    TINT m_iMaterialLibrary; // 0x58: "data/worldmodel.ttl"
};

inline const TCHAR *AModelViewState::GetName() const
{
    return "ModelViewState";
}

AModelViewState::~AModelViewState()
{
}

TBOOL AModelViewState::OnUpdate(TFLOAT a_fDeltaTime)
{
    TVector4 vStart = TVector4::VEC_ZERO;
    TVector4 vDirection = TVector4::VEC_ZERO;
    TGUIScreen *pScreen = AGUISystem::GetSingleton()->m_pScreen;
    TVector2 vPointer((TFLOAT)pScreen->m_iPointerX, (TFLOAT)pScreen->m_iPointerY);
    TFLOAT fDistance = 100.0f;
    ACollisionHitList oHits;

    ACollisionObject *pResult = ACollisionManager2::ms_pSingleton->CollideRay(vStart, vDirection, fDistance, &oHits, TNULL,
                                                                       TNULL, 1, -0xB1, 0x27);
    if (pResult && pResult->m_iOwnerKind == 0) {
        TVector4 vHit = vStart + vDirection * fDistance;
    }
    return AGameState::OnUpdate(a_fDeltaTime);
}

void AModelViewState::OnInsertion()
{
    new ACollisionManager2;
    new ANTEntityManager;
    m_iMaterialLibrary = ATextureLibraryManager::ms_pSingleton->LoadLibrary("data/worldmodel.ttl");
    AKeyFrameLibraryManager::GetSingleton()->LoadLibrary("data/worldmodel");

    TFile *pFile = TFile::Create(TString8("data/worldmodel.trb"), 1);
    if (pFile) {
        AModelManager::ms_pSingleton->LoadModel(pFile, TString8("worldmodel"));
        new ATerrainInterface;
        T2DynamicVector<TString8> oNames(&g_oGlobalAllocator, 2, 2);
        AModelNameList oTerrain;
        oNames.Append(TString8("worldmodel"));
        oTerrain.m_pNameVector = &oNames;
        ATerrainInterface::GetSingleton()->LoadSections(&oTerrain);
        TFile::Destroy(pFile);
    }

    g_oTheApp.SetUnk74(1);
    new AMultiViewportManager;
    AGUISystem::GetSingleton()->m_pScreen->SetPointerVisible(TTRUE);
    AGameState::OnInsertion();
    ACameraManager::GetSingleton()->GetCurrentCamera()->LookAtPoint(TVector4(5.0f, -5.0f, 0.0f, 1.0f),
                                                         TVector4(0.0f, 0.0f, 0.0f, 1.0f));
}

// A stripped function of this file used -1.0f (the original's .rodata has
// it after OnInsertion's constants).
static TSTRIPPED TFLOAT AModelViewState_StrippedMinusOne() { return -1.0f; }

void AModelViewState::OnRemoval()
{
    ATerrainInterface::GetSingleton()->DestroyResource();
    delete ATerrainInterface::GetSingleton();
    delete AMultiViewportManager::ms_pSingleton;
    AModelManager::ms_pSingleton->UnloadAll();
    AKeyFrameLibraryManager::GetSingleton()->UnloadAllLibraries();
    ATextureLibraryManager::ms_pSingleton->UnloadLibrary(m_iMaterialLibrary);
    m_iMaterialLibrary = 0;
    delete ACollisionManager2::ms_pSingleton;
    delete ANTEntityManager::ms_pSingleton;
    AGameState::OnRemoval();
}

void AModelViewState::OnActivate()
{
    AGameState::OnActivate();
}

void AModelViewState::OnDeactivate()
{
    AGameState::OnDeactivate();
}

TBOOL AModelViewState::ProcessInput(const TInputInterface::InputEvent *a_pInputEvent)
{
    return ACameraManager::GetSingleton()->GetCurrentCamera()->HandleSticks((AStickEventView *)a_pInputEvent);
}
