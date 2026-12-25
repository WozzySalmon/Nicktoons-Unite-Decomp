// Unit 0x7F23D16C-0x7F23EF68 (was game/ASSeqState.cpp): ASSeqState
// (include/game/ASSeqState.h), the state that plays a scripted sequence.

#include <new>
#include "toshi/TVector2.h"
// Nothing here uses them, but the original's .rodata has these strings
// after "bad_alloc".
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"

#include "game/ASSeqState.h"
#include "game/AApplication.h"
#include "game/ASBL1SandyEscortState.h"
#include "game/AGoddardSaveState.h"
#include "game/ASSeqFade.h"
#include "game/AFreeCamera.h"
#include "game/AVibrationManager.h"
#include "game/ANickToonsWorldState.h"
#include "game/ACameraController.h"
#include "game/ANTEntityManager.h"
#include "game/AEnemyManager.h"
#include "game/AProjectileManager.h"
#include "game/ALevelPieceManager.h"
#include "game/APlayerManager.h"
#include "game/AEffectManagers.h"
#include "game/ASSeqController.h"
#include "game/AMusicManager.h"
#include "toshi/TMemory.h"
#include "toshi/TPString8.h"
#include "toshi/TStringManager.h"
#include "game/T2GUITextureSectionManager.h"

TDEFINE_CLASS_NORUNTIME(ASSeqState, ANTGameState, 0x10000, 1);

template <> ASSeqState *TSingleton<ASSeqState>::ms_pSingleton = TNULL;

ASSeqState::ASSeqState(const TString8 &a_rName, TINT a_iClearsEnemies)
    : m_strSequence(a_rName.m_pBuffer, TNULL), m_oLetterBox(0.5625f, 0.5f), m_iJustInserted(0), m_pSequence(TNULL),
      m_iSequenceMode(0), m_iClearsEnemies(a_iClearsEnemies), m_iStarted(0), m_iTextShown(0), m_iTextStays(0), m_fSkipDelay(0.0f),
      m_iSavedHudFlags(0), m_iWaitingForMusic(1), m_fMusicWaitTime(0.0f)
{
    APlayerManager::ms_pSingleton->RespawnDead();
    m_pRightIcons = TNULL;
    m_pLeftIcons = TNULL;
    for (TINT i = 0; i < 4; i++) {
        m_aiPictureShown[i] = 0;
        m_aPictures[i].SetFlag(1, TFALSE);
        m_aiTextureLibraries[i] = 0;
    }
}

ASSeqState::~ASSeqState()
{
    SetVibrationDisabled(0);
    if (m_pPrompt) {
        m_pPrompt->RemoveFromParent();
        if (m_pPrompt)
            delete m_pPrompt;
    }
    TBOOL bChanged = TFALSE;
    for (TINT i = 0; i < 4; i++) {
        if (m_aiTextureLibraries[i]) {
            ATextureLibraryManager::ms_pSingleton->UnloadLibrary(m_aiTextureLibraries[i]);
            m_aiTextureLibraries[i] = 0;
            bChanged = TTRUE;
        }
    }
    if (bChanged)
        T2GUITextureSectionManager::UpdateMaterials();
}

TBOOL ASSeqState::ProcessInput(const TInputInterface::InputEvent *a_pInputEvent)
{
    return AGameState::ProcessInput(a_pInputEvent);
}

void ASSeqState::ClearTextSlots()
{
    if (m_iTextShown) {
        m_iTextShown = 0;
        m_pPrompt->SetFlag(1, TFALSE);
        m_pRightIcons = TNULL;
        m_pLeftIcons = TNULL;
        for (TINT i = 0; i < 4; i++) {
            m_aiPictureShown[i] = 0;
            m_aPictures[i].RemoveFromParent();
            m_aPictures[i].SetFlag(1, TFALSE);
            m_aPictures[i].m_oTransform.SetIdentity();
            if (m_aiTextureLibraries[i]) {
                ATextureLibraryManager::ms_pSingleton->UnloadLibrary(m_aiTextureLibraries[i]);
                m_aiTextureLibraries[i] = 0;
            }
        }
        m_oCrossHair.SetFlag(1, TFALSE);
        m_oCrossHair.m_oTransform.SetIdentity();
        T2GUITextureSectionManager::UpdateMaterials();
    }
}

