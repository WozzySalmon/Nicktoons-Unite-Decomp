// game/ANickToonsWorldState.cpp (0x7F06D6E0-0x7F06F144, was
// game/ANickToonsWorldState.cpp): ANickToonsWorldState (include/game/ANickToonsWorldState.h).
// The level-table functions before it are src/game/ALevelTable.cpp.

#define ANICKTOONSWORLDSTATE_SOURCE 1

#include <new>
#include "toshi/TRenderName.h"
#include "game/AGUIMenu.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TMath.h"
#include "toshi/TVector2.h"
#include "toshi/TKernelInterface.h"
#include "toshi/TScheduler.h"
#include "toshi/TPString8Pool.h"
#include "toshi/TStringManager.h"
#include "toshi/TGUIScreen.h"
#include "game/ANickToonsWorldState.h"
#include "game/AGameLoader.h"
#include "game/AApplication.h"
#include "game/AGoddardSaveState.h"
#include "game/ASoundManager.h"
#include "game/AHudData.h"
#include "game/AFreeCamera.h"
#include "game/AJoinManager.h"
#include "game/AVibrationManager.h"
#include "game/ALetterBoxHudElement.h"
#include "game/APlayerEntity.h"
#include "game/AFlyThroughState.h"
#include "game/AFrontEndMainMenuState.h"
#include "game/AInGameMainMenuState.h"
#include "game/ASSeqState.h"
#include "game/ACamera.h"
#include "game/AWeaponUpgradeState.h"
#include "game/ANTWorldEntity.h"
#include "game/AMusicManager.h"
#include "game/AWorldStateView.h"
#include "game/ANTEntityManager.h"
#include "game/AWeaponManager.h"
#include "game/ALevelPieceManager.h"
#include "game/APlayerManager.h"
#include "game/ASSeqController.h"
#include "game/ALevelWorldView.h"
#include "toshi/T2Locale.h"
#include "game/TLevelEntry.h"


// Other units' data and functions.
extern TPString8 g_strANickToonsIngameState __asm__("g_strANickToonsIngameState");
extern TINT g_iWorldStateActive;
extern TINT g_pMenuInputDevice;

// ACounterHudElement's constructor (game/AFloatHudElement.cpp).
void *ACounterHudElement_Construct(void) __asm__("__18ACounterHudElement");
// AScrewHudElement's constructor (game/ACamera.cpp).
void *ConstructScrewHud(void) __asm__("__16AScrewHudElement");
void PauseCategory(void *a_pUnk, const TPString8 &a_rName, TINT a_iUnk) __asm__("PauseCategory__13ASoundManagerRC9TPString8i");
// The message box's AttachToCorner (game/AMessageBoxHudElement.cpp). Its header can't be
// included here: game/ACamera.h still has a stand-in of AGUIPicture.
void AttachToCorner(AMessageBoxHudElement *a_pMessageBox, T2GUIElement *a_pElement)
    __asm__("AttachToCorner__21AMessageBoxHudElementP12T2GUIElement");
void T2GUITransform_Rotate(const TFLOAT *a_pValue, TFLOAT a_fValue) __asm__("Rotate__14T2GUITransformf");
ACameraControllerView *ACameraController_Construct(void *a_pAlloc, void *a_pWorld) __asm__("__17ACameraControllerP16ACameraWorldView");
void SetCamera(ACameraControllerView *a_pObject, AFreeCamera *a_pCamera) __asm__("SetCamera__17ACameraControllerP7ACamera");
void SetFreeMode(ACameraControllerView *a_pObject, APlayerEntity *a_pPlayer) __asm__("SetFreeMode__17ACameraControlleri");
void MoveBack(TFLOAT a_fValue) __asm__("MoveBack__17ACameraControllerf");
void MoveLeft(TFLOAT a_fValue) __asm__("MoveLeft__17ACameraControllerf");

TDEFINE_CLASS(ANickToonsWorldState, ANTWorldGameState, 0x10000, 4);

// The singleton pointer is ANickToonsWorldState::ms_pSingleton (AWorldStateView in other units).
template <> ANickToonsWorldState *TSingleton<ANickToonsWorldState>::ms_pSingleton = TNULL;

