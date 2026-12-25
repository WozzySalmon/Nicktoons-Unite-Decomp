// Unit 0x7F1B55FC-0x7F1B5CA8: ANetworkEditState.
#include <new>
// This unit has the second copy of the probe entity's vtables.
#pragma implementation "AAINetworkProbeEntity.h"
#define AAINETWORKPROBEENTITY_SECOND_COPY
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/AAISteer.h"
#include "game/ANTWorldEntity.h"
#include "game/AAIMoveProbe.h"
#include "game/AAINode.h"
#include "toshi/TKernelInterface.h"
#include "toshi/TScheduler.h"
#include "toshi/TMath.h"
#include "toshi/T2GlobalAllocator.h"
#include "game/AGameState.h"
#include "game/AApplication.h"
#include "game/AFreeCamera.h"
#include "game/AGUISystem.h"
#include "game/AKeyFrameLibraryManager.h"
#include "game/ALoadingScreenState.h"
#include "game/AMultiViewportManager.h"
#include "game/ANTEntityManager.h"
#include "game/ATerrainInterface.h"
#include "game/AModelInstance.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AModelManager.h"
#include "game/ACollisionObject.h"
#include "game/ACollisionManager2.h"
#include "toshi/TFile.h"
#include "toshi/TGUIScreen.h"
#include "toshi/TString8.h"
#include "toshi/TVector2.h"
#include "toshi/TModelSceneObject.h"

// ANetworkEditState: a debug state that loads the "testpatch" terrain
// model, gives it a collision object and shows it through the free camera
// (the AI network editor's world). The name is the "ANetworkEditState" text
// in the file's .rodata; like AModelViewState, nothing makes one, so it has
// no constructor and no TClass of its own.


class ANetworkEditState : public AGameState {
public:
    virtual ~ANetworkEditState();

    virtual TBOOL ProcessInput(const TInputInterface::InputEvent *a_pInputEvent);
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();

    AModelInstance *m_pModel;    // 0x58: "testpatch"
    ACollisionObject *m_pCollision;  // 0x5C
    ACollisionModelSet *m_pSet;        // 0x60
    ACollisionModelInstance *m_pList;       // 0x64
};

// After the class: its vtables come before ANetworkEditState's.
#include "game/AAINetworkProbeEntity.h"

ANetworkEditState::~ANetworkEditState()
{
}

// Stand-in for the stripped function that used the class name: the text
// sits between the destructor and OnUpdate's constants.
static TSTRIPPED const TCHAR *ANetworkEditState_StrippedName() { return "ANetworkEditState"; }

TBOOL ANetworkEditState::OnUpdate(TFLOAT a_fDeltaTime)
{
    m_pModel->SetVisible(1);
    m_pModel->SetCulled(1);
    TVector4 vStart = TVector4::VEC_ZERO;
    TVector4 vDirection = TVector4::VEC_ZERO;
    TGUIScreen *pScreen = AGUISystem::GetSingleton()->m_pScreen;
    TVector2 vPointer((TFLOAT)pScreen->m_iPointerX, (TFLOAT)pScreen->m_iPointerY);
    TFLOAT fDistance = 100.0f;
    // CONSTLOCAL: the function matches only with this constant in a local; the
    // name is a guess (the search's flags, as CollideSweptAABB's in ACollisionManager2.h).
    TINT iFlags = 1;
    ACollisionHitList oHits;

    ACollisionObject *pResult = ACollisionManager2::ms_pSingleton->CollideRay(vStart, vDirection, fDistance, &oHits, TNULL,
                                                                       TNULL, iFlags, -0xB1, 0x27);
    if (pResult && pResult->m_iOwnerKind == 0) {
        TVector4 vHit = vStart + vDirection * fDistance;
    }
    return AGameState::OnUpdate(a_fDeltaTime);
}