TBOOL ASSeqState::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    if ((a_iCommand == 7 || a_iCommand == 0xA) && m_fSkipDelay <= 0.0f) {
        if (m_iSequenceMode == 1)
            ClearTextSlots();
        m_fSkipDelay = 0.75f;
        return TTRUE;
    }
    return TFALSE;
}

void ASSeqState::OnInsertion()
{
    SetVibrationDisabled(1);
    ANickToonsWorldState::ms_pSingleton->HideMessage();
    m_iSavedHudFlags = m_HUDParams.m_uiFlags;
    TFLOAT fWidth, fHeight;
    T2GUIElement *pRoot = AGUISystem::ms_pSingleton->m_pRootElement;
    pRoot->GetDimensions(fWidth, fHeight);
    m_oTimer.SetAttachment(7, 7);
    m_oTimer.SetOwnDimensions(fWidth, fHeight * 0.125f);
    if (g_oTheApp.m_iPR)
        m_oTimer.SetOwnDimensions(fWidth, fHeight * 0.1f);
    m_oTimer.CreateText(fWidth * 0.9f);
    pRoot->AddChildTail(&m_oTimer);

    ASSeqController *pController = ASSeqController::ms_pSingleton;
    m_pSequence = pController->StartScript(m_strSequence.m_pBuffer);
    if (m_pSequence && m_iClearsEnemies)
        m_pSequence->m_bEndsLevel = m_iClearsEnemies;

    m_fSavedFOV = ACameraController::ms_pSingleton->m_pCamera->m_oMatrix.m_fFOV;
    m_pInputMap = AInputMapManager::ms_pSingleton->FindMap(g_strDialogInputMap);
    m_fPlayTime = 0.0f;
    AEnemyManager::ms_pSingleton->SetAllFrozen(1);
    m_iJustInserted = 1;
    AMusicManager::ms_pSingleton->SetPausedOverTime(1, 1.0f);
    AGameState::OnInsertion();

    m_pPrompt = new AGUIMessagePrompt;
    AGUISystem::ms_pSingleton->m_pRootElement->AddChildTail(m_pPrompt);
    m_pPrompt->m_uiFlags &= ~1u;
    m_pPrompt->GetTransform().SetTranslation(0.0f, 64.0f);
    APlayerManager::ms_pSingleton->m_oColourMarkers.ShowAll(0);

    TPString8 sName = TPString8::Create(TStringPools::GetTPString8Pool(), "Godray");
    ANTWorldEntity *pEntity = ANTEntityManager::ms_pSingleton->FindEntity(sName);
    if (pEntity)
        pEntity->SetVisible(0);
    sName = TPString8::Create(TStringPools::GetTPString8Pool(), "NPC Sandy");
    pEntity = ANTEntityManager::ms_pSingleton->FindEntity(sName);
    if (pEntity)
        pEntity->SetVisible(0);
    sName = TPString8::Create(TStringPools::GetTPString8Pool(), "NToons Entity Instance31");
    pEntity = ANTEntityManager::ms_pSingleton->FindEntity(sName);
    if (pEntity)
        pEntity->SetVisible(0);
    if (!g_oTheApp.m_iPR)
        pController->m_pFade->Reset(TTRUE);
}