ANickToonsWorldState::ANickToonsWorldState()
    : m_pCounterHud(TNULL), m_pViewport(TNULL), m_iUnk68(0), m_fPlayTime(0.0f), m_fUnk70(0.0f), m_iQuitLevel(0),
      m_fFade(0.0f), m_iFadeMode(0), m_fUnk84(5.0f), m_iLevelCompleted(0), m_iRestartLevel(0), m_iShowWeaponUpgrades(1), m_iUnk94(0),
      m_iUnk98(0), m_fEndDelay(0.0f), m_iUpgradesShown(0), m_iScoresShown(0), m_iSavedHudFlags(0xC2), m_pLivesHud(TNULL), m_pScrew(TNULL)
{
    m_iUnk124 = 5;
    m_pInputMap = AInputMapManagerView::ms_pSingleton->GetInputMap(g_strANickToonsIngameState);
    if (g_oTheApp.m_iSaveSlot == -1)
        g_oTheApp.m_iSaveSlot = 0;
}

ANickToonsWorldState::~ANickToonsWorldState()
{
}

void ANickToonsWorldState::OnActivate()
{
    g_oTheApp.SetUnk74(1);
    SetCamera(m_pViewport, g_oTheApp.m_pCameras->GetCurrentCamera());
    if (m_iLevelCompleted == 0 && m_iRestartLevel == 0) {
        m_HUDParams.SetFlags(m_iSavedHudFlags);
        AGUISystemView::ms_pSingleton->m_iVisibilityMask = 1;
    } else {
        m_HUDParams.SetFlags(0);
        AGUISystemView::ms_pSingleton->m_iVisibilityMask = 2;
    }
    ((TGUIScreen *)AGUISystemView::ms_pSingleton->m_pUnk4)->SetPointerVisible(TFALSE);
    m_iUnk78 = 0;
    if (AJoinManager::ms_pSingleton->m_oLostDevices.IsEmpty() == TTRUE)
        AJoinManager::ms_pSingleton->JoinAllDevices(0);
}

void ANickToonsWorldState::OnDeactivate()
{
    for (TINT i = 0; i <= 3; i++) {
        ACharacterHudElement *pUnk = (ACharacterHudElement *)APlayerManager::ms_pSingleton->GetPlayer(i)->m_iHudElement;
        if (pUnk != TNULL)
            pUnk->ShowCharacterPicture();
    }

    AGUISystemView::ms_pSingleton->m_iVisibilityMask = 2;
    AVibrationManager::ms_pSingleton->Reset();
    AGameState *pState = AGameStateController::ms_pSingleton->m_pCurrentState;
    if (pState != TNULL) {
        // Leaving for anything but a fly-through (or the in-game menu in
        // kinds 7 and 8) clears the music value and pauses the "Music"
        // channel; otherwise the players' HUD elements are hidden.
        TBOOL bLeaving = !pState->IsA(&AFlyThroughState::ms_oClass);
        if (bLeaving == TTRUE && pState->IsA(&AInGameMainMenuState::ms_oClass) &&
            (TUINT32)(static_cast<AInGameMainMenuState *>(pState)->m_iKind - 7) <= 1)
            bLeaving = TFALSE;
        if (bLeaving) {
            AMusicManager::ms_pSingleton->m_iPlaysNext = 0;
            ASoundManager::ms_pSingleton->PauseCategory(
                TPString8::Create(TStringPools::GetTPString8Pool(), "Music", TNULL), 1);
        } else if (APlayerManager::IsSingletonCreated() == TTRUE) {
            for (TUINT i = 0; i <= 3; i++) {
                APlayerEntity *pPlayer = APlayerManager::ms_pSingleton->GetPlayer(i);
                if (pPlayer != TNULL && pPlayer->m_iHudElement != 0)
                    pPlayer->m_pPlayerMarker->Hide();
            }
        }
        if (APlayerManager::IsSingletonCreated() == TTRUE)
            APlayerManager::ms_pSingleton->ReleaseAllButtons();
    }

    m_iSavedHudFlags = m_HUDParams.m_uiFlags;
    if (IsMessageShown() == TTRUE) {
        TUINT32 uiFlags = m_iSavedHudFlags;
        TBOOL bInMenu6 = TFALSE;
        if (pState != TNULL && pState->IsA(&AInGameMainMenuState::ms_oClass) == TTRUE)
            bInMenu6 = static_cast<AInGameMainMenuState *>(pState)->m_iKind == 6;
        if (!bInMenu6) {
            uiFlags |= 2;
            m_iSavedHudFlags = uiFlags;
        }
    }
    m_HUDParams.SetFlags(0);
}

