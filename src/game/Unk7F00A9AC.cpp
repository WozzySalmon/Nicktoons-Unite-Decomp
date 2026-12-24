// Unit 0x7F00A9AC-0x7F00ACE8: TUnk7F00A9AC, a three-entry screen of the
// main menu (include/game/AMainMenuScreen.h).
#include <new>
#include "toshi/TRenderName.h"
#include "game/AMainMenuScreen.h"
#include "game/AApplication.h"
#include "game/AFrontEndMainMenuState.h"
#include "game/AGoddardSlotSelect.h"
#include "toshi/T2Locale.h"

TUnk7F00A9AC::TUnk7F00A9AC(AFrontEndMainMenuState *a_pState)
    : AMainMenuScreen(a_pState, 3)
{
    m_iUnk08 = 4;
}

void MainMenuEntryCallback(void *a_pData);

void TUnk7F00A9AC::Open()
{
    TINT iNumEnabled = 0;
    TUINT8 uiBits = g_oTheApp.m_pUnk68->m_pUnkC->m_uiUnkCC;

    for (TINT i = 0; i < 3; i++) {
        if ((uiBits >> i) & 1)
            iNumEnabled++;
    }

    TINT aiTexts[3] = { 0x104, 0x107, 0x108 };

    for (TINT i = 0; i < 3; i++) {
        m_aEntries[i].m_pScreen = this;
        m_aEntries[i].m_iIndex = i;

        AGUIMenuEntry *pEntry = m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(aiTexts[i]), MainMenuEntryCallback, &m_aEntries[i], 0, -1.0f, -1.0f);

        if (i + 1 <= iNumEnabled)
            pEntry->SetEnabled(TTRUE);
        else
            pEntry->SetEnabled(TFALSE);
    }

    m_pMenu->LayOut(-1, 0.0f, 0.0f, -1.0f, 50.0f);
    AMainMenuScreen::Open();
}

TUnk7F00A9AC::~TUnk7F00A9AC()
{
}

void TUnk7F00A9AC::Close()
{
}

void TUnk7F00A9AC::Update(TFLOAT a_fDeltaTime)
{
    if (m_pMenu->Update(a_fDeltaTime) == 2)
        m_iUnk08 = 0;

    switch (m_iUnk08) {
    case 0:
        SwitchTo(new TUnk7F00ACE8(m_pState));
        break;
    case 1:
        SwitchTo(new TUnk7F00DD40(m_pState));
        break;
    case 2:
        SwitchTo(new TUnk7F00E174(m_pState));
        break;
    case 3:
        SwitchTo(new AOptionsScreen(m_pState));
        break;
    }
}

void TUnk7F00A9AC::OnDeactivate()
{
}

void TUnk7F00A9AC::OnActivate()
{
}

TBOOL TUnk7F00A9AC::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    return m_pMenu->ProcessCommand(a_iCommand, a_pEvent);
}

// The entries' callback: a_pData is one of the screen's m_aEntries.
void MainMenuEntryCallback(void *a_pData)
{
    AMainMenuScreen::Entry *pEntry = static_cast<AMainMenuScreen::Entry *>(a_pData);
    pEntry->m_pScreen->m_iUnk08 = pEntry->m_iIndex + 1;
}
