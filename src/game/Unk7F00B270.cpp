// Unit 0x7F00B270-0x7F00B874: TUnk7F00B270, the base of the front end's
// menu screens (include/game/TUnk7F00B270.h). The screens are the source
// files around it, up to game/AGameLoader.cpp.
#include <new>
#include "toshi/TRenderName.h"
#include "game/TUnk7F00B270.h"
#include "game/AFrontEndMainMenuState.h"
#include "game/AGoddardSaveState.h"
#include "game/AGoddardSlotSelect.h"
#include "game/TUnk801956D8.h"
#include "game/TUnk8019565C.h"
#include "game/TUnk80195710.h"
#include "game/TUnkGUIElement.h"

TUnk7F00B270::TUnk7F00B270(AFrontEndMainMenuState *a_pState, TINT a_iNumItems)
{
    m_pState = a_pState;
    m_iUnk08 = -1;
    m_pMenu = TNULL;
    m_pElement = TNULL;
    m_iUnk10 = 2;

    if (a_iNumItems != 0) {
        TFLOAT fWidth, fHeight;
        const TFLOAT fScale = 1.0f;
        TUnkGUIElement *pRoot = TUnk801956D8::ms_pSingleton->GetRootElement();
        pRoot->GetDimensions(fWidth, fHeight);

        TUnkGUIElement *pElement = new TUnkGUIElement();
        m_pElement = pElement;
        pElement->m_iUnk2C = 4;
        pElement->m_iUnk30 = 4;
        m_pElement->SetDimensions(fWidth, fHeight);
        pRoot->AddChildHead(m_pElement);

        m_pMenu = new TUnk7F20EFA4(a_iNumItems, m_pElement, 4, 4, 0xFF, -1, 10.0f, fWidth, fHeight);
        m_pMenu->Unk7F20F5D0(0.9f, fScale);
    }
}

TUnk7F00B270::~TUnk7F00B270()
{
    if (m_pMenu)
        delete m_pMenu;

    if (m_pElement) {
        m_pElement->RemoveFromParent();
        delete m_pElement;
    }
}

void TUnk7F00B270::Unk7F00B460(TINT a_iNumItems)
{
    if (m_pMenu)
        delete m_pMenu;

    TFLOAT fWidth, fHeight;
    const TFLOAT fScale = 1.0f;
    TUnk801956D8::ms_pSingleton->GetRootElement()->GetDimensions(fWidth, fHeight);

    m_pMenu = new TUnk7F20EFA4(a_iNumItems, m_pElement, 4, 4, 0xFF, -1, 10.0f, fWidth, fHeight);
    m_pMenu->Unk7F20F5D0(0.9f, fScale);
    m_pMenu->m_iUnk6C = 0;
}

void TUnk7F00B270::SwitchTo(TUnk7F00B270 *a_pNext)
{
    m_pState->SetMenu(a_pNext);
    Unk02();
    delete this;
}

TBOOL TUnk7F00B270::ProcessInput(const TInputInterface::InputEvent *a_pEvent)
{
    return m_pMenu == TNULL ? TFALSE : m_pMenu->ProcessInput(a_pEvent);
}

void TUnk7F00B270::Unk01()
{
    if (m_pMenu->m_pUnk38 != TNULL) {
        TUnk8019565C2C *pColours = TUnk8019565C::ms_pSingleton->m_pUnk2C;
        m_pMenu->m_pUnk38->SetColourB((TINT)(pColours->m_afUnk2C[0] * 255.0f) << 24 |
                                     (TINT)(pColours->m_afUnk2C[1] * 255.0f) << 16 |
                                     (TINT)(pColours->m_afUnk2C[2] * 255.0f) << 8 | 0xFF);
    }

    TUnkGUIElement *pBar = m_pMenu->m_pUnk2C;
    if (pBar != TNULL) {
        TUnk8019565C2C *pColours = TUnk8019565C::ms_pSingleton->m_pUnk2C;
        pBar->m_iUnk3C = (TINT)(pColours->m_afUnk38[0] * 255.0f) << 24 |
                         (TINT)(pColours->m_afUnk38[1] * 255.0f) << 16 |
                         (TINT)(pColours->m_afUnk38[2] * 255.0f) << 8 | 0xFF;
    }

    if (Unk11()) {
        TUnk7F2103A4 oData;
        TUnk7F2103A4 *pData = &oData;
        TUnk801956AC::ms_pSingleton->Unk7F02D464(m_pState->m_pInputMap);
        pData->m_iUnk00 = 0;
        Unk7F2039CC(m_iUnk10, &pData->m_iUnk00);
        TUnk7F2103A4 oCopy = *pData;
        m_pMenu->Unk7F2103A4(&oCopy);
        TUnk801956AC::ms_pSingleton->Unk7F02D4A8();
    }
}

void TUnk7F00B270::Unk7F00B7E4(TINT a_iOn)
{
    TUnk80195710 *pMusic = TUnk80195710::ms_pSingleton;
    if (a_iOn == 1) {
        if (!pMusic->Unk7F03A6AC(0x2A)) {
            pMusic->Unk7F03A780();
            pMusic->Unk7F03A21C(0x2A, 1.0f, -1.0f);
        }
    } else {
        pMusic->Unk7F03A780();
    }
}

void TUnk7F00B270::Unk05(const TInputInterface::InputEvent *a_pEvent)
{
}

TBOOL TUnk7F00B270::Unk09()
{
    return TFALSE;
}

void TUnk7F00B270::Unk10(TINT a_iUnk)
{
    m_iUnk08 = a_iUnk;
}

TBOOL TUnk7F00B270::Unk11()
{
    return TTRUE;
}
