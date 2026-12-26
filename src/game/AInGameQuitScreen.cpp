// Unit 0x7F1C976C-0x7F1C9F80: AInGameQuitScreen (include/game/AInGameTwoEntryScreen.h),
// the in-game menu's quit screen.

#include <new>
#include "toshi/TRenderName.h"
#include "game/AGUIMenu.h"
#include "game/AInGameTwoEntryScreen.h"
#include "game/AApplication.h"
#include "game/ASoundManager.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/AHudCountIcon.h"
#include "game/AEndLevelScores.h"
#include "game/T2GUIRectangle.h"
#include "game/T2GUITextureSection.h"
#include "game/AMusicManager.h"
#include "game/ALivesManager.h"
#include "game/APlayerManager.h"
#include "game/AFonts.h"
#include "game/AHudData.h"
#include "toshi/T2Locale.h"
#include "toshi/TMath.h"
#include "game/ALocaleString.h"

AInGameQuitScreen::AInGameQuitScreen(AInGameMainMenuState *a_pState)
    : AInGameMenuScreen(a_pState, 1), m_pPictures(TNULL), m_pBar(TNULL), m_fShownTime(0.0f), m_pControllerPicture(TNULL)
{
    m_iChoice = 1;
    m_pSelf = this;
}

AInGameQuitScreen::~AInGameQuitScreen()
{
    if (m_pState)
        m_pState->HideQuitPictures();
    if (m_pControllerPicture) {
        m_pControllerPicture->RemoveFromParent();
        delete m_pControllerPicture;
        m_pControllerPicture = TNULL;
    }
    if (m_pPictures) {
        m_pPictures->RemoveFromParent();
        delete m_pPictures;
        m_pPictures = TNULL;
    }
    if (m_pBar) {
        m_pBar->RemoveFromParent();
        delete m_pBar;
        m_pBar = TNULL;
    }
}