void ASSeqState::OnRemoval()
{
    if (m_strSequence.CompareNoCase("L1_CS1", -1) == 0) {
        SetColourIndex(1);
        SetColour(1, 0xFF);
        ANickToonsWorldState::ms_pSingleton->SetColourIndex(1);
        SetColour(1, 0xFF);
    }
    m_HUDParams.SetFlags(m_iSavedHudFlags);

    TPString8 sName = TPString8::Create(TStringPools::GetTPString8Pool(), "Godray");
    ANTWorldEntity *pEntity = ANTEntityManager::ms_pSingleton->FindEntity(sName);
    if (pEntity)
        pEntity->SetVisible(1);
    sName = TPString8::Create(TStringPools::GetTPString8Pool(), "NPC Sandy");
    pEntity = ANTEntityManager::ms_pSingleton->FindEntity(sName);
    if (pEntity)
        pEntity->SetVisible(1);
    sName = TPString8::Create(TStringPools::GetTPString8Pool(), "NToons Entity Instance31");
    pEntity = ANTEntityManager::ms_pSingleton->FindEntity(sName);
    if (pEntity)
        pEntity->SetVisible(1);

    APlayerManager::ms_pSingleton->m_oColourMarkers.ShowAll(1);
    AHudTimer *pOverlay = &m_oTimer;
    pOverlay->Detach();
    pOverlay->m_pParent = TNULL;
    AEnemyManager::ms_pSingleton->SetAllFrozen(0);
    ACameraController::ms_pSingleton->m_pCamera->m_oMatrix.m_fFOV = m_fSavedFOV;
    AHudElementManager::ms_pSingleton->RemoveMessageBox(&m_oLetterBox);
    AMusicManager::ms_pSingleton->SetPausedOverTime(0, 1.0f);
    SetVibrationDisabled(0);
    AGameState::OnRemoval();
}

void ASSeqState::OnActivate()
{
    AGameState::OnActivate();
    m_HUDParams.SetFlags(0x20);
    AGUISystem::ms_pSingleton->m_uiVisibleMask = 8;
    SetVibrationDisabled(1);
}

void ASSeqState::OnDeactivate()
{
    SetVibrationDisabled(0);
    AGameState::OnDeactivate();
}

