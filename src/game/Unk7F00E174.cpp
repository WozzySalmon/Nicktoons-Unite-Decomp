// Unit 0x7F00E174-0x7F00E458: TUnk7F00E174, the main menu's concept-art
// gallery (include/game/TUnk7F00B270.h). Its .rodata has no "[ERROR]"
// string after "bad_alloc", so it doesn't include toshi/TRenderName.h.
#include <new>
#include "game/TUnk7F00B270.h"
#include "game/AFrontEndMainMenuState.h"
#include "game/AGoddardSaveState.h"
#include "game/AGoddardSlotSelect.h"
#include "game/TUnk7F2034D0.h"
#include "game/TUnk801956D8.h"
#include "game/TUnk8019565C.h"
#include "game/TUnk80195710.h"

TUnk7F00E174::TUnk7F00E174(AFrontEndMainMenuState *a_pState)
    : TUnk7F00E458(a_pState, 0x107, 50, "bkg_Concept")
{
    TUnk801956AC::ms_pSingleton->Unk7F02D464(m_pState->m_pInputMap);
    TUnk7F2103A4 oText;
    TUnk7F2103A4 *pText = &oText;
    pText->m_iUnk00 = 0;
    Unk7F2039CC(5, &pText->m_iUnk00);
    Unk7F00E374(*pText);
    TUnk801956AC::ms_pSingleton->Unk7F02D4A8();

    TUnk80195710::ms_pSingleton->Unk7F03A780();
    TUnk80195710::ms_pSingleton->Unk7F03A21C(0x29, 1.0f, 1.0f);
}

TUnk7F00E174::~TUnk7F00E174()
{
    Unk7F00B7E4(1);

    if (m_pCaption) {
        m_pCaption->RemoveFromParent();
        if (m_pCaption)
            delete m_pCaption;
        m_pCaption = TNULL;
    }
}

void TUnk7F00E174::Unk06(TFLOAT a_fDeltaTime)
{
    if (m_iUnk08 == 0)
        SwitchTo(new TUnk7F00A9AC(m_pState));
}

void TUnk7F00E174::Unk7F00E374(TUnk7F2103A4 a_oText)
{
    TUnkGUIElement *pRoot = TUnk801956D8::ms_pSingleton->GetRootElement();
    TUnk7F2034D0 *pCaption = new TUnk7F2034D0(a_oText, TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk1C);
    m_pCaption = pCaption;
    pCaption->m_iUnk2C = 7;
    pCaption->m_iUnk30 = 7;
    pRoot->AddChildTail(m_pCaption);
}