static inline TFLOAT DegreesToRadians(TFLOAT a_fDegrees) { return a_fDegrees * 0.017453294f; }

void ANickToonsWorldState::OnInsertion()
{
    g_oTheApp.SetUnk74(1);
    m_pViewport = ACameraController_Construct(TMalloc(0x560, TNULL, TNULL, -1), m_pLevelWorld);
    ASSeqController::ms_pSingleton->FindActors();
    SetFreeMode(m_pViewport, APlayerManager::ms_pSingleton->GetPlayer(0));
    SetCamera(m_pViewport, g_oTheApp.m_pCameras->GetCurrentCamera());
    AssignFirstDevice();
    CreateLivesHUD();
    CreateScrewHUD();
    TMalloc(0xF4, TNULL, TNULL, -1);
    m_pCounterHud = (AHudElement *)ACounterHudElement_Construct();
    AHudElementManager::ms_pSingleton->AddMessageBox(m_pCounterHud);
    m_pCounterHud->Hide();
    FadeOutHUD();
    ((AWorldStateView *)this)->ShowHUD();
    AGameState::OnInsertion();
    g_oTheApp.SetUnk74(1);
    g_iWorldStateActive = 1;
    APlayerManager::ms_pSingleton->m_vSpawnPosition = APlayerManager::ms_pSingleton->GetCentre();
    StartOpeningSequence();
    AJoinManager::ms_pSingleton->m_iJoinMode = 0;
    TriggerRoomEntities();
    m_oUnkB4.SetAttachment(3, 6);
    T2GUITransform_Rotate((const TFLOAT *)&m_oUnkB4.GetTransform(), DegreesToRadians(90.0f));
    AttachToCorner(m_pMessageBox, &m_oUnkB4);
    m_oUnkB4.SetFlag(1, TFALSE);
    if (AWeaponManager::ms_pSingleton->m_iUnlockAllCheat == 1)
        AWeaponManager::ms_pSingleton->UnlockAll();
}

void ANickToonsWorldState::OnRemoval()
{
    AMusicManager::ms_pSingleton->FadeOut(0.0f);
    AVibrationManager::ms_pSingleton->Reset();
    AJoinManager::ms_pSingleton->m_iJoinMode = 2;
    g_iWorldStateActive = 0;
    g_oTheApp.SetUnk74(0);
    AHudElementManager::ms_pSingleton->RemoveMessageBox(m_pCounterHud);
    delete m_pCounterHud;
    m_pCounterHud = TNULL;
    delete m_pViewport;
    m_pViewport = TNULL;
    if (m_pLivesHud != TNULL) {
        AHudElementManager::ms_pSingleton->RemoveMessageBox((AHudElement *)m_pLivesHud);
        delete (AHudElement *)m_pLivesHud;
    }
    if (m_pScrew != TNULL) {
        AHudElementManager::ms_pSingleton->RemoveMessageBox((AHudElement *)m_pScrew);
        delete (AHudElement *)m_pScrew;
    }
    AGameState::OnRemoval();
}

void ANickToonsWorldState::OnResume(AGameState *a_pPreviousState)
{
    ASoundManager::ms_pSingleton->PauseCategory(
        TPString8::Create(TStringPools::GetTPString8Pool(), "Music", TNULL), 0);
    AMusicManager::ms_pSingleton->m_iPlaysNext = 1;
    AGameState::OnResume(a_pPreviousState);
    if (m_iLevelCompleted == 0) {
        m_HUDParams.SetFlags(m_iSavedHudFlags);
        AGUISystemView::ms_pSingleton->m_iVisibilityMask = 1;
    } else {
        m_HUDParams.SetFlags(0);
        AGUISystemView::ms_pSingleton->m_iVisibilityMask = 2;
    }
    if (m_pViewport != TNULL)
        m_pViewport->m_iUnk178 = 1;
}