TBOOL ASSeqState::OnUpdate(TFLOAT a_fDeltaTime)
{
    APlayerManager::ms_pSingleton->m_oColourMarkers.ShowAll(0);
    if (m_fSkipDelay > 0.0f)
        m_fSkipDelay -= a_fDeltaTime;
    if (m_iClearsEnemies && !m_iStarted) {
        m_iStarted = 1;
        AEnemyManager::ms_pSingleton->RemoveAllOfType(0);
        AEnemyManager::ms_pSingleton->RemoveAllOfType(1);
        AEnemyManager::ms_pSingleton->RemoveAllOfType(2);
        AEnemyManager::ms_pSingleton->RemoveAllOfType(3);
        AEnemyManager::ms_pSingleton->RemoveAllOfType(4);
        AEnemyManager::ms_pSingleton->RemoveAllOfType(5);
        AEnemyManager::ms_pSingleton->RemoveAllOfType(6);
        AEnemyManager::ms_pSingleton->RemoveAllOfType(7);
        AEnemyManager::ms_pSingleton->RemoveAllOfType(8);
        AEnemyManager::ms_pSingleton->RemoveAllOfType(9);
        AEnemyManager::ms_pSingleton->RemoveAllOfType(10);
        AEnemyManager::ms_pSingleton->RemoveAllOfType(11);
        AEnemyManager::ms_pSingleton->RemoveAllOfType(12);
        AEnemyManager::ms_pSingleton->RemoveAllOfType(13);
        AEnemyManager::ms_pSingleton->RemoveAllOfType(14);
        AEnemyManager::ms_pSingleton->RemoveAllOfType(15);
        AEnemyManager::ms_pSingleton->RemoveAllOfType(16);
        AEnemyManager::ms_pSingleton->RemoveAllOfType(19);
        AEnemyManager::ms_pSingleton->RemoveAllOfType(21);
        AEnemyManager::ms_pSingleton->RemoveAllOfType(23);
    }
    if (!m_pSequence) {
        RemoveSelf();
        return TTRUE;
    }
    if (AAssetStreaming::ms_pSingleton->HasJobs()) {
        m_iWaitingForMusic = 1;
        return TFALSE;
    }
    AMusicManager *pMusic = AMusicManager::ms_pSingleton;
    if (AMusicManager::IsSingletonCreated() == TTRUE && m_iWaitingForMusic == 1 && pMusic->IsPaused() == 0) {
        m_iWaitingForMusic = 0;
        pMusic->SetPausedOverTime(1, 1.0f);
    }
    if (m_iJustInserted == 1) {
        ASSeqFade *pFade = ASSeqController::ms_pSingleton->m_pFade;
        TBOOL bFadingIn = !pFade->IsOver() && pFade->m_bFadingIn == TTRUE;
        if (bFadingIn == TTRUE || g_oTheApp.m_iPR) {
            const TCHAR *szName = m_strSequence.m_pBuffer;
            if (m_strSequence.CompareNoCase("L1_CS1", -1) == 0) {
                ANickToonsWorldState::ms_pSingleton->SetColourIndex(1);
                SetColour(1, 0xFF);
            }
            if (m_strSequence.CompareNoCase("L1_CS_TXT1", -1) == 0) {
                ANickToonsWorldState::ms_pSingleton->SetColourIndex(0);
                SetColour(1, 0);
            }
            m_iJustInserted = 0;
            m_HUDParams.SetFlags(0x20);
            AHudElementManager::ms_pSingleton->AddMessageBox(&m_oLetterBox);
        }
    }
    ANTEntityManager::ms_pSingleton->Update(a_fDeltaTime);
    AProjectileManager::ms_pSingleton->Update(a_fDeltaTime);
    AEffectManagers::ms_pSingleton->UpdateManagers(a_fDeltaTime);
    ASSeqController::ms_pSingleton->Update(a_fDeltaTime);
    ACameraController::ms_pSingleton->Tick(a_fDeltaTime);
    ALevelPieceManager::ms_pSingleton->Update(ACameraManager::ms_pSingleton->GetCurrentCamera());

    if (m_pSequence->m_bPlaying == 0) {
        RemoveSelf();
        return TTRUE;
    }
    if (ASSeqController::ms_pSingleton->m_pFade->IsFadedOut() && !IsMessageShown())
        m_fMusicWaitTime += a_fDeltaTime;
    else
        m_fMusicWaitTime = 0.0f;
    if (m_fMusicWaitTime > 5.0f)
        m_pSequence->Stop(m_iClearsEnemies);
    m_fPlayTime += a_fDeltaTime;
    m_oTimer.UpdateTime(a_fDeltaTime);
    return AGameState::OnUpdate(a_fDeltaTime);
}

void ASSeqState::ShowMessage(const TWCHAR *a_wszText, TFLOAT a_fTime, TINT a_iPriority)
{
    TINT iMode = m_iSequenceMode;
    if (iMode == 0) {
        m_oTimer.ShowText(0, a_fTime, a_wszText);
    } else if (iMode == 1) {
        m_pPrompt->SetMessage(a_wszText, 1);
        m_pPrompt->SetPromptEnabled(0);
        m_pPrompt->Show();
        m_fMessageTime = a_fTime;
        // 500 seconds means "until hidden": HideMessage then clears the slots.
        m_iTextStays = (a_fTime == 500.0f);
    }
}

