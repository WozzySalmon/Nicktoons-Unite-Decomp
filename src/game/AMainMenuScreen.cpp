// Unit 0x7F00B270-0x7F00B874: AMainMenuScreen, the base of the front end's
// menu screens (include/game/AMainMenuScreen.h). The screens are the source
// files around it, up to game/AGameLoader.cpp.
#include <new>
#include "toshi/TRenderName.h"
#include "game/AMainMenuScreen.h"
#include "game/AFrontEndMainMenuState.h"
#include "game/AGoddardSaveState.h"
#include "game/AGoddardSlotSelect.h"
#include "game/AGUISystemView.h"
#include "game/AHudData.h"
#include "game/AMusicManager.h"
#include "game/T2GUIElement.h"

AMainMenuScreen::AMainMenuScreen(AFrontEndMainMenuState *a_pState, TINT a_iNumItems)
{
    m_pState = a_pState;
    m_iStep = -1;
    m_pMenu = TNULL;
    m_pElement = TNULL;
    m_iHintText = 2;

    if (a_iNumItems != 0) {
        TFLOAT fWidth, fHeight;
        const TFLOAT fScale = 1.0f;
        T2GUIElement *pRoot = AGUISystemView::ms_pSingleton->GetRootElement();
        pRoot->GetDimensions(fWidth, fHeight);

        T2GUIElement *pElement = new T2GUIElement();
        m_pElement = pElement;
        pElement->m_iAnchor = 4;
        pElement->m_iPivot = 4;
        m_pElement->SetDimensions(fWidth, fHeight);
        pRoot->AddChildHead(m_pElement);

        m_pMenu = new AGUIMenu(a_iNumItems, m_pElement, 4, 4, 0xFF, -1, 10.0f, fWidth, fHeight);
        m_pMenu->SetMargins(0.9f, fScale);
    }
}

AMainMenuScreen::~AMainMenuScreen()
{
    if (m_pMenu)
        delete m_pMenu;

    if (m_pElement) {
        m_pElement->RemoveFromParent();
        delete m_pElement;
    }
}

void AMainMenuScreen::RebuildMenu(TINT a_iNumItems)
{
    if (m_pMenu)
        delete m_pMenu;

    TFLOAT fWidth, fHeight;
    const TFLOAT fScale = 1.0f;
    AGUISystemView::ms_pSingleton->GetRootElement()->GetDimensions(fWidth, fHeight);

    m_pMenu = new AGUIMenu(a_iNumItems, m_pElement, 4, 4, 0xFF, -1, 10.0f, fWidth, fHeight);
    m_pMenu->SetMargins(0.9f, fScale);
    m_pMenu->m_iPlaysSound = 0;
}

void AMainMenuScreen::SwitchTo(AMainMenuScreen *a_pNext)
{
    m_pState->SetMenu(a_pNext);
    Close();
    delete this;
}

TBOOL AMainMenuScreen::ProcessInput(const TInputInterface::InputEvent *a_pEvent)
{
    return m_pMenu == TNULL ? TFALSE : m_pMenu->ProcessInput(a_pEvent);
}

void AMainMenuScreen::Open()
{
    if (m_pMenu->m_pTitle != TNULL) {
        AHudMenuData *pColours = AHudData::ms_pSingleton->m_pMenu;
        m_pMenu->m_pTitle->SetColourB((TINT)(pColours->m_afTitleColour[0] * 255.0f) << 24 |
                                     (TINT)(pColours->m_afTitleColour[1] * 255.0f) << 16 |
                                     (TINT)(pColours->m_afTitleColour[2] * 255.0f) << 8 | 0xFF);
    }

    T2GUIElement *pBar = m_pMenu->m_pTitleText;
    if (pBar != TNULL) {
        AHudMenuData *pColours = AHudData::ms_pSingleton->m_pMenu;
        pBar->m_iColour = (TINT)(pColours->m_afBarColour[0] * 255.0f) << 24 |
                         (TINT)(pColours->m_afBarColour[1] * 255.0f) << 16 |
                         (TINT)(pColours->m_afBarColour[2] * 255.0f) << 8 | 0xFF;
    }

    if (HasScrollText()) {
        AInputMapManagerView::ms_pSingleton->PushInputMap(m_pState->m_pInputMap);
        AButtonHintTexts oData;
        AButtonHintTexts *pData = &oData;
        GetMenuText(m_iHintText, pData);
        AButtonHintTexts oCopy = *pData;
        m_pMenu->SetScrollText(&oCopy);
        AInputMapManagerView::ms_pSingleton->PopInputMap();
    }
}

void AMainMenuScreen::SetMenuMusic(TINT a_iOn)
{
    AMusicManager *pMusic = AMusicManager::ms_pSingleton;
    if (a_iOn == 1) {
        if (!pMusic->IsTrackPlaying(0x2A)) {
            pMusic->Stop();
            pMusic->Play(0x2A, 1.0f, -1.0f);
        }
    } else {
        pMusic->Stop();
    }
}

void AMainMenuScreen::OnInputEvent(const TInputInterface::InputEvent *a_pEvent)
{
}

TBOOL AMainMenuScreen::HasIdleTimeout()
{
    return TFALSE;
}

void AMainMenuScreen::SetStep(TINT a_iUnk)
{
    m_iStep = a_iUnk;
}

TBOOL AMainMenuScreen::HasScrollText()
{
    return TTRUE;
}