TBOOL ANickToonsWorldState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (m_fEndDelay > 0.0f) {
        m_fEndDelay -= a_fDeltaTime;
        if (m_fEndDelay <= 0.0f) {
            if (m_pLevelWorld->m_uiLevel == 0xC) {
                g_oTheApp.SetUnk74(0);
                AGameLoader::EndLevel(0x12, 1);
                return TTRUE;
            }
            m_iLevelCompleted = 1;
        }
    }

    if (m_iLevelCompleted != 0) {
        if (m_iScoresShown == 0) {
            AGameStateController::ms_pSingleton->GetCurrentState()->HideMessage();
            AInGameMainMenuState *pMenu = new AInGameMainMenuState(6);
            pMenu->SetInputEvent(AInputDeviceManager::ms_pSingleton->GetFirstDevice());
            AGameStateController::ms_pSingleton->PushState(pMenu);
            m_iScoresShown = 1;
            return TTRUE;
        }
        TINT iCmd = GetLevelOrder(m_pLevelWorld->m_uiLevel);
        if (m_iUpgradesShown == 0) {
            g_oTheApp.m_pProgress->ReachLevel(iCmd);
            if (m_iShowWeaponUpgrades != 0)
                AGameStateController::ms_pSingleton->PushState(new AWeaponUpgradeState());
            m_iUpgradesShown = 1;
        } else {
            g_oTheApp.SetUnk74(0);
            AGameLoader::EndLevel(iCmd, 0);
            m_iUpgradesShown = 0;
        }
        return TTRUE;
    }
    if (m_iRestartLevel != 0) {
        TINT iLevel = m_pLevelWorld->m_uiLevel;
        g_oTheApp.SetUnk74(0);
        AGameLoader::EndLevel(iLevel, 0);
        m_iUpgradesShown = 0;
        return TTRUE;
    }
    if (m_iQuitLevel != 0) {
        g_oTheApp.SetUnk74(0);
        AGameLoader::EndLevel(0x12, 0);
        return TTRUE;
    }
    if (m_iUnk68 != 0)
        return TTRUE;

    m_pLevelWorld->Unk2(a_fDeltaTime);
    m_fPlayTime += a_fDeltaTime;
    UpdateCamera(a_fDeltaTime);
    switch (m_iFadeMode) {
    case 2: UpdateFadeToBlack(a_fDeltaTime); break;
    case 1: UpdateFadeFromBlack(a_fDeltaTime); break;
    }
    return AGameState::OnUpdate(a_fDeltaTime);
}

TBOOL ANickToonsWorldState::OnDeviceRemoved(void *a_pUnk)
{
    return TTRUE;
}

TBOOL ANickToonsWorldState::OnPlayerDeviceRemoved(TInputDevice *a_pDevice)
{
    return TTRUE;
}

TBOOL ANickToonsWorldState::OnDeviceInserted(void *a_pUnk)
{
    return TTRUE;
}

void ANickToonsWorldState::UpdateCamera(TFLOAT a_fDeltaTime)
{
    m_pViewport->Unk7F0705A8(a_fDeltaTime);
}

TBOOL ANickToonsWorldState::HandleCameraCommand(TINT a_iCommand)
{
    TFLOAT fTime = g_pKernel->m_pScheduler->m_DeltaTime;
    switch (a_iCommand) {
    case 0x14:
        m_pViewport->MoveForward(fTime);
        break;
    case 0x16:
        m_pViewport->MoveBack(fTime);
        break;
    case 0x12:
        m_pViewport->MoveLeft(fTime);
        break;
    case 0x13:
        m_pViewport->MoveRight(fTime);
        break;
    default:
        return TFALSE;
    }
    return TTRUE;
}