void ASSeqState::HideMessage()
{
    if (m_iSequenceMode == 0) {
        m_oTimer.ResetTime();
    } else if (m_iSequenceMode == 1) {
        if (m_iTextStays == 1) {
            m_iTextShown = 0;
            m_pPrompt->SetFlag(1, TFALSE);
            m_pRightIcons = TNULL;
            m_pLeftIcons = TNULL;
            for (TINT i = 0; i < 4; i++) {
                m_aiPictureShown[i] = 0;
                m_aPictures[i].RemoveFromParent();
                m_aPictures[i].SetFlag(1, TFALSE);
                m_aPictures[i].GetTransform().SetIdentity();
                if (m_aiTextureLibraries[i]) {
                    ATextureLibraryManager::ms_pSingleton->UnloadLibrary(m_aiTextureLibraries[i]);
                    m_aiTextureLibraries[i] = 0;
                }
            }
            m_oCrossHair.SetFlag(1, TFALSE);
            m_oCrossHair.m_oTransform.SetIdentity();
            T2GUITextureSectionManager::UpdateMaterials();
        } else if (m_pPrompt->IsVisible()) {
            m_iTextShown = 1;
            m_pPrompt->SetPromptEnabled(1);
        }
    }
}

TBOOL ASSeqState::IsMessageShown()
{
    if (m_iSequenceMode == 0)
        return m_oTimer.m_fDuration > 0.0f;
    if (m_iSequenceMode == 1)
        return m_pPrompt->IsVisible();
    return TFALSE;
}

void ASSeqState::SetMode(TINT a_iMode)
{
    m_iSequenceMode = a_iMode;
}

void ASSeqState::AddCharacter(TINT a_iCharacter, TINT a_iUnk)
{
    const TFLOAT fIconOffset = 25.0f;
    T2GUIRectangle *pIcon = TNULL;
    TINT iSlot;
    for (iSlot = 0; iSlot < 4; iSlot++) {
        if (m_aiPictureShown[iSlot] == 0) {
            m_aiPictureShown[iSlot] = 1;
            pIcon = &m_aPictures[iSlot];
            break;
        }
    }
    if (GetPortraitFile(a_iCharacter)) {
        m_aiTextureLibraries[iSlot] = ATextureLibraryManager::ms_pSingleton->LoadLibrary(GetPortraitFile(a_iCharacter));
        T2GUITextureSectionManager::UpdateMaterials();
    }
    T2GUITextureSection *pEntry = GetPortrait(a_iCharacter);
    pIcon->Create((TFLOAT)(TINT)(pEntry->m_iRight - pEntry->m_iLeft),
                (TFLOAT)(TINT)(pEntry->m_iBottom - pEntry->m_iTop));
    // As in AInGameCharacterScreen::ShowCharacterMessage: the material is read first and each
    // UV pair is copied with TVector2's array constructor (a load and a
    // store per float).
    if (a_iUnk == 0) {
        T2GUIMaterial *pMaterial = pEntry->GetMaterial();
        TVector2 vUV0(&pEntry->m_fU0);
        TVector2 vUV1(&pEntry->m_fU1);
        TVector2 vUV2(&pEntry->m_fU2);
        TVector2 vUV3(&pEntry->m_fU3);
        pIcon->SetTextureAndUVs(pMaterial, &vUV0.x, &vUV1.x, &vUV2.x, &vUV3.x);
        if (m_pLeftIcons == TNULL) {
            pIcon->m_iAnchor = a_iUnk;
            pIcon->m_iPivot = 6;
            m_pPrompt->m_pContent->AddChildTail(pIcon);
            pIcon->m_uiVisibilityMask = 9;
        } else {
            pIcon->m_iAnchor = 5;
            pIcon->m_iPivot = 3;
            pIcon->GetTransform().SetTranslation(-25.0f, 0.0f);
            m_pLeftIcons->AddChildTail(pIcon);
        }
        m_pLeftIcons = pIcon;
    } else {
        T2GUIMaterial *pMaterial = pEntry->GetMaterial();
        TVector2 vUV0(&pEntry->m_fU1);
        TVector2 vUV1(&pEntry->m_fU0);
        TVector2 vUV2(&pEntry->m_fU3);
        TVector2 vUV3(&pEntry->m_fU2);
        pIcon->SetTextureAndUVs(pMaterial, &vUV0.x, &vUV1.x, &vUV2.x, &vUV3.x);
        if (m_pRightIcons == TNULL) {
            pIcon->m_iAnchor = 2;
            pIcon->m_iPivot = 8;
            m_pPrompt->m_pContent->AddChildTail(pIcon);
            pIcon->m_uiVisibilityMask = 9;
        } else {
            pIcon->m_iAnchor = 3;
            pIcon->m_iPivot = 5;
            pIcon->GetTransform().SetTranslation(fIconOffset, 0.0f);
            m_pRightIcons->AddChildTail(pIcon);
        }
        m_pRightIcons = pIcon;
    }
    pIcon->m_uiFlags |= 1u;
    if ((TUINT)(a_iCharacter - 5) <= 3U) {
        pEntry = T2GUITextureSectionManager::GetTextureSection("JimmyHair");
        m_oCrossHair.Create((TFLOAT)(TINT)(pEntry->m_iRight - pEntry->m_iLeft),
                    (TFLOAT)(TINT)(pEntry->m_iBottom - pEntry->m_iTop));
        if (a_iUnk == 0) {
            T2GUIMaterial *pMaterial = pEntry->GetMaterial();
            TVector2 vUV0(&pEntry->m_fU0);
            TVector2 vUV1(&pEntry->m_fU1);
            TVector2 vUV2(&pEntry->m_fU2);
            TVector2 vUV3(&pEntry->m_fU3);
            m_oCrossHair.SetTextureAndUVs(pMaterial, &vUV0.x, &vUV1.x, &vUV2.x, &vUV3.x);
        } else {
            T2GUIMaterial *pMaterial = pEntry->GetMaterial();
            TVector2 vUV0(&pEntry->m_fU1);
            TVector2 vUV1(&pEntry->m_fU0);
            TVector2 vUV2(&pEntry->m_fU3);
            TVector2 vUV3(&pEntry->m_fU2);
            m_oCrossHair.SetTextureAndUVs(pMaterial, &vUV0.x, &vUV1.x, &vUV2.x, &vUV3.x);
        }
        T2GUIRectangle *pHair = &m_oCrossHair;
        pHair->m_iAnchor = 1;
        pHair->m_iPivot = 7;
        pHair->m_uiFlags |= 1u;
        if (a_iUnk == 0)
            pHair->GetTransform().SetTranslation(9.0f, 1.0f);
        else
            pHair->GetTransform().SetTranslation(-9.0f, 1.0f);
        pIcon->AddChildTail(pHair);
    }
}

