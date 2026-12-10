// Unit 0x7F1C84DC-0x7F1C86F0: TUnk7F1C84DC (include/game/TUnk7F1C84DC.h),
// the first of the in-game menu's screens before AInGameMainMenuState.

#include <new>
#include "toshi/TRenderName.h"
#include "game/TUnk7F20EFA4.h"
#include "game/TUnk7F1C84DC.h"
#include "game/AApplication.h"
#include "game/TUnk801956C0.h"
#include "toshi/T2Locale.h"

TUnk7F1C84DC::~TUnk7F1C84DC() {}

void TUnk7F1C84DC::Unk01()
{
    TUnk801956C0 *pFont = TUnk801956C0::ms_pUnk801956CC;
    m_pMenu->Unk7F20F5DC(T2Locale::ms_pSingleton->GetString(0x15C), TNULL, &m_pSelf, pFont, -1.0f, -1.0f);
    m_pMenu->Unk7F210164(0, -1, 1);
    m_pMenu->Unk7F20F5DC(T2Locale::ms_pSingleton->GetString(0x162), (void (*)(void *))Unk7F1C86E0, &m_pSelf, TNULL,
                         -1.0f, -1.0f);
    m_pMenu->Unk7F20F970(-1, 0.0f, 0.0f, -1.0f, 50.0f);
    Unk7F1CB490(1);
    Unk7F1CB594(1);
    m_iUnk118 = 3;
    TUnk7F1CAEC0::Unk01();
}

void TUnk7F1C84DC::Unk02()
{
}

TBOOL TUnk7F1C84DC::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    return m_pMenu->ProcessCommand(a_iCommand, a_pEvent);
}

void TUnk7F1C84DC::Unk08(TFLOAT a_fDeltaTime)
{
    if (m_pMenu->Unk7F20FE48(a_fDeltaTime) == 2)
        m_iUnk08 = 0;
    if (m_iUnk08 == 0) {
        m_pState->Unk7F1CAAB8();
        SwitchTo(TNULL);
        g_oTheApp.SetUnk78(0);
    }
}

void TUnk7F1C84DC::Unk09()
{
    g_oTheApp.SetUnk78(1);
}

void TUnk7F1C84DC::Unk10()
{
}

void TUnk7F1C84DC::Unk7F1C86E0(TUnk7F1C84DC **a_ppScreen)
{
    (*a_ppScreen)->m_iUnk08 = 0;
}
