// Unit 0x7F1B55FC-0x7F1B5CA8: ANetworkEditState.
#include <new>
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
#include "game/TUnk7F05EF50.h"
#include "game/TUnk7F068444.h"
#include "game/TUnk801958E8.h"
#include "toshi/TFile.h"
#include "toshi/TGUIScreen.h"
#include "toshi/TString8.h"
#include "toshi/TVector2.h"

// ANetworkEditState: a debug state that loads the "testpatch" terrain
// model, gives it a collision object and shows it through the free camera
// (the AI network editor's world). The name is the "ANetworkEditState" text
// in the file's .rodata; like AModelViewState, nothing makes one, so it has
// no constructor and no TClass of its own.


class ANetworkEditState : public AGameState {
public:
    virtual ~ANetworkEditState();

    virtual TBOOL ProcessInput(const TInputInterface::InputEvent *a_pInputEvent);
    // Near miss: the original swaps the saved registers holding &fDistance
    // and &oHits (r23/r24).
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime) __asm__("fn_7F1B562C");
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();

    AModelInstance *m_pModel;    // 0x58: "testpatch"
    TUnk7F068444 *m_pCollision;  // 0x5C
    TUnk7F067434 *m_pSet;        // 0x60
    TUnk7F067DE0 *m_pList;       // 0x64
};

ANetworkEditState::~ANetworkEditState()
{
}

// Stand-in for the stripped function that used the class name: the text
// sits between the destructor and OnUpdate's constants.
static TSTRIPPED const TCHAR *ANetworkEditState_StrippedName() { return "ANetworkEditState"; }

TBOOL ANetworkEditState::OnUpdate(TFLOAT a_fDeltaTime)
{
    m_pModel->Unk7F05C010(1);
    m_pModel->Unk7F05C0D0(1);
    TVector4 vStart = TVector4::VEC_ZERO;
    TVector4 vDirection = TVector4::VEC_ZERO;
    TGUIScreen *pScreen = AGUISystem::GetSingleton()->m_pScreen;
    TVector2 vPointer((TFLOAT)pScreen->m_iPointerX, (TFLOAT)pScreen->m_iPointerY);
    TFLOAT fDistance = 100.0f;
    TUnk7F063540Hits oHits;

    TUnk7F068444 *pResult = TUnk801958E8::ms_pSingleton->Unk7F063540(vStart, vDirection, fDistance, &oHits, TNULL,
                                                                       TNULL, 1, -0xB1, 0x27);
    if (pResult && pResult->m_iUnk3C == 0) {
        TVector4 vHit = vStart + vDirection * fDistance;
    }
    return AGameState::OnUpdate(a_fDeltaTime);
}

void ANetworkEditState::OnInsertion()
{
    new TUnk801958E8;
    new ANTEntityManager;
    TUnk7F05A498::ms_pSingleton->Unk7F05A5E4("data/testpatch.ttl");
    AKeyFrameLibraryManager::GetSingleton()->LoadLibrary("data/testpatch");

    TFile *pFile = TFile::Create(TString8("data/testpatch.trb"), 1);
    if (pFile) {
        TUnk7F05EF50::ms_pSingleton->Unk7F05F710(pFile, TString8("testpatch"));
        m_pModel = TUnk7F05EF50::ms_pSingleton->Unk7F05F25C(TString8("testpatch"));
        m_pModel->Unk7F05C010(1);
        m_pModel->Unk7F05BD54(TVector4::VEC_ZERO, TVector4::VEC_POSX);
        m_pSet = new TUnk7F067434();
        m_pList = new TUnk7F067DE0();
        m_pCollision = new TUnk7F068444(this, -1);
        TUnk7F0674F8 *pEntity = (TUnk7F0674F8 *)m_pModel->m_pUnk04;
        m_pSet->Unk7F0674F8(*pEntity->m_ppModel);
        m_pList->Unk7F067E24(m_pSet, (TUnk7F0674F8 *)m_pModel->m_pUnk04);
        m_pCollision->m_pList = m_pList;
        TUnk801958E8::ms_pSingleton->Unk7F064710(m_pCollision);
    }

    g_oTheApp.SetUnk74(1);
    new AMultiViewportManager;
    new ATerrainInterface;
    AGUISystem::GetSingleton()->m_pScreen->SetPointerVisible(TTRUE);
    AGameState::OnInsertion();
    TUnk7F01FCE8::GetSingleton()->GetUnk4()->LookAtPoint(TVector4(5.0f, -5.0f, 0.0f, 1.0f),
                                                         TVector4(0.0f, 0.0f, 0.0f, 1.0f));
}

void ANetworkEditState::OnRemoval()
{
    m_pCollision->m_oNode.Remove();
    delete m_pCollision;
    m_pCollision = TNULL;
    if (m_pList)
        m_pList->Unk7F067DFC(3);
    m_pList = TNULL;
    delete m_pSet;
    m_pSet = TNULL;
    ATerrainInterface::GetSingleton()->DestroyResource();
    delete ATerrainInterface::GetSingleton();
    delete AMultiViewportManager::ms_pSingleton;
    TUnk7F05EF50::ms_pSingleton->Unk7F05F410(m_pModel);
    m_pModel = TNULL;
    TUnk7F05EF50::ms_pSingleton->Unk7F05F45C();
    AKeyFrameLibraryManager::GetSingleton()->UnloadAllLibraries();
    delete TUnk801958E8::ms_pSingleton;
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