void ANetworkEditState::OnInsertion()
{
    new ACollisionManager2;
    new ANTEntityManager;
    ATextureLibraryManager::ms_pSingleton->LoadLibrary("data/testpatch.ttl");
    AKeyFrameLibraryManager::GetSingleton()->LoadLibrary("data/testpatch");

    TFile *pFile = TFile::Create(TString8("data/testpatch.trb"), 1);
    if (pFile) {
        AModelManager::ms_pSingleton->LoadModel(pFile, TString8("testpatch"));
        m_pModel = AModelManager::ms_pSingleton->CreateInstance(TString8("testpatch"));
        m_pModel->SetVisible(1);
        m_pModel->SetPositionAndDirection(TVector4::VEC_ZERO, TVector4::VEC_POSX);
        m_pSet = new ACollisionModelSet();
        m_pList = new ACollisionModelInstance();
        m_pCollision = new ACollisionObject(this, -1);
        TModelSceneObject *pSceneObject = m_pModel->m_pSceneObject;
        m_pSet->Create(pSceneObject->m_pModelRef->GetModel());
        m_pList->Create(m_pSet, m_pModel->m_pSceneObject);
        m_pCollision->m_pList = m_pList;
        ACollisionManager2::ms_pSingleton->AddObject(m_pCollision);
    }

    g_oTheApp.SetInGame(1);
    new AMultiViewportManager;
    new ATerrainInterface;
    AGUISystem::GetSingleton()->m_pScreen->SetPointerVisible(TTRUE);
    AGameState::OnInsertion();
    ACameraManager::GetSingleton()->GetCurrentCamera()->LookAtPoint(TVector4(5.0f, -5.0f, 0.0f, 1.0f),
                                                         TVector4(0.0f, 0.0f, 0.0f, 1.0f));
}

void ANetworkEditState::OnRemoval()
{
    m_pCollision->m_oNode.Remove();
    delete m_pCollision;
    m_pCollision = TNULL;
    if (m_pList)
        m_pList->Destruct(3);
    m_pList = TNULL;
    delete m_pSet;
    m_pSet = TNULL;
    ATerrainInterface::GetSingleton()->DestroyResource();
    delete ATerrainInterface::GetSingleton();
    delete AMultiViewportManager::ms_pSingleton;
    AModelManager::ms_pSingleton->DestroyInstance(m_pModel);
    m_pModel = TNULL;
    AModelManager::ms_pSingleton->UnloadAll();
    AKeyFrameLibraryManager::GetSingleton()->UnloadAllLibraries();
    delete ACollisionManager2::ms_pSingleton;
    delete ANTEntityManager::ms_pSingleton;
    AGameState::OnRemoval();
}

void ANetworkEditState::OnActivate()
{
    AGameState::OnActivate();
}

void ANetworkEditState::OnDeactivate()
{
    AGameState::OnDeactivate();
}

TBOOL ANetworkEditState::ProcessInput(const TInputInterface::InputEvent *a_pInputEvent)
{
    return TFALSE;
}

// Stand-ins for stripped functions of the network editor. They made a probe
// entity (its vtables and its colour's constants are here), read a table of
// 16 points (eight pairs) and used -1.0f and 0.0f.
static TSTRIPPED ANTWorldEntity *ANetworkEditState_StrippedProbe()
{
    AAINetworkProbeEntity *pEntity = new AAINetworkProbeEntity;
    pEntity->SetHalfSize(TVector4(0.15f, 0.6f, 0.15f, 1.0f));
    return pEntity;
}

static TSTRIPPED TFLOAT ANetworkEditState_StrippedPoints(TINT a_iPoint)
{
    static const TFLOAT s_aafPoints[16][4] __attribute__((aligned(16))) = {
        { 0.0f, 0.0f, 0.0f, 1.0f },
        { 0.0f, 0.0f, -1.8f, 1.0f },
        { -2.9f, 0.0f, 1.0f, 1.0f },
        { -4.5f, -1.3f, 1.0f, 1.0f },
        { -2.9f, 0.0f, 1.0f, 1.0f },
        { -4.5f, -1.3f, 1.0f, 1.0f },
        { 0.0f, 0.0f, 0.0f, 1.0f },
        { 0.0f, 0.0f, -1.9f, 1.0f },
        { -1.0f, 0.0f, 2.5f, 1.0f },
        { -1.0f, -1.0f, 4.5f, 1.0f },
        { 1.3f, 0.0f, 1.0f, 1.0f },
        { 3.82f, 0.0f, 1.0f, 1.0f },
        { -1.0f, -1.0f, 4.5f, 1.0f },
        { -1.0f, -1.6f, 5.85f, 1.0f },
        { -5.48f, -1.3f, 1.0f, 1.0f },
        { -7.45f, -2.2f, 1.0f, 1.0f }
    };
    if (s_aafPoints[a_iPoint][0] < -1.0f)
        return 0.0f;
    return s_aafPoints[a_iPoint][1];
}
