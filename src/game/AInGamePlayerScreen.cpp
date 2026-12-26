// Unit 0x7F1CD46C-0x7F1CDE44: the menu screen AInGamePlayerScreen.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/PPropertyReader.h"
#include "game/AGUIMenu.h"
#include "game/AInGameOptionsScreen.h"
#include "game/AInGameMessageScreen.h"
#include "game/AMusicManager.h"
#include "game/ALivesManager.h"
#include "game/AGUIFadingText.h"
#include "game/ANickToonsWorldState.h"
#include "game/ATextFormat.h"
#include "game/ALocaleString.h"

// --- AInGamePlayerScreen ---

AInGamePlayerScreen::AInGamePlayerScreen(AInGameMainMenuState *a_pState, TINT a_iFlag)
    : AInGameMenuScreen(a_pState, 0), m_iPlayerState(0), m_pMessage(TNULL), m_fStateTime(0.0f),
      m_iMode(a_iFlag)
{
    m_iPlayer = 5;
    m_iSavedHudFlags = 0;
    m_iChoice = 2;
    m_pSelf = this;
    if (ANickToonsWorldState::IsSingletonCreated() == TTRUE)
        m_iPlayer = ANickToonsWorldState::ms_pSingleton->m_iUnk124;
}

AInGamePlayerScreen::~AInGamePlayerScreen()
{
    T2GUIElement *pElement = m_pMessage;
    if (pElement) {
        pElement->RemoveFromParent();
        delete m_pMessage;
        m_pMessage = TNULL;
    }
}

void AInGamePlayerScreen::Open()
{
    AHudMenuData *pColours = AHudData::ms_pSingleton->m_pMenu;
    TINT iSound = -1;
    AMusicManager::ms_pSingleton->FadeOut(1.0f);

    const TWCHAR *wszName = (const TWCHAR *)L"";
    switch (m_iPlayer) {
    case 0:
        wszName = T2Locale::ms_pSingleton->GetString(ALocaleString::Name_Jimmy);
        iSound = 0x24;
        break;
    case 1:
        wszName = T2Locale::ms_pSingleton->GetString(ALocaleString::Name_Timmy);
        iSound = 0x27;
        break;
    case 2:
        wszName = T2Locale::ms_pSingleton->GetString(ALocaleString::Name_Bob);
        iSound = 0x26;
        break;
    case 3:
        wszName = T2Locale::ms_pSingleton->GetString(ALocaleString::Name_Danny);
        iSound = 0x23;
        break;
    }
    FormatTags(m_wszPlayerName, 0x40, ALocaleString::MENU_PLAYER_CANT_CONTINUE, PPropertyValue((TWCHAR *)wszName, 0));

    TUINT32 uiColour = MakeColourFromFloats(pColours->m_afPauseEntryColour[0], pColours->m_afPauseEntryColour[1], pColours->m_afPauseEntryColour[2], 1.0f);
    T2GUIFont *pFont = g_pMenuFont;
    if (m_iMode == 0) {
        RebuildMenu(4);
        m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_OUT_OF_LIVES_TITLE), TNULL, &m_pSelf, pFont, 5.0f,
                             pColours->m_fPlayerMenuWidth1);
        m_pMenu->SetEntryColour(0, uiColour, 1);
        m_pMenu->AddTextEntry(m_wszPlayerName, TNULL, &m_pSelf, pFont, pColours->m_fPlayerNameScale, pColours->m_fPlayerMenuWidth1);
        m_pMenu->SetEntryColour(1, uiColour, 1);
        if (iSound != -1)
            AMusicManager::ms_pSingleton->Play(iSound, 1.0f, -1.0f);
    } else if (m_iMode == 2) {
        RebuildMenu(3);
        m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_SANDY_LOST), TNULL, &m_pSelf, pFont, -1.0f,
                             pColours->m_fPlayerMenuWidth2);
        m_pMenu->SetEntryColour(0, uiColour, 1);
        AMusicManager::ms_pSingleton->Play(0x25, 1.0f, -1.0f);
    } else {
        RebuildMenu(3);
        m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_PLAYERS_CANT_CONTINUE), TNULL, &m_pSelf, pFont, -1.0f,
                             pColours->m_fPlayerMenuWidth3);
        m_pMenu->SetEntryColour(0, uiColour, 1);
        if (iSound != -1)
            AMusicManager::ms_pSingleton->Play(iSound, 1.0f, -1.0f);
    }

    m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_RESTART), (void (*)(void *))OnEntry1, &m_pSelf,
                         g_pMediumFont, 10.0f, -1.0f)
        ->SetEnabled(TTRUE);
    m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_QUIT), (void (*)(void *))OnEntry0, &m_pSelf,
                         g_pMediumFont, -1.0f, -1.0f);
    if (m_iMode == 0)
        m_pMenu->LayOut(2, pColours->m_fPlayerMenuMargin, 0.0f, pColours->m_fPlayerMenuWidth1, 50.0f);
    else if (m_iMode == 2)
        m_pMenu->LayOut(1, pColours->m_fPlayerMenuMargin, 0.0f, pColours->m_fPlayerMenuWidth2, 50.0f);
    else
        m_pMenu->LayOut(1, pColours->m_fPlayerMenuMargin, 0.0f, pColours->m_fPlayerMenuWidth3, 50.0f);
    m_pMenu->Show(0);
    {
        T2GUITransform &rTransform = m_pMenu->m_pHighlightBar->m_oTransform;
        rTransform.SetTranslation(rTransform.m_aVectors[2].x, rTransform.m_aVectors[2].y + pColours->m_fPauseTextRise);
    }
    m_iHintText = 3;

    const TWCHAR *wszText = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_GAMEOVER);
    T2GUIElement *pRoot = AGUISystem::ms_pSingleton->m_pRootElement;
    T2GUIFont *pTextFont = g_pLargeFont;
    m_pMessage = new AGUIFadingText();
    m_pMessage->SetUpText(pTextFont, wszText, pTextFont->GetTextWidth(wszText, 1.0f));
    m_pMessage->SetBaseColour(MakeColourFromFloats(pColours->m_afPauseMessageColour[0], pColours->m_afPauseMessageColour[1], pColours->m_afPauseMessageColour[2], 1.0f));
    m_pMessage->m_fAlphaSpeed = pColours->m_fPlayerMessageFadeSpeed;
    m_pMessage->m_fAlphaDelay = pColours->m_fPlayerMessageFadeDelay;
    m_pMessage->m_fTargetAlpha = 1.0f;
    m_pMessage->m_iPulseStops = 1;
    m_pMessage->m_uiFlags &= ~1;
    {
        T2GUITransform &rTransform = m_pMessage->m_oTransform;
        rTransform.SetTranslation(rTransform.m_aVectors[2].x, rTransform.m_aVectors[2].y - pColours->m_fPauseMessageRise);
    }
    pRoot->AddChildTail(m_pMessage);
    SetMenuPaused(1);
    AInGameMenuScreen::Open();
}