TBOOL ANickToonsWorldState::ProcessInput(const TInputInterface::InputEvent *a_pInputEvent)
{
    TINT iUnk = 1;
    if (m_iUnk98 <= 0)
        iUnk = 0;
    if (iUnk != 0)
        return TTRUE;

    TINT iResult = 0;
    if (m_pViewport->m_iUnk160 == 0)
        iResult = HandleCameraSticks(a_pInputEvent);
    if (iResult == 0)
        return AGameState::ProcessInput(a_pInputEvent);
    return TTRUE;
}

TBOOL AWorldStateView::OpenPauseMenu(TInputDevice *a_pDevice)
{
    AInGameMainMenuState *pMenu = new AInGameMainMenuState(1);
    pMenu->SetInputEvent(a_pDevice);
    AGameStateController::ms_pSingleton->PushState(pMenu);
    return TTRUE;
}

TBOOL ANickToonsWorldState::OnAllPlayersDead(TInputDevice *a_pDevice)
{
    if (m_bStateFlags & 1) {
        TINT bUnk = 1;
        if (APlayerManager::ms_pSingleton == TNULL)
            bUnk = 0;
        if (bUnk == 1)
            APlayerManager::ms_pSingleton->ReleaseAllButtons();
        AGameStateController::ms_pSingleton->GetCurrentState()->HideMessage();
        AInGameMainMenuState *pMenu = new AInGameMainMenuState(2);
        pMenu->SetInputEvent(a_pDevice);
        AGameStateController::ms_pSingleton->PushState(pMenu);
    }
    return TTRUE;
}

TBOOL ANickToonsWorldState::OnEscortFailed(TInputDevice *a_pDevice)
{
    if (m_bStateFlags & 1) {
        TINT bUnk = 1;
        if (APlayerManager::ms_pSingleton == TNULL)
            bUnk = 0;
        if (bUnk == 1)
            APlayerManager::ms_pSingleton->ReleaseAllButtons();
        AGameStateController::ms_pSingleton->GetCurrentState()->HideMessage();
        AInGameMainMenuState *pMenu = new AInGameMainMenuState(4);
        pMenu->SetInputEvent(a_pDevice);
        AGameStateController::ms_pSingleton->PushState(pMenu);
    }
    return TTRUE;
}

TBOOL ANickToonsWorldState::OnOutOfLives(TInputDevice *a_pDevice)
{
    if (m_bStateFlags & 1) {
        TINT bUnk = 1;
        if (APlayerManager::ms_pSingleton == TNULL)
            bUnk = 0;
        if (bUnk == 1)
            APlayerManager::ms_pSingleton->ReleaseAllButtons();
        AGameStateController::ms_pSingleton->GetCurrentState()->HideMessage();
        AInGameMainMenuState *pMenu = new AInGameMainMenuState(3);
        pMenu->SetInputEvent(a_pDevice);
        AGameStateController::ms_pSingleton->PushState(pMenu);
    }
    return TTRUE;
}

void AWorldStateView::StartPlayerHudFades(TINT a_iPlayer)
{
    if (a_iPlayer == 5) {
        for (TUINT i = 0; i <= 3; ++i) {
            APlayerEntity *pPlayer = APlayerManager::ms_pSingleton->GetPlayer(i);
            if (pPlayer != TNULL) {
                ACharacterHudElement *pUnk = (ACharacterHudElement *)pPlayer->m_iHudElement;
                if (pUnk != TNULL) {
                    pUnk->StartFades();
                    pUnk->StartFades();
                }
            }
        }
    } else {
        APlayerEntity *pPlayer = APlayerManager::ms_pSingleton->GetPlayer(a_iPlayer);
        if (pPlayer != TNULL) {
            ACharacterHudElement *pUnk = (ACharacterHudElement *)pPlayer->m_iHudElement;
            if (pUnk != TNULL) {
                pUnk->StartFades();
                pUnk->StartFades();
            }
        }
    }
    if (m_pLivesHud != TNULL)
        ((ALivesHudElement *)m_pLivesHud)->StartFades();
    if (m_pScrew != TNULL)
        ((AScrewHudElement *)m_pScrew)->StartFades();
}

