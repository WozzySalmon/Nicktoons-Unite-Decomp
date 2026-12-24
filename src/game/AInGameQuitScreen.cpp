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
#include "game/AMenuFont.h"
#include "game/AHudData.h"
#include "toshi/T2Locale.h"
#include "toshi/TMath.h"

AInGameQuitScreen::AInGameQuitScreen(AInGameMainMenuState *a_pState)
    : AInGameMenuScreen(a_pState, 1), m_pUnk124(TNULL), m_pUnk128(TNULL), m_fUnk12C(0.0f), m_pUnk130(TNULL)
{
    m_iUnk08 = 1;
    m_pSelf = this;
}

AInGameQuitScreen::~AInGameQuitScreen()
{
    if (m_pState)
        m_pState->HideQuitPictures();
    if (m_pUnk130) {
        m_pUnk130->RemoveFromParent();
        delete m_pUnk130;
        m_pUnk130 = TNULL;
    }
    if (m_pUnk124) {
        m_pUnk124->RemoveFromParent();
        delete m_pUnk124;
        m_pUnk124 = TNULL;
    }
    if (m_pUnk128) {
        m_pUnk128->RemoveFromParent();
        delete m_pUnk128;
        m_pUnk128 = TNULL;
    }
}

void AInGameQuitScreen::Open()
{
    AHudMenuData *pColours = AHudData::ms_pSingleton->m_pUnk2C;
    m_pMenu->SetHint(T2Locale::ms_pSingleton->GetString(0x173));
    AMenuFont *pFont = AMenuFont::ms_pUnk801956C8;
    AGUIMenuEntry *pEntry = m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(0x162),
                                                (void (*)(void *))MessageOkCallback, &m_pSelf, pFont, -1.0f, -1.0f);
    m_pMenu->SetEntryColour(0,
                         (TINT)(pColours->m_afUnk128[0] * 255.0f) << 24 | (TINT)(pColours->m_afUnk128[1] * 255.0f) << 16 |
                             (TINT)(pColours->m_afUnk128[2] * 255.0f) << 8 | 0xFF,
                         1);
    TUINT32 uiBar = (TINT)(pColours->m_afUnk134[0] * 255.0f) << 24 | (TINT)(pColours->m_afUnk134[1] * 255.0f) << 16 |
                    (TINT)(pColours->m_afUnk134[2] * 255.0f) << 8 | (TINT)(pColours->m_afUnk134[3] * 255.0f);
    T2GUITextureSection *pBar = Unk7F2AECAC("HighlightBar");
    m_pUnk128 = new T2GUIRectangle();
    m_pUnk128->Create((TFLOAT)(pBar->m_iUnk10 - pBar->m_iUnk08), (TFLOAT)(pBar->m_iUnk14 - pBar->m_iUnk0C));
    m_pUnk128->SetMaterial(pBar);
    m_pUnk128->m_iUnk30 = m_pUnk128->m_iUnk2C = 4;
    m_pUnk128->m_iUnk3C = uiBar;

    m_pUnk124 = new AEndLevelScores(AHudData::ms_pSingleton->m_pUnk2C->m_fUnk120);
    m_pUnk124->m_iUnk30 = m_pUnk124->m_iUnk2C = 1;
    TFLOAT fRowW, fRowH;
    m_pUnk124->GetDimensions(fRowW, fRowH);
    TFLOAT fEntryW, fEntryH;
    pEntry->GetDimensions(fEntryW, fEntryH);
    pEntry->m_uiFlags &= ~1;
    TINT iController = 0;
    if (ALivesManager::IsSingletonCreated() == TTRUE)
        iController = ALivesManager::ms_pSingleton->GetLives();
    TFLOAT fPicW, fPicH;
    m_pUnk124->GetItemSize(fPicW, fPicH);
    m_pUnk130 = new AHudCountIcon(iController, fPicW, fPicH);
    m_pUnk130->SetAttachment(7, 1);
    m_pUnk124->AddChildTail(m_pUnk130);

    TFLOAT fMin = 0.0f;
    TFLOAT fY = fRowH + AHudData::ms_pSingleton->m_pUnk2C->m_fUnkE0 - fEntryH + fPicH;
    fY = TMath::Max(fMin, fY);
    m_pMenu->LayOut(0, fMin, fY, AHudData::ms_pSingleton->m_pUnk2C->m_fUnkE4, pColours->m_fUnk164);
    TFLOAT fMenuW, fMenuH;
    m_pMenu->m_pHighlightBar->GetDimensions(fMenuW, fMenuH);
    m_pUnk128->SetDimensions(fMenuW * pColours->m_fUnk144, fEntryH);
    pEntry->AddChildHead(m_pUnk128);
    m_pMenu->m_pHighlightBar->AddChildTail(m_pUnk124);
    T2GUITransform &rRow = m_pUnk124->m_oTransform;
    rRow.SetTranslation(rRow.m_aVectors[2].x, rRow.m_aVectors[2].y + pColours->m_fUnk16C);
    SetMenuMusic(1);
    SetMenuPaused(1);
    m_iUnk118 = 3;
    T2GUITransform &rMenu = m_pMenu->m_pHighlightBar->m_oTransform;
    rMenu.SetTranslation(rMenu.m_aVectors[2].x, rMenu.m_aVectors[2].y + pColours->m_fUnk148);
    m_pMenu->MoveHint(-pColours->m_fUnk15C);
    TUINT32 uiTitle = (TINT)(pColours->m_afUnk150[0] * 255.0f) << 24 | (TINT)(pColours->m_afUnk150[1] * 255.0f) << 16 |
                      (TINT)(pColours->m_afUnk150[2] * 255.0f) << 8 | 0xFF;
    m_pMenu->SetSubtitle(T2Locale::ms_pSingleton->GetString(0x172), uiTitle, pColours->m_fUnk160);
    m_pMenu->m_pHighlightBar->m_iUnkB0 = 1;
    AInGameMenuScreen::Open();
    if (m_pMenu->m_pHintRow)
        m_pMenu->m_pHintRow->SetAttachment(5, 2);
}

void AInGameQuitScreen::Close()
{
}

TBOOL AInGameQuitScreen::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    if (a_iCommand == 1 && m_fUnk12C > 1.0f) {
        m_iUnk08 = 0;
        return TTRUE;
    }
    return TTRUE;
}

void AInGameQuitScreen::Update(TFLOAT a_fDeltaTime)
{
    if (m_pMenu->Update(a_fDeltaTime) == 2)
        m_iUnk08 = 0;
    if (m_iUnk08 == 0) {
        ASoundManager::ms_pSingleton->Reset();
        AMusicManager::ms_pSingleton->Unk7F03A5C8();
        m_pState->RequestClose();
        SwitchTo(TNULL);
        g_oTheApp.SetUnk78(0);
        g_oTheApp.SetUnk74(0);
    } else {
        m_fUnk12C += a_fDeltaTime;
    }
}

void AInGameQuitScreen::OnActivate()
{
    APlayerManager *pPlayers = APlayerManager::ms_pSingleton;
    if (APlayerManager::IsSingletonCreated() == TTRUE) {
        pPlayers->ReleaseAllButtons();
        pPlayers->TickPlayers();
    }
    g_oTheApp.SetUnk78(1);
}

void AInGameQuitScreen::OnDeactivate()
{
}

void AInGameQuitScreen::MessageOkCallback(AInGameQuitScreen **a_ppScreen)
{
    (*a_ppScreen)->m_iUnk08 = 0;
}
