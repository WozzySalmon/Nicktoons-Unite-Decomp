// Unit 0x7F1C84DC-0x7F1C86F0: TUnk7F1C84DC (include/game/TUnk7F1C84DC.h),
// the first of the in-game menu's screens before AInGameMainMenuState.

#include <new>
#include "toshi/TRenderName.h"
#include "game/AGUIMenu.h"
#include "game/TUnk7F1C84DC.h"
#include "game/AApplication.h"
#include "game/TUnk801956C0.h"
#include "toshi/T2Locale.h"

TUnk7F1C84DC::~TUnk7F1C84DC() {}

void TUnk7F1C84DC::Open()
{
    TUnk801956C0 *pFont = TUnk801956C0::ms_pUnk801956CC;
    m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(0x15C), TNULL, &m_pSelf, pFont, -1.0f, -1.0f);
    m_pMenu->SetEntryColour(0, -1, 1);
    m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(0x162), (void (*)(void *))ResumeCallback, &m_pSelf, TNULL,
                         -1.0f, -1.0f);
    m_pMenu->LayOut(-1, 0.0f, 0.0f, -1.0f, 50.0f);
    SetMenuMusic(1);
    SetMenuPaused(1);
    m_iUnk118 = 3;
    AInGameMenuScreen::Open();
}

void TUnk7F1C84DC::Close()
{
}

TBOOL TUnk7F1C84DC::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    return m_pMenu->ProcessCommand(a_iCommand, a_pEvent);
}

void TUnk7F1C84DC::Update(TFLOAT a_fDeltaTime)
{
    if (m_pMenu->Update(a_fDeltaTime) == 2)
        m_iUnk08 = 0;
    if (m_iUnk08 == 0) {
        m_pState->RequestQuit();
        SwitchTo(TNULL);
        g_oTheApp.SetUnk78(0);
    }
}

void TUnk7F1C84DC::OnActivate()
{
    g_oTheApp.SetUnk78(1);
}

void TUnk7F1C84DC::OnDeactivate()
{
}

void TUnk7F1C84DC::ResumeCallback(TUnk7F1C84DC **a_ppScreen)
{
    (*a_ppScreen)->m_iUnk08 = 0;
}