void AWorldStateView::ShowHUD()
{
    TUINT i = 0;
    TUINT j = 0;
    for (; i <= 3; ++i) {
        APlayerEntity *pPlayer = APlayerManager::ms_pSingleton->GetPlayer(i);
        if (pPlayer != TNULL && (void *)pPlayer->m_iHudElement != TNULL)
            ((ACharacterHudElement *)pPlayer->m_iHudElement)->SetFadesRunning(1);
    }
    if (m_pLivesHud != TNULL)
        ((ALivesHudElement *)m_pLivesHud)->SetFadesRunning(1);
    if (m_pScrew != TNULL)
        ((AScrewHudElement *)m_pScrew)->SetFadesRunning(1);
}

void ANickToonsWorldState::FadeOutHUD()
{
    for (TUINT i = 0; i <= 3; ++i) {
        APlayerEntity *pPlayer = APlayerManager::ms_pSingleton->GetPlayer(i);
        if (pPlayer != TNULL && (void *)pPlayer->m_iHudElement != TNULL)
            ((ACharacterHudElement *)pPlayer->m_iHudElement)->SetTargetAlphas(AHudData::ms_pSingleton->m_pBars->m_fWeaponAlpha);
    }
    if (m_pLivesHud != TNULL)
        ((ALivesHudElement *)m_pLivesHud)->SetTargetAlphas(AHudData::ms_pSingleton->m_pBars->m_fLivesAlpha);
    if (m_pScrew != TNULL) {
        ((AScrewHudElement *)m_pScrew)->SetTargetAlphas(AHudData::ms_pSingleton->m_pBars->m_fScrewAlpha);
        ((AScrewHudElement *)m_pScrew)->SetAlphaSpeeds(AHudData::ms_pSingleton->m_pBars->m_fScrewFadeSpeed);
        ((AScrewHudElement *)m_pScrew)->SetAlphaDelays(AHudData::ms_pSingleton->m_pBars->m_fScrewFadeDelay);
    }
}

// The original has two unread constants here, 1.0f and -1.0f (a stripped
// function's).
static TSTRIPPED TFLOAT ANickToonsWorldState_Stripped(TBOOL a_bFlag) { return a_bFlag ? 1.0f : -1.0f; }

void ANickToonsWorldState::UpdateFadeToBlack(TFLOAT a_fDeltaTime)
{
    TFLOAT fValue = m_fFade + a_fDeltaTime * 5.0f;
    m_fFade = fValue;
    if (fValue >= 1.0f) {
        m_iFadeMode = 0;
        return;
    }
    AGameState::SetColour(1, (TINT)(fValue * 255.0f));
}

void ANickToonsWorldState::UpdateFadeFromBlack(TFLOAT a_fDeltaTime)
{
    TFLOAT fValue = m_fFade - a_fDeltaTime;
    m_fFade = fValue;
    if (fValue <= 0.0f) {
        m_iFadeMode = 0;
        AGameStateController::ms_pSingleton->GetCurrentState()->SetColourIndex(0);
        return;
    }
    AGameState::SetColour(1, (TINT)(fValue * 255.0f));
}

TBOOL ANickToonsWorldState::EndLevelCommand(TINT a_iUnused)
{
    if (AWorldStateView::ms_pSingleton->m_pLevelWorld->m_uiLevel == 0xC)
        AWorldStateView::ms_pSingleton->m_fEndDelay = 0.001f;
    else
        AWorldStateView::ms_pSingleton->FinishLevel(1);
    return TTRUE;
}

void ANickToonsWorldState::CreateLivesHUD()
{
    AHudBarData *pUnk = AHudData::ms_pSingleton->m_pBars;
    TVector2 vPosition(pUnk->m_fLivesHudX, pUnk->m_fLivesHudY);
    m_pLivesHud = new ALivesHudElement(vPosition, pUnk->m_fLivesHudWidth, pUnk->m_fLivesHudHeight);
    AHudElementManager::ms_pSingleton->AddMessageBox((AHudElement *)m_pLivesHud);
}