void AInGamePlayerScreen::Close()
{
}

TBOOL AInGamePlayerScreen::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    if (m_iPlayerState != 4 || m_fStateTime <= 1.0f || a_iCommand == 2)
        return TTRUE;
    return m_pMenu->ProcessCommand(a_iCommand, a_pEvent);
}

void AInGamePlayerScreen::Update(TFLOAT a_fDeltaTime)
{
    if (m_pMenu->Update(a_fDeltaTime) == 2)
        m_iChoice = 0;

    switch (m_iChoice) {
    case 0:
        AMusicManager::ms_pSingleton->FadeOut(1.0f);
        ALivesManager::ms_pSingleton->Reset();
        m_pState->RequestQuit();
        SwitchTo(TNULL);
        g_oTheApp.SetPaused(0);
        g_oTheApp.SetInGame(0);
        break;
    case 1:
        AMusicManager::ms_pSingleton->FadeOut(1.0f);
        ANickToonsWorldState::ms_pSingleton->m_iRestartLevel = 1;
        ALivesManager::ms_pSingleton->Reset();
        m_pState->RequestClose();
        SwitchTo(TNULL);
        g_oTheApp.SetPaused(0);
        g_oTheApp.SetInGame(0);
        break;
    default:
        switch (m_iPlayerState) {
        case 0:
            if (m_pState->m_iFadingIn == 0) {
                m_iPlayerState = 1;
                m_pMessage->m_uiFlags |= 1;
                m_pMessage->m_oText.SetAlpha(0.0f);
                m_pMessage->SetAlphaAnimation(1, 0, 0);
                m_pMessage->SetPulseScale(AHudData::ms_pSingleton->m_pMenu->m_fPauseMessageFadeSpeed);
            }
            break;
        case 1:
            if (m_pMessage->m_iAlphaRunning == 0)
                m_iPlayerState = 3;
            break;
        case 3:
            m_pMenu->ShowEntries(1);
            UpdateScrollText();
            {
                T2GUITransform &rTransform = m_pMenu->m_pHintRow->m_oTransform;
                rTransform.SetTranslation(rTransform.m_aVectors[2].x, rTransform.m_aVectors[2].y - AHudData::ms_pSingleton->m_pMenu->m_fPauseTextRise);
            }
            m_iPlayerState = 4;
            break;
        case 4:
            m_fStateTime += a_fDeltaTime;
            break;
        }
        break;
    }
}

void AInGamePlayerScreen::OnActivate()
{
    ANickToonsWorldState *pWorldState = ANickToonsWorldState::ms_pSingleton;
    m_iSavedHudFlags = pWorldState->m_HUDParams.m_uiFlags;
    pWorldState->m_HUDParams.SetFlags(0);
    g_oTheApp.SetPaused(1);
}

void AInGamePlayerScreen::OnDeactivate()
{
    ANickToonsWorldState::ms_pSingleton->m_HUDParams.SetFlags(m_iSavedHudFlags);
}

void AInGamePlayerScreen::OnEntry0(AInGameOptionsEntry *a_pEntry)
{
    a_pEntry->m_pScreen->m_iChoice = 0;
}

void AInGamePlayerScreen::OnEntry1(AInGameOptionsEntry *a_pEntry)
{
    a_pEntry->m_pScreen->m_iChoice = 1;
}

TBOOL AInGamePlayerScreen::HasScrollText()
{
    return TFALSE;
}
