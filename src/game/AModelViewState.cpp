// Unit 0x7F014118-0x7F0147DC (the first file of the old game/Unk7F014118.cpp):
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
#include "game/TUnk7F05EF50.h"
#include "game/TUnk801958E8.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TFile.h"
#include "toshi/TGUIScreen.h"
#include "toshi/TString8.h"
#include "toshi/TVector2.h"

extern T2GlobalAllocator lbl_80197624;
extern AMultiViewportManager *lbl_80195850 __asm__("lbl_80195850");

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
    TUnk7F063540Hits oHits;
    oHits.m_iCount = 0;
    TUnk7F0649Hit *pHit = oHits.m_aHits;
    for (TINT i = 0; i < 0x100; i++) {
        pHit->m_iUnk0 = 0;
        pHit->m_iUnk4 = -1;
        pHit->m_iUnk8 = -1;
        pHit->m_fUnkC = -1.0f;
        pHit->m_iUnk10 = 0;
        pHit++;
    }

    TUnk7F068444 *pResult = TUnk801958E8::ms_pSingleton->Unk7F063540(vStart, vDirection, fDistance, &oHits, TNULL,
                                                                       TNULL, 1, -0xB1, 0x27);
    if (pResult && pResult->m_iUnk3C == 0) {
        TVector4 vHit = vStart + vDirection * fDistance;
    }
    return AGameState::OnUpdate(a_fDeltaTime);
}

void AModelViewState::OnInsertion()
{
    new TUnk801958E8;
    new ANTEntityManager;
    m_iMaterialLibrary = TUnk7F05A498::ms_pSingleton->Unk7F05A5E4("data/worldmodel.ttl");
    AKeyFrameLibraryManager::GetSingleton()->LoadLibrary("data/worldmodel");

    TFile *pFile = TFile::Create(TString8("data/worldmodel.trb"), 1);
    if (pFile) {
        TUnk7F05EF50::ms_pSingleton->Unk7F05F710(pFile, TString8("worldmodel"));
        new ATerrainInterface;
        T2DynamicVector<TString8> oNames(&lbl_80197624, 2, 2);
        TUnk7F04616C oTerrain;
        oNames.Append(TString8("worldmodel"));
        oTerrain.m_pNameVector08 = &oNames;
        ATerrainInterface::GetSingleton()->Unk7F046124(&oTerrain);
        TFile::Destroy(pFile);
    }

    g_oTheApp.SetUnk74(1);
    new AMultiViewportManager;
    AGUISystem::GetSingleton()->m_pScreen->SetPointerVisible(TTRUE);
    AGameState::OnInsertion();
    TUnk7F01FCE8::GetSingleton()->GetUnk4()->Unk7F01F518(TVector4(5.0f, -5.0f, 0.0f, 1.0f),
                                                         TVector4(0.0f, 0.0f, 0.0f, 1.0f));
}

// A stripped function of this file used -1.0f (the original's .rodata has
// it after OnInsertion's constants).
static TSTRIPPED TFLOAT AModelViewState_StrippedMinusOne() { return -1.0f; }

void AModelViewState::OnRemoval()
{
    ATerrainInterface::GetSingleton()->DestroyResource();
    delete ATerrainInterface::GetSingleton();
    delete lbl_80195850;
    TUnk7F05EF50::ms_pSingleton->Unk7F05F45C();
    AKeyFrameLibraryManager::GetSingleton()->UnloadAllLibraries();
    TUnk7F05A498::ms_pSingleton->Unk7F05A778(m_iMaterialLibrary);
    m_iMaterialLibrary = 0;
    delete TUnk801958E8::ms_pSingleton;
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
    return TUnk7F01FCE8::GetSingleton()->GetUnk4()->Unk7F01FFD8((TUnk7F01FFD8 *)a_pInputEvent);
}
