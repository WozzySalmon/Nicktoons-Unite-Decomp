// Unit 0x7F00E458-0x7F00E674: AGalleryScreen, the abstract picture gallery
// of the main menu (include/game/AMainMenuScreen.h).
#include <new>
#include "game/AMainMenuScreen.h"
#include "game/AFrontEndMainMenuState.h"
#include "toshi/TRenderName.h"
#include "toshi/TString8.h"

AGalleryScreen::AGalleryScreen(AFrontEndMainMenuState *a_pState, TINT a_iText, TUINT a_uiNumPictures, const TCHAR *a_szPrefix)
    : AMainMenuScreen(a_pState, 0)
{
    m_uiPicture = 0;
    m_iText = a_iText;
    m_uiNumPictures = a_uiNumPictures;
    m_szPrefix = a_szPrefix;
    m_iUnk08 = 1;
}

void AGalleryScreen::Open()
{
    ShowPicture();
}

AGalleryScreen::~AGalleryScreen()
{
}

void AGalleryScreen::Close()
{
    m_pState->HideBackground();
}

void AGalleryScreen::OnDeactivate()
{
}

void AGalleryScreen::OnActivate()
{
}

TBOOL AGalleryScreen::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    if (a_pEvent->m_eEventType != TInputInterface::EVENT_TYPE_GONE_DOWN)
        return TFALSE;

    switch (a_iCommand) {
    case 1:
        m_uiPicture = (m_uiPicture + 1) % m_uiNumPictures;
        ShowPicture();
        return TTRUE;
    case 6:
        if (m_uiPicture == 0)
            m_uiPicture = m_uiNumPictures - 1;
        else
            m_uiPicture--;
        ShowPicture();
        return TTRUE;
    case 2:
        m_iUnk08 = 0;
        return TTRUE;
    }

    return TFALSE;
}

void AGalleryScreen::ShowPicture()
{
    // "NTSC" comes before the format in .rodata, and the original keeps the
    // string's address in a saved register for its destructor: a local
    // and a pointer to the string give both (an inline accessor, maybe).
    const TCHAR *szVideoMode = "NTSC";
    TString8 strName;
    strName.Format("%s%02d_%s", m_szPrefix, m_uiNumPictures - m_uiPicture, szVideoMode);
    TString8 *pName = &strName;
    m_pState->SetPicture(pName->m_pBuffer);
}
