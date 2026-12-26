// Unit 0x7F00A4E0-0x7F00A9AC: the credits (ACreditsScreen,
// include/game/AMainMenuScreen.h) and the iterator over their line styles.
#include <new>
#include "game/AMainMenuScreen.h"
#include "game/AFrontEndMainMenuState.h"
#include "game/ACreditsLine.h"
#include "game/AFonts.h"
#include "game/AGUISystem.h"
#include "game/AMusicManager.h"
#include "toshi/T2Locale.h"
#include "game/T2GUIElement.h"
#include "toshi/TRenderName.h"
#include "game/ALocaleString.h"

// The style (ACreditsScreen::m_aStyles) of each of the 251 credit lines. It
// is global: as a file static it would come after the vtable in .rodata.
const TINT ACreditsStyles::ms_aiStyles[ACreditsStyles::NUM_LINES] = {
    0, 1, 2, 1, 2, 1, 2, 1, 2, 2, 1, 2, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 2, 1,
    2, 2, 2, 2, 1, 2, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 2, 2, 2, 2, 1, 2,
    1, 2, 2, 2, 2, 1, 2, 1, 2, 2, 1, 2, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2,
    1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 2, 1, 2, 1, 2, 2, 1, 2, 2, 0, 1, 2, 1, 2,
    1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 2, 1, 2, 1, 2, 2, 2, 1, 2, 2, 1, 2, 2, 2, 2, 1, 2, 1,
    2, 1, 2, 2, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2,
    1, 2, 1, 2, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 0, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2,
    1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 2, 2, 2, 2, 2, 2, 2, 1, 2, 2, 2, 2, 2,
    2,
};

ACreditsStyles::ACreditsStyles()
{
    m_iIndex = 0;
}

const TINT *ACreditsStyles::Next()
{
    return &ms_aiStyles[m_iIndex++];
}

TBOOL ACreditsStyles::IsDone()
{
    return m_iIndex == NUM_LINES;
}

ACreditsScreen::ACreditsScreen(AFrontEndMainMenuState *a_pState, TBOOL a_bToFirst)
    : AMainMenuScreen(a_pState, 0), m_iLine(0)
{
    m_iText = ALocaleString::FE_MENU_CREDITS_START;
    m_bToFirst = a_bToFirst;
    m_iStep = 1;

    for (TINT i = 19; i >= 0; i--)
        m_apLines[i] = TNULL;

    m_aStyles[0].m_pFont = g_pLargeFont;
    m_aStyles[0].m_fSpacing = 30.0f;
    m_aStyles[1].m_pFont = g_pMediumFont;
    m_aStyles[1].m_fSpacing = 15.0f;
    m_aStyles[2].m_pFont = g_pMenuFont;
    m_aStyles[2].m_fSpacing = 0.0f;
}

ACreditsScreen::~ACreditsScreen()
{
}

void ACreditsScreen::Open()
{
    TFLOAT fWidth, fHeight;
    g_pT2GUI->m_pRootElement->GetDimensions(fWidth, fHeight);

    T2GUIElement *pRoot = AGUISystem::ms_pSingleton->m_pRootElement;
    TFLOAT fRootWidth, fRootHeight;
    pRoot->GetDimensions(fRootWidth, fRootHeight);

    for (TINT i = 0; i < 20; i++) {
        m_apLines[i] = new ACreditsLine(fRootWidth, fHeight);
        pRoot->AddChildTail(m_apLines[i]);
    }

    TINT iStyle = *m_oStyles.Next();
    m_apLines[m_iLine]->SetText(T2Locale::ms_pSingleton->GetString(m_iText), m_aStyles[iStyle].m_pFont, m_aStyles[iStyle].m_fSpacing);

    AMusicManager::ms_pSingleton->Stop();
    AMusicManager::ms_pSingleton->Play(0x28, 1.0f, 1.0f);
}

void ACreditsScreen::Close()
{
    for (TINT i = 0; i < 20; i++) {
        if (m_apLines[i])
            delete m_apLines[i];
        m_apLines[i] = TNULL;
    }
}

void ACreditsScreen::OnDeactivate()
{
}

void ACreditsScreen::OnActivate()
{
}

TBOOL ACreditsScreen::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    if (a_pEvent->m_eEventType != TInputInterface::EVENT_TYPE_GONE_DOWN)
        return TFALSE;

    if (a_iCommand == 1 || a_iCommand == 7) {
        m_iStep = 0;
        return TTRUE;
    }

    return TFALSE;
}

void ACreditsScreen::Leave()
{
    SetMenuMusic(1);

    if (m_bToFirst)
        SwitchTo(new AMainMenuStartScreen(m_pState));
    else
        SwitchTo(new AExtrasScreen(m_pState));
}

void ACreditsScreen::Update(TFLOAT a_fDeltaTime)
{
    if (m_iStep == 0) {
        Leave();
        return;
    }

    if (m_oStyles.IsDone()) {
        if (!m_apLines[m_iLine]->IsVisible())
            Leave();
    } else if (m_apLines[m_iLine]->IsNextLineDue()) {
        m_iLine = (m_iLine + 1) % 20;
        TINT iStyle = *m_oStyles.Next();
        m_apLines[m_iLine]->SetText(T2Locale::ms_pSingleton->GetString(++m_iText), m_aStyles[iStyle].m_pFont, m_aStyles[iStyle].m_fSpacing);
    }
}
