// Unit 0x7F009F24-0x7F00A4E0: TUnk7F009F24, the main menu's options screen
// (include/game/TUnk7F00B270.h).
#include <new>
#include "toshi/TRenderName.h"
#include "game/TUnk7F00B270.h"
#include "game/AFrontEndMainMenuState.h"
#include "game/AGoddardSlotSelect.h"
#include "game/TUnk801956C0.h"
#include "game/TUnk8019565C.h"
#include "game/TUnk80195C40.h"
#include "game/TUnk80195D0C.h"
#include "game/TUnk80196100.h"

// The fourth option.
extern TINT lbl_80195A14 __asm__("lbl_80195A14");

TUnk7F009F24::TUnk7F009F24(AFrontEndMainMenuState *a_pState)
    : TUnk7F00B270(a_pState, 5)
{
    m_iUnk08 = 2;
}

void Unk7F00A4D0(void *a_pData);

void TUnk7F009F24::Unk01()
{
    TUnk8019565C34 *pLook = TUnk8019565C::ms_pSingleton->m_pUnk34;
    TUnk7F20F818 oEntry;
    oEntry.m_pFont = TUnk801956C0::ms_pUnk801956C4;
    oEntry.m_pMaterial = Unk7F2AECAC("HighlightBarMenu");
    oEntry.m_uiColour = (TINT)(pLook->m_afColour[0] * 255.0f) << 24 |
                        (TINT)(pLook->m_afColour[1] * 255.0f) << 16 |
                        (TINT)(pLook->m_afColour[2] * 255.0f) << 8 | 0xFF;
    oEntry.m_wszOn = TUnk80196100::ms_pSingleton->GetString(0x156);
    oEntry.m_wszOff = TUnk80196100::ms_pSingleton->GetString(0x157);
    oEntry.m_fUnk20 = 450.0f;
    oEntry.m_fUnk24 = pLook->m_fUnk40;
    oEntry.m_fUnk28 = pLook->m_fUnk4C;
    oEntry.m_fUnk18 = pLook->m_fUnk44;
    oEntry.m_fUnk1C = pLook->m_fUnk48;

    TINT aiTexts[4] = { 0x109, 0x10A, 0x10C, 0x10D };
    for (TINT i = 0; i <= 3; i++) {
        m_aEntries[i].m_pScreen = this;
        m_aEntries[i].m_iIndex = i;
        oEntry.m_wszTitle = TUnk80196100::ms_pSingleton->GetString(aiTexts[i]);
        m_apToggles[i] = m_pMenu->Unk7F20F818(oEntry, TNULL, &m_aEntries[i]);
    }
    Unk7F00A1EC();

    m_pSelf = this;
    m_pMenu->Unk7F20F5DC(TUnk80196100::ms_pSingleton->GetString(0x167), Unk7F00A4D0, &m_pSelf, 0, -1.0f, -1.0f);
    m_pMenu->Unk7F20F970(-1, 0.0f, 0.0f, -1.0f, 50.0f);

    TUnk7F00B270::Unk01();
}

TUnk7F009F24::~TUnk7F009F24()
{
}

void TUnk7F009F24::Unk7F00A1EC()
{
    if (TUnk80195D0C::ms_bUnk80195D10) {
        m_apToggles[0]->Unk7F21130C(0, 0);
        m_aiOldValues[0] = 0;
    } else {
        m_apToggles[0]->Unk7F21130C(1, 0);
        m_aiOldValues[0] = 1;
    }
    if (lbl_80195A0C) {
        m_apToggles[1]->Unk7F21130C(0, 0);
        m_aiOldValues[1] = 0;
    } else {
        m_apToggles[1]->Unk7F21130C(1, 0);
        m_aiOldValues[1] = 1;
    }
    if (TUnk80195C40::ms_pSingleton->m_iUnk518) {
        m_apToggles[2]->Unk7F21130C(0, 0);
        m_aiOldValues[2] = 0;
    } else {
        m_apToggles[2]->Unk7F21130C(1, 0);
        m_aiOldValues[2] = 1;
    }
    if (lbl_80195A14) {
        m_apToggles[3]->Unk7F21130C(0, 0);
        m_aiOldValues[3] = 0;
    } else {
        m_apToggles[3]->Unk7F21130C(1, 0);
        m_aiOldValues[3] = 1;
    }
}

void TUnk7F009F24::Unk7F00A308()
{
    TUnk80195D0C::Unk7F1C5578(m_apToggles[0]->m_iValue == 0);
    lbl_80195A0C = m_apToggles[1]->m_iValue == 0;
    TUnk80195C40::ms_pSingleton->Unk7F1968F0(m_apToggles[2]->m_iValue == 0);
    lbl_80195A14 = m_apToggles[3]->m_iValue == 0;
}

void TUnk7F009F24::Unk02()
{
}

void TUnk7F009F24::Unk06(TFLOAT a_fDeltaTime)
{
    Unk7F00A308();

    if (m_pMenu->Unk7F20FE48(a_fDeltaTime) == 2)
        m_iUnk08 = 0;

    switch (m_iUnk08) {
    case 0:
        m_apToggles[0]->Unk7F21130C(m_aiOldValues[0], 0);
        m_apToggles[1]->Unk7F21130C(m_aiOldValues[1], 0);
        m_apToggles[2]->Unk7F21130C(m_aiOldValues[2], 0);
        m_apToggles[3]->Unk7F21130C(m_aiOldValues[3], 0);
        Unk7F00A308();
        SwitchTo(new TUnk7F00A9AC(m_pState));
        break;
    case 1:
        SwitchTo(new TUnk7F00A9AC(m_pState));
        break;
    }
}

void TUnk7F009F24::Unk08()
{
}

void TUnk7F009F24::Unk07()
{
}

TBOOL TUnk7F009F24::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    return m_pMenu->ProcessCommand(a_iCommand, a_pEvent);
}

// The leave entry's callback: a_pData is the screen's m_pSelf.
void Unk7F00A4D0(void *a_pData)
{
    (*static_cast<TUnk7F009F24 **>(a_pData))->m_iUnk08 = 1;
}