T2GUITextureSection *ASSeqState::GetPortrait(TINT a_iCharacter)
{
    switch (a_iCharacter) {
    case 1: return T2GUITextureSectionManager::GetTextureSection("BobHappy");
    case 2: return T2GUITextureSectionManager::GetTextureSection("BobSad");
    case 3: return T2GUITextureSectionManager::GetTextureSection("BobAngry");
    case 4: return T2GUITextureSectionManager::GetTextureSection("BobNormal");
    case 5: return T2GUITextureSectionManager::GetTextureSection("JimmyHappy");
    case 6: return T2GUITextureSectionManager::GetTextureSection("JimmySad");
    case 7: return T2GUITextureSectionManager::GetTextureSection("JimmyAngry");
    case 8: return T2GUITextureSectionManager::GetTextureSection("JimmyNormal");
    case 9: return T2GUITextureSectionManager::GetTextureSection("TimmyHappy");
    case 10: return T2GUITextureSectionManager::GetTextureSection("TimmySad");
    case 11: return T2GUITextureSectionManager::GetTextureSection("TimmyAngry");
    case 12: return T2GUITextureSectionManager::GetTextureSection("TimmyNormal");
    case 13: return T2GUITextureSectionManager::GetTextureSection("DannyHappy");
    case 14: return T2GUITextureSectionManager::GetTextureSection("DannySad");
    case 15: return T2GUITextureSectionManager::GetTextureSection("DannyAngry");
    case 16: return T2GUITextureSectionManager::GetTextureSection("DannyNormal");
    case 17: return T2GUITextureSectionManager::GetTextureSection("CosmoSS");
    case 18: return T2GUITextureSectionManager::GetTextureSection("WandaSS");
    case 19: return T2GUITextureSectionManager::GetTextureSection("CalamitousSS");
    case 20: return T2GUITextureSectionManager::GetTextureSection("VladSS");
    case 21: return T2GUITextureSectionManager::GetTextureSection("PlanktonSS");
    case 22: return T2GUITextureSectionManager::GetTextureSection("CrockerSS");
    case 23: return T2GUITextureSectionManager::GetTextureSection("SandySS");
    case 25: return T2GUITextureSectionManager::GetTextureSection("KrabsSS");
    case 26: return T2GUITextureSectionManager::GetTextureSection("JorgenSS");
    case 28: return T2GUITextureSectionManager::GetTextureSection("SamSS");
    case 29: return T2GUITextureSectionManager::GetTextureSection("TuckerSS");
    case 30: return T2GUITextureSectionManager::GetTextureSection("BoxGhostSS");
    case 31: return T2GUITextureSectionManager::GetTextureSection("WalkerSS");
    case 32: return T2GUITextureSectionManager::GetTextureSection("DutchmanSS");
    case 33: return T2GUITextureSectionManager::GetTextureSection("PatrickSS");
    case 34: return T2GUITextureSectionManager::GetTextureSection("GoddardSS");
    default: return TNULL;
    }
}