void AInGameQuitScreen::Open()
{
    AHudMenuData *pColours = AHudData::ms_pSingleton->m_pMenu;
    m_pMenu->SetHint(T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_LEVEL_COMPLETE));
    T2GUIFont *pFont = g_pElektronFont;
    AGUIMenuEntry *pEntry = m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_EXIT),
                                                (void (*)(void *))MessageOkCallback, &m_pSelf, pFont, -1.0f, -1.0f);
    m_pMenu->SetEntryColour(0,
                         (TINT)(pColours->m_afCountColour[0] * 255.0f) << 24 | (TINT)(pColours->m_afCountColour[1] * 255.0f) << 16 |
                             (TINT)(pColours->m_afCountColour[2] * 255.0f) << 8 | 0xFF,
                         1);
    TUINT32 uiBar = (TINT)(pColours->m_afHighlightColour[0] * 255.0f) << 24 | (TINT)(pColours->m_afHighlightColour[1] * 255.0f) << 16 |
                    (TINT)(pColours->m_afHighlightColour[2] * 255.0f) << 8 | (TINT)(pColours->m_afHighlightColour[3] * 255.0f);
    T2GUITextureSection *pBar = T2GUITextureSectionManager::GetTextureSection("HighlightBar");
    m_pBar = new T2GUIRectangle();
    m_pBar->Create((TFLOAT)(pBar->m_iRight - pBar->m_iLeft), (TFLOAT)(pBar->m_iBottom - pBar->m_iTop));
    m_pBar->SetMaterial(pBar);
    m_pBar->m_iPivot = m_pBar->m_iAnchor = 4;
    m_pBar->m_iColour = uiBar;

    m_pPictures = new AEndLevelScores(AHudData::ms_pSingleton->m_pMenu->m_fQuitPictureSpacing);
    m_pPictures->m_iPivot = m_pPictures->m_iAnchor = 1;
    TFLOAT fRowW, fRowH;
    m_pPictures->GetDimensions(fRowW, fRowH);
    TFLOAT fEntryW, fEntryH;
    pEntry->GetDimensions(fEntryW, fEntryH);
    pEntry->m_uiFlags &= ~1;
    TINT iController = 0;
    if (ALivesManager::IsSingletonCreated() == TTRUE)
        iController = ALivesManager::ms_pSingleton->GetLives();
    TFLOAT fPicW, fPicH;
    m_pPictures->GetItemSize(fPicW, fPicH);
    m_pControllerPicture = new AHudCountIcon(iController, fPicW, fPicH);
    m_pControllerPicture->SetAttachment(7, 1);
    m_pPictures->AddChildTail(m_pControllerPicture);

    TFLOAT fMin = 0.0f;
    TFLOAT fY = fRowH + AHudData::ms_pSingleton->m_pMenu->m_fQuitMenuExtraHeight - fEntryH + fPicH;
    fY = TMath::Max(fMin, fY);
    m_pMenu->LayOut(0, fMin, fY, AHudData::ms_pSingleton->m_pMenu->m_fQuitMenuWidth, pColours->m_fQuitTitleWidth);
    TFLOAT fMenuW, fMenuH;
    m_pMenu->m_pHighlightBar->GetDimensions(fMenuW, fMenuH);
    m_pBar->SetDimensions(fMenuW * pColours->m_fBarWidthScale, fEntryH);
    pEntry->AddChildHead(m_pBar);
    m_pMenu->m_pHighlightBar->AddChildTail(m_pPictures);
    T2GUITransform &rRow = m_pPictures->m_oTransform;
    rRow.SetTranslation(rRow.m_aVectors[2].x, rRow.m_aVectors[2].y + pColours->m_fQuitPictureOffsetY);
    SetMenuMusic(1);
    SetMenuPaused(1);
    m_iHintText = 3;
    T2GUITransform &rMenu = m_pMenu->m_pHighlightBar->m_oTransform;
    rMenu.SetTranslation(rMenu.m_aVectors[2].x, rMenu.m_aVectors[2].y + pColours->m_fMenuOffsetY);
    m_pMenu->MoveHint(-pColours->m_fQuitHintOffset);
    TUINT32 uiTitle = (TINT)(pColours->m_afQuitSubtitleColour[0] * 255.0f) << 24 | (TINT)(pColours->m_afQuitSubtitleColour[1] * 255.0f) << 16 |
                      (TINT)(pColours->m_afQuitSubtitleColour[2] * 255.0f) << 8 | 0xFF;
    m_pMenu->SetSubtitle(T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_LEVEL_COMPLETE_SUB), uiTitle, pColours->m_fSubtitleScale);
    m_pMenu->m_pHighlightBar->m_iKeepsWidth = 1;
    AInGameMenuScreen::Open();
    if (m_pMenu->m_pHintRow)
        m_pMenu->m_pHintRow->SetAttachment(5, 2);
}

void AInGameQuitScreen::Close()
{
}

TBOOL AInGameQuitScreen::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    if (a_iCommand == 1 && m_fShownTime > 1.0f) {
        m_iChoice = 0;
        return TTRUE;
    }
    return TTRUE;
}

void AInGameQuitScreen::Update(TFLOAT a_fDeltaTime)
{
    if (m_pMenu->Update(a_fDeltaTime) == 2)
        m_iChoice = 0;
    if (m_iChoice == 0) {
        ASoundManager::ms_pSingleton->Reset();
        AMusicManager::ms_pSingleton->CheckPlaying();
        m_pState->RequestClose();
        SwitchTo(TNULL);
        g_oTheApp.SetPaused(0);
        g_oTheApp.SetInGame(0);
    } else {
        m_fShownTime += a_fDeltaTime;
    }
}

void AInGameQuitScreen::OnActivate()
{
    APlayerManager *pPlayers = APlayerManager::ms_pSingleton;
    if (APlayerManager::IsSingletonCreated() == TTRUE) {
        pPlayers->ReleaseAllButtons();
        pPlayers->TickPlayers();
    }
    g_oTheApp.SetPaused(1);
}

void AInGameQuitScreen::OnDeactivate()
{
}

void AInGameQuitScreen::MessageOkCallback(AInGameQuitScreen **a_ppScreen)
{
    (*a_ppScreen)->m_iChoice = 0;
}
