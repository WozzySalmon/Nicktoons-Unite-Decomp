// Unit 0x7F006C64-0x7F0077A0: AFrontEndMainMenuState
// (include/game/AFrontEndMainMenuState.h), the Nicktoons main menu. The TRB
// helpers before it are game/ATRBLoad.cpp.

#include <new>
#include "toshi/TTRB.h"
#include "toshi/TMemory.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TPString8.h"
#include "toshi/TStringManager.h"
#include "game/AApplication.h"
#include "game/AGameLoader.h"
#include "game/AFrontEndMainMenuState.h"
#include "game/AFrontEndPreLevelMovieState.h"
#include "game/AFrontEndSplashState.h"
#include "game/AGoddardSaveState.h"
#include "game/AGUISystem.h"
#include "game/AJoinManager.h"
#include "game/AMusicManager.h"
#include "game/ANickToonsWorldState.h"
#include "game/TLevelEntry.h"
#include "game/AGameStateController.h"
#include "game/ASoundManager.h"

void PrintMemInfo(const TCHAR *a_szName, TMemory::MemBlock *a_pMemBlock);


// The picture-name table in this unit's .sdata: the first two words are
// empty in the original. Three words are used so GCC puts each in .sdata.
static const TCHAR *s_pszUnk0 = TNULL;
static const TCHAR *s_pszUnk1 = TNULL;
static const TCHAR *s_pszUnk2 = "bkg_Splash_NTU_NTSC_ENG";

TClass *AFrontEndMainMenuState::GetClass() const { return &ms_oClass; }
TObject *AFrontEndMainMenuState::CreateTObject() { return new AFrontEndMainMenuState(); }
TObject *AFrontEndMainMenuState::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AFrontEndMainMenuState(); }
void AFrontEndMainMenuState::InitialiseClass() {}
void AFrontEndMainMenuState::DeinitialiseClass() {}

AFrontEndMainMenuState::AFrontEndMainMenuState(TBOOL a_bShowsCredits)
{
    m_bShowsCredits = a_bShowsCredits;
    m_pScreen = TNULL;
    m_iStartingLevel = 0;
    m_pPicture = TNULL;
    m_pPlasma = TNULL;
    m_iLevel = -1;
    m_fIdleTime = 0.0f;
    m_iStopsSounds = 1;
    AGameLoader::Unk7F00FCF4();
    AInputMap *pInputMap = AInputMapManager::ms_pSingleton->FindMap(TPString8::Create(TStringPools::GetTPString8Pool(), "FrontEndInputMap"));
    m_pInputMap = pInputMap;
}

AFrontEndMainMenuState::~AFrontEndMainMenuState()
{
    AGameLoader::Unk7F00FCF8();
}

void AFrontEndMainMenuState::Unk7F006DFC() {}

void AFrontEndMainMenuState::OnInsertion()
{
    AFrontEndState::OnInsertion();
    Unk7F006DFC();
    if (m_bShowsCredits) {
        m_pScreen = new ACreditsScreen(this, 1);
        m_pScreen->Open();
    } else {
        m_pScreen = new AMainMenuStartScreen(this);
        m_pScreen->Open();
    }
    AJoinManager::ms_pSingleton->ClearJoined();
}

void AFrontEndMainMenuState::OnRemoval()
{
    AGUIBackdrop *pPicture = m_pPicture;

    if (pPicture) {
        pPicture->RemoveFromParent();
        delete m_pPicture;
        m_pPicture = TNULL;
    }

    AMainMenuScreen *pMenu = m_pScreen;

    if (pMenu) {
        pMenu->Close();
        delete m_pScreen;
        m_pScreen = TNULL;
    }

    AMusicManager::ms_pSingleton->FadeOut(0.0f);
    for (;;) {
        TBOOL bLoop = (AMusicManager::ms_pSingleton->m_oCommands.m_oRoot.m_pNext != &AMusicManager::ms_pSingleton->m_oCommands.m_oRoot) ||
                      (AMusicManager::ms_pSingleton->m_pCommand != TNULL);
        if (bLoop == TFALSE)
            break;
        AMusicManager::ms_pSingleton->Update(1.0f);
    }

    AFrontEndState::OnRemoval();
}

TBOOL AFrontEndMainMenuState::LoadLevel(TINT a_iLevel)
{
    AGameLoader::LoadLevel(GetLevelEntry(a_iLevel));
    return TTRUE;
}

TBOOL AFrontEndMainMenuState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (m_pScreen != TNULL) {
        if (m_pScreen->HasIdleTimeout() != TFALSE) {
            m_fIdleTime += a_fDeltaTime;
            if (m_fIdleTime > 30.0f) {
                AGameStateController::ms_pSingleton->Shutdown();
                AGameStateController *pController = AGameStateController::ms_pSingleton;
                AFrontEndSplashState *pSplash = new AFrontEndSplashState();
                pController->PushState(pSplash);
                return TTRUE;
            }
        }
        m_pScreen->Update(a_fDeltaTime);
        if (m_pScreen != TNULL)
            goto parent;
    }

    if (m_iStartingLevel != TFALSE) {
        AJoinManager::ms_pSingleton->ClearJoined();
        if (m_iLevel == 14 || m_iLevel == 4 || m_iLevel == 17) {
            AFrontEndPreLevelMovieState *pPre = new AFrontEndPreLevelMovieState(TFALSE);
            pPre->SetLevel(m_iLevel);
            AGameStateController::ms_pSingleton->Shutdown();
            AGameStateController::ms_pSingleton->PushState(pPre);
            return TTRUE;
        }

        LoadLevel(m_iLevel);
        return TTRUE;
    }

    RemoveSelf();
    return TFALSE;

