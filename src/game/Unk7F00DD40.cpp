// Unit 0x7F00DD40-0x7F00E174: TUnk7F00DD40, an on/off option screen of the
// main menu (include/game/TUnk7F00B270.h).
#include <new>
#include "game/TUnk7F00B270.h"
#include "game/AFrontEndMainMenuState.h"
#include "game/AGoddardSlotSelect.h"
#include "game/TUnk801956C0.h"
#include "game/TUnk8019565C.h"
#include "game/TUnk80196100.h"
#include "toshi/TRenderName.h"

// The option's value: TTRUE when the toggle shows 0.
extern TINT lbl_80195920 __asm__("lbl_80195920");

TUnk7F00DD40::TUnk7F00DD40(AFrontEndMainMenuState *a_pState)
    : TUnk7F00B270(a_pState, 2)
{
    m_pToggle = TNULL;
    m_iUnk08 = 2;
}

void Unk7F00E164(void *a_pData);

void TUnk7F00DD40::Unk01()
{
    for (TINT i = 0; i < 1; i++) {
        m_aEntries[i].m_pScreen = this;
        m_aEntries[i].m_iIndex = i;
    }

    TUnk8019565C34 *pLook = TUnk8019565C::ms_pSingleton->m_pUnk34;
    TUnk7F20F818 oEntry;
    oEntry.m_pFont = TUnk801956C0::ms_pUnk801956C4;
    oEntry.m_pMaterial = Unk7F2AECAC("HighlightBarMenu");
    oEntry.m_uiColour = (TINT)(pLook->m_afColour[0] * 255.0f) << 24 |
                        (TINT)(pLook->m_afColour[1] * 255.0f) << 16 |
                        (TINT)(pLook->m_afColour[2] * 255.0f) << 8 | 0xFF;
    oEntry.m_wszTitle = TUnk80196100::ms_pSingleton->GetString(0x104);
    oEntry.m_wszOn = TUnk80196100::ms_pSingleton->GetString(0x106);
    oEntry.m_wszOff = TUnk80196100::ms_pSingleton->GetString(0x105);
    oEntry.m_fUnk20 = 450.0f;
    oEntry.m_fUnk24 = pLook->m_fUnk40;
    oEntry.m_fUnk28 = pLook->m_fUnk4C;
    oEntry.m_fUnk18 = pLook->m_fUnk44;
    oEntry.m_fUnk1C = pLook->m_fUnk48;
    m_pToggle = m_pMenu->Unk7F20F818(oEntry, TNULL, &m_aEntries[0]);
    Unk7F00DFCC();

    m_pSelf = this;
    m_pMenu->Unk7F20F5DC(TUnk80196100::ms_pSingleton->GetString(0x167), Unk7F00E164, &m_pSelf, 0, -1.0f, -1.0f);
    m_pMenu->Unk7F20F970(-1, 0.0f, 0.0f, -1.0f, 50.0f);

    TUnk7F00B270::Unk01();
}

TUnk7F00DD40::~TUnk7F00DD40()
{
}

void TUnk7F00DD40::Unk7F00DFCC()
{
    if (lbl_80195920) {
        m_pToggle->Unk7F21130C(0, 1);
        m_iOldValue = 0;
    } else {
        m_pToggle->Unk7F21130C(1, 1);
        m_iOldValue = 1;
    }
}

void TUnk7F00DD40::Unk02()
{
}

void TUnk7F00DD40::Unk06(TFLOAT a_fDeltaTime)
{
    Unk7F00E10C();

    if (m_pMenu->Unk7F20FE48(a_fDeltaTime) == 2)
        m_iUnk08 = 0;

    switch (m_iUnk08) {
    case 0:
        m_pToggle->Unk7F21130C(m_iOldValue, 1);
        Unk7F00E10C();
        SwitchTo(new TUnk7F00A9AC(m_pState));
        break;
    case 1:
        SwitchTo(new TUnk7F00A9AC(m_pState));
        break;
    }
}

void TUnk7F00DD40::Unk7F00E10C()
{
    lbl_80195920 = m_pToggle->m_iValue == 0;
}

void TUnk7F00DD40::Unk08()
{
}

void TUnk7F00DD40::Unk07()
{
}

TBOOL TUnk7F00DD40::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    return m_pMenu->ProcessCommand(a_iCommand, a_pEvent);
}

// The leave entry's callback: a_pData is the screen's m_pSelf.
void Unk7F00E164(void *a_pData)
{
    (*static_cast<TUnk7F00DD40 **>(a_pData))->m_iUnk08 = 1;
}
