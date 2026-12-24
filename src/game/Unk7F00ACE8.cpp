// Unit 0x7F00ACE8-0x7F00AFB8: TUnk7F00ACE8, a two-entry screen of the main
// menu (include/game/AMainMenuScreen.h).
#include <new>
#include "toshi/TRenderName.h"
#include "game/AMainMenuScreen.h"
#include "game/AFrontEndMainMenuState.h"
#include "game/AGoddardSlotSelect.h"
#include "toshi/T2Locale.h"

TUnk7F00ACE8::TUnk7F00ACE8(AFrontEndMainMenuState *a_pState)
    : AMainMenuScreen(a_pState, 2)
{
    m_iUnk08 = 5;
}

void ExtrasEntryCallback(void *a_pData);

void TUnk7F00ACE8::Open()
{
    for (TINT i = 0; i < 3; i++) {
        m_aEntries[i].m_pScreen = this;
        m_aEntries[i].m_iIndex = i;
    }

    AGUIMenuEntry *pEntry;
    pEntry = m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(0x103), ExtrasEntryCallback, &m_aEntries[1], 0, -1.0f, -1.0f);
    pEntry->SetEnabled(TTRUE);
    pEntry = m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(0x101), ExtrasEntryCallback, &m_aEntries[2], 0, -1.0f, -1.0f);
    pEntry->SetEnabled(TTRUE);
    m_pMenu->LayOut(-1, 0.0f, 0.0f, -1.0f, 50.0f);

    AMainMenuScreen::Open();
}

TUnk7F00ACE8::~TUnk7F00ACE8()
{
}

void TUnk7F00ACE8::Close()
{
}

void TUnk7F00ACE8::Update(TFLOAT a_fDeltaTime)
{
    if (m_pMenu->Update(a_fDeltaTime) == 2)
        m_iUnk08 = 0;

    switch (m_iUnk08) {
    case 0:
        SwitchTo(new AMainMenuStartScreen(m_pState));
        break;
    case 2:
        SwitchTo(new AMoviesScreen(m_pState));
        break;
    case 3:
        SwitchTo(new ACreditsScreen(m_pState, TFALSE));
        break;
    }
}

void TUnk7F00ACE8::OnDeactivate()
{
}

void TUnk7F00ACE8::OnActivate()
{
}

TBOOL TUnk7F00ACE8::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    return m_pMenu->ProcessCommand(a_iCommand, a_pEvent);
}

// The entries' callback: a_pData is one of the screen's m_aEntries.
void ExtrasEntryCallback(void *a_pData)
{
    AMainMenuScreen::Entry *pEntry = static_cast<AMainMenuScreen::Entry *>(a_pData);
    pEntry->m_pScreen->m_iUnk08 = pEntry->m_iIndex + 1;
}