parent:
    return AGameState::OnUpdate(a_fDeltaTime);
}

void AFrontEndMainMenuState::OnActivate()
{
    g_oTheApp.SetInGame(0);
    AFrontEndState::OnActivate();

    if (m_pScreen)
        m_pScreen->OnActivate();

    T2GUIElement *pRoot = g_pT2GUI->m_pRootElement;
    TFLOAT fWidth, fHeight;
    pRoot->GetDimensions(fWidth, fHeight);

    m_pPlasma = new APlasmaBackground("data/matlibs/gui_plasma.ttl", "GradientBg", "PlasmaCloud", "PlasmaCloudAdditive");
    m_pPlasma->SetDimensions(fWidth, fHeight);
    pRoot->AddChildHead(m_pPlasma);
    m_pPlasma->Tick(0.0f);
    AGUISystem::ms_pSingleton->m_uiVisibleMask = 0xF;
    PrintMemInfo("FE", TNULL);
    m_iStopsSounds = 1;
}

void AFrontEndMainMenuState::OnDeactivate()
{
    if (m_pPicture) {
        m_pPicture->RemoveFromParent();
        delete m_pPicture;
        m_pPicture = TNULL;
    }

    if (m_pPlasma) {
        m_pPlasma->RemoveFromParent();
        delete m_pPlasma;
        m_pPlasma = TNULL;
    }

    TBOOL bSound = (ASoundManager::ms_pSingleton != TNULL);
    if (bSound == TTRUE && m_iStopsSounds == 1)
        ASoundManager::ms_pSingleton->Reset();

    AFrontEndState::OnDeactivate();
    g_oTheApp.SetInGame(0);

    if (m_pScreen)
        m_pScreen->OnDeactivate();
}

void AFrontEndMainMenuState::SetPicture(const TCHAR *a_szName)
{
    if (a_szName == TNULL) {
        AGUIBackdrop *pPicture = m_pPicture;

        if (pPicture) {
            pPicture->RemoveFromParent();
            delete m_pPicture;
            m_pPicture = TNULL;
        }
        return;
    }

    if (m_pPicture == TNULL) {
        T2GUIElement *pRoot = g_pT2GUI->m_pRootElement;
        m_pPicture = new AGUIBackdrop();
        pRoot->AddChildHead(m_pPicture);
        TFLOAT fWidth, fHeight;
        pRoot->GetDimensions(fWidth, fHeight);
        m_pPicture->SetDimensions(fWidth, fHeight);
    } else {
        m_pPicture->DestroyPictures();
    }
    m_pPicture->SetTexture(a_szName);
    m_pPlasma->m_uiFlags &= ~1;
}

void AFrontEndMainMenuState::HideBackground()
{
    SetPicture(TNULL);
    m_pPlasma->m_uiFlags |= 1;
}

void AFrontEndMainMenuState::OnSuspend() {}

void AFrontEndMainMenuState::OnResume(AGameState *a_pPreviousState) {}

TBOOL AFrontEndMainMenuState::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pInputEvent)
{
    if ((m_bStateFlags & 1) == 0)
        return TFALSE;
    m_fIdleTime = 0.0f;
    return m_pScreen == TNULL ? TFALSE : m_pScreen->ProcessCommand(a_iCommand, a_pInputEvent);
}

TBOOL AFrontEndMainMenuState::ProcessInput(const TInputInterface::InputEvent *a_pInputEvent)
{
    if ((m_bStateFlags & 1) == 0)
        return TFALSE;
    return m_pScreen == TNULL ? TFALSE : m_pScreen->ProcessInput(a_pInputEvent);
}

void AFrontEndMainMenuState::OnInputEvent(const TInputInterface::InputEvent *a_pInputEvent)
{
    if (m_pScreen)
        m_pScreen->OnInputEvent(a_pInputEvent);
}

void AFrontEndMainMenuState::SetMenu(AMainMenuScreen *a_pMenu)
{
    if (a_pMenu)
        a_pMenu->Open();
    m_pScreen = a_pMenu;
}

void AFrontEndMainMenuState::StartLevel(TINT a_iLevel)
{
    m_iLevel = a_iLevel;
    m_iStartingLevel = 1;
}

TClass AFrontEndMainMenuState::ms_oClass("AFrontEndMainMenuState", &AFrontEndState::ms_oClass, AFrontEndMainMenuState::CreateTObject, AFrontEndMainMenuState::CreateTObjectInPlace,
                       AFrontEndMainMenuState::InitialiseClass, AFrontEndMainMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AFrontEndMainMenuState), 4);
