// Unit 0x7F00E174-0x7F00E458: TUnk7F00E174, the main menu's concept-art
// gallery (include/game/AMainMenuScreen.h). Its .rodata has no "[ERROR]"
// string after "bad_alloc", so it doesn't include toshi/TRenderName.h.
#include <new>
#include "game/AMainMenuScreen.h"
#include "game/AFrontEndMainMenuState.h"
#include "game/AGoddardSaveState.h"
#include "game/AGUIMenu.h"
#include "game/AButtonHintRow.h"
#include "game/TUnk801956D8.h"
#include "game/AHudData.h"
#include "game/AMusicManager.h"

TUnk7F00E174::TUnk7F00E174(AFrontEndMainMenuState *a_pState)
    : AGalleryScreen(a_pState, 0x107, 50, "bkg_Concept")
{
    TUnk801956AC::ms_pSingleton->Unk7F02D464(m_pState->m_pInputMap);
    AButtonHintTexts oText;
    AButtonHintTexts *pText = &oText;
    GetMenuText(5, pText);
    CreateCaption(*pText);
    TUnk801956AC::ms_pSingleton->Unk7F02D4A8();

    AMusicManager::ms_pSingleton->Stop();
    AMusicManager::ms_pSingleton->Play(0x29, 1.0f, 1.0f);
}

TUnk7F00E174::~TUnk7F00E174()
{
    SetMenuMusic(1);

    if (m_pCaption) {
        m_pCaption->RemoveFromParent();
        if (m_pCaption)
            delete m_pCaption;
        m_pCaption = TNULL;
    }
}

void TUnk7F00E174::Update(TFLOAT a_fDeltaTime)
{
    if (m_iUnk08 == 0)
        SwitchTo(new TUnk7F00A9AC(m_pState));
}

void TUnk7F00E174::CreateCaption(AButtonHintTexts a_oText)
{
    T2GUIElement *pRoot = TUnk801956D8::ms_pSingleton->GetRootElement();
    AButtonHintRow *pCaption = new AButtonHintRow(a_oText, AHudData::ms_pSingleton->m_pUnk2C->m_fUnk1C);
    m_pCaption = pCaption;
    pCaption->m_iUnk2C = 7;
    pCaption->m_iUnk30 = 7;
    pRoot->AddChildTail(m_pCaption);
}
