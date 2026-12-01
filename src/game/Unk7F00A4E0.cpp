// Unit 0x7F00A4E0-0x7F00A9AC: the credits (TUnk7F00A524,
// include/game/TUnk7F00B270.h) and the iterator over their line styles.
#include <new>
#include "game/TUnk7F00B270.h"
#include "game/AFrontEndMainMenuState.h"
#include "game/TUnk7F202744.h"
#include "game/TUnk801956C0.h"
#include "game/TUnk801956D8.h"
#include "game/TUnk80195710.h"
#include "game/TUnk80196100.h"
#include "game/TUnkGUIElement.h"
#include "toshi/TRenderName.h"

// The style (TUnk7F00A524::m_aStyles) of each of the 251 credit lines. It
// is global: as a file static it would come after the vtable in .rodata.
const TINT TUnk7F00A4E0::ms_aiStyles[TUnk7F00A4E0::NUM_LINES] = {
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

TUnk7F00A4E0::TUnk7F00A4E0()
{
    m_iIndex = 0;
}

const TINT *TUnk7F00A4E0::Next()
{
    return &ms_aiStyles[m_iIndex++];
}

TBOOL TUnk7F00A4E0::IsDone()
{
    return m_iIndex == NUM_LINES;
}

TUnk7F00A524::TUnk7F00A524(AFrontEndMainMenuState *a_pState, TBOOL a_bToFirst)
    : TUnk7F00B270(a_pState, 0), m_iLine(0)
{
    m_iText = 0x425;
    m_bToFirst = a_bToFirst;
    m_iUnk08 = 1;

    for (TINT i = 19; i >= 0; i--)
        m_apLines[i] = TNULL;

    m_aStyles[0].m_pFont = TUnk801956C0::ms_pUnk801956CC;
    m_aStyles[0].m_fSpacing = 30.0f;
    m_aStyles[1].m_pFont = TUnk801956C0::ms_pUnk801956C4;
    m_aStyles[1].m_fSpacing = 15.0f;
    m_aStyles[2].m_pFont = TUnk801956C0::ms_pSingleton;
    m_aStyles[2].m_fSpacing = 0.0f;
}

TUnk7F00A524::~TUnk7F00A524()
{
}

void TUnk7F00A524::Unk01()
{
    TFLOAT fWidth, fHeight;
    lbl_80196140->m_pRootElement->GetDimensions(fWidth, fHeight);

    TUnkGUIElement *pRoot = TUnk801956D8::ms_pSingleton->GetRootElement();
    TFLOAT fRootWidth, fRootHeight;
    pRoot->GetDimensions(fRootWidth, fRootHeight);

    for (TINT i = 0; i < 20; i++) {
        m_apLines[i] = new TUnk7F202744(fRootWidth, fHeight);
        pRoot->AddChildTail(m_apLines[i]);
    }

    TINT iStyle = *m_oStyles.Next();
    m_apLines[m_iLine]->SetText(TUnk80196100::ms_pSingleton->GetString(m_iText), m_aStyles[iStyle].m_pFont, m_aStyles[iStyle].m_fSpacing);

    TUnk80195710::ms_pSingleton->Unk7F03A780();
    TUnk80195710::ms_pSingleton->Unk7F03A21C(0x28, 1.0f, 1.0f);
}

void TUnk7F00A524::Unk02()
{
    for (TINT i = 0; i < 20; i++) {
        if (m_apLines[i])
            delete m_apLines[i];
        m_apLines[i] = TNULL;
    }
}

void TUnk7F00A524::Unk08()
{
}

void TUnk7F00A524::Unk07()
{
}

TBOOL TUnk7F00A524::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    if (a_pEvent->m_eEventType != TInputInterface::EVENT_TYPE_GONE_DOWN)
        return TFALSE;

    if (a_iCommand == 1 || a_iCommand == 7) {
        m_iUnk08 = 0;
        return TTRUE;
    }

    return TFALSE;
}

void TUnk7F00A524::Unk7F00A7E0()
{
    Unk7F00B7E4(1);

    if (m_bToFirst)
        SwitchTo(new TUnk7F00B874(m_pState));
    else
        SwitchTo(new TUnk7F00ACE8(m_pState));
}

void TUnk7F00A524::Unk06(TFLOAT a_fDeltaTime)
{
    if (m_iUnk08 == 0) {
        Unk7F00A7E0();
        return;
    }

    if (m_oStyles.IsDone()) {
        if (!m_apLines[m_iLine]->IsVisible())
            Unk7F00A7E0();
    } else if (m_apLines[m_iLine]->Unk7F2029B8()) {
        m_iLine = (m_iLine + 1) % 20;
        TINT iStyle = *m_oStyles.Next();
        m_apLines[m_iLine]->SetText(TUnk80196100::ms_pSingleton->GetString(++m_iText), m_aStyles[iStyle].m_pFont, m_aStyles[iStyle].m_fSpacing);
    }
}