void ANickToonsWorldState::CreateScrewHUD()
{
    TMalloc(0x48, TNULL, TNULL, -1);
    m_pScrew = (AHudElement *)ConstructScrewHud();
    AHudElementManager::ms_pSingleton->AddMessageBox((AHudElement *)m_pScrew);
}

void ANickToonsWorldState::StartOpeningSequence()
{
    if (g_oTheApp.m_iScripted != 0)
        return;
    ASSeqState *pState = TNULL;
    switch ((TINT)m_pLevelWorld->m_uiLevel) {
    case 0: pState = new ASSeqState(TString8("L1_CS1"), 0); break;
    case 1: pState = new ASSeqState(TString8("L2_CS1"), 0); break;
    case 2: {
        pState = new ASSeqState(TString8("L3_CS1"), 0);
        ALevelPieceManager::ms_pSingleton->m_iPaused = 0;
        break;
    }
    case 3: pState = new ASSeqState(TString8("L4_CS1"), 0); break;
    case 11: pState = new ASSeqState(TString8("L12_CS1A"), 0); break;
    case 12: pState = new ASSeqState(TString8("L14_CS1"), 0); break;
    case 8: pState = new ASSeqState(TString8("L9_CS1"), 0); break;
    case 9: pState = new ASSeqState(TString8("L10_CS1"), 0); break;
    case 10: pState = new ASSeqState(TString8("L11_CS1"), 0); break;
    case 5: pState = new ASSeqState(TString8("L6_CS_TXT1"), 0); break;
    case 6: pState = new ASSeqState(TString8("L7_CS1"), 0); break;
    case 7: pState = new ASSeqState(TString8("L8_CS1"), 0); break;
    }
    if (pState != TNULL)
        AGameStateController::ms_pSingleton->PushState(pState);
}

void ANickToonsWorldState::TriggerEntitiesNamed(const TCHAR *a_szName)
{
    T2SList<ANTWorldEntity>::Iterator it;
    T2SList<ANTWorldEntity>::Iterator end;
    it = ANTEntityManager::ms_pSingleton->m_oEntities.Begin();
    end = ANTEntityManager::ms_pSingleton->m_oEntities.End();
    TINT iLength = TStringManager::String8Length(a_szName);
    for (; it != end; it++) {
        ANTWorldEntity *pEntity = it;
        TINT iResult;
        {
            TPString8 strName = pEntity->m_strEntityName;
            iResult = TStringManager::String8CompareNoCase(a_szName, strName.GetString(), iLength);
        }
        if (iResult == 0) {
            pEntity->SetVisible(0);
            pEntity->SetInHash(0);
        }
    }
}

void ANickToonsWorldState::TriggerRoomEntities()
{
    TINT iValue = ALevelWorldView::ms_pSingleton->m_iLevel;
    switch (iValue) {
    case 16: TriggerEntitiesNamed("NTroom_1"); break;
    case 17: TriggerEntitiesNamed("NTroom_2"); break;
    }
}

void ANickToonsWorldState::HideMessage()
{
    T2GUIRectangle *pUnk = &m_oUnkB4;
    pUnk->m_uiFlags &= ~1U;
    AGameState::HideMessage();
}

void AWorldStateView::FinishLevel(TINT a_iValue)
{
    m_iShowWeaponUpgrades = a_iValue;
    m_iLevelCompleted = 1;
}

void ANickToonsWorldState::AssignFirstDevice()
{
    APlayerManager *pPlayers = APlayerManager::ms_pSingleton;
    if (pPlayers->IsAnyControlled() == 0 && g_pMenuInputDevice != 0)
        pPlayers->AssignDevice((TInputDevice *)g_pMenuInputDevice);
}

inline TBOOL ANickToonsWorldState::CheckForControllerRemoval() { return TTRUE; }
inline TINT ANickToonsWorldState::PauseOnControllerReinserted() { return 1; }

// The original's last constant is the int-to-float double of a stripped
// function.
static TSTRIPPED TFLOAT ANickToonsWorldState_StrippedToFloat(TINT a_iValue) { return (TFLOAT)a_iValue; }