const TCHAR *ASSeqState::GetPortraitFile(TINT a_iCharacter)
{
    switch (a_iCharacter) {
    case 1: return "data/matlibs/gui_BobHappySS.ttl";
    case 2: return "data/matlibs/gui_BobWorriedSS.ttl";
    case 3: return "data/matlibs/gui_BobAngrySS.ttl";
    case 4: return "data/matlibs/gui_BobNormalSS.ttl";
    case 5: return "data/matlibs/gui_JimmyHappySS.ttl";
    case 6: return "data/matlibs/gui_JimmyWorriedSS.ttl";
    case 7: return "data/matlibs/gui_JimmyAngrySS.ttl";
    case 8: return "data/matlibs/gui_JimmyNormalSS.ttl";
    case 9: return "data/matlibs/gui_TimmyHappySS.ttl";
    case 10: return "data/matlibs/gui_TimmyWorriedSS.ttl";
    case 11: return "data/matlibs/gui_TimmyAngrySS.ttl";
    case 12: return "data/matlibs/gui_TimmyNormalSS.ttl";
    case 13: return "data/matlibs/gui_DannyHappySS.ttl";
    case 14: return "data/matlibs/gui_DannyWorriedSS.ttl";
    case 15: return "data/matlibs/gui_DannyAngrySS.ttl";
    case 16: return "data/matlibs/gui_DannyNormalSS.ttl";
    case 18: return "data/matlibs/gui_WandaSS.ttl";
    case 19: return "data/matlibs/gui_CalamitousSS.ttl";
    case 20: return "data/matlibs/gui_VladSS.ttl";
    case 21: return "data/matlibs/gui_PlanktonSS.ttl";
    case 22: return "data/matlibs/gui_CrockerSS.ttl";
    case 25: return "data/matlibs/gui_KrabsSS.ttl";
    case 31: return "data/matlibs/gui_WalkerSS.ttl";
    default: return TNULL;
    }
}

void ASSeqState::SetVibrationDisabled(TINT a_iValue)
{
    if (AVibrationManager::IsSingletonCreated() == TTRUE)
        AVibrationManager::ms_pSingleton->m_iDisabled = a_iValue;
}

TBOOL ASSeqState::OnDeviceRemoved(void *a_pDevice)
{
    return TTRUE;
}
