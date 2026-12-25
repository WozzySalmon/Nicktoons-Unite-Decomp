// Unit 0x7F00E174-0x7F00E458: AConceptArtScreen, the main menu's concept-art
// gallery (include/game/AMainMenuScreen.h). Its .rodata has no "[ERROR]"
// string after "bad_alloc", so it doesn't include toshi/TRenderName.h.
#include <new>
#include "game/AMainMenuScreen.h"
#include "game/AFrontEndMainMenuState.h"
#include "game/AGoddardSaveState.h"
#include "game/AGUIMenu.h"
#include "game/AButtonHintRow.h"
#include "game/AGUISystemView.h"
#include "game/AHudData.h"
#include "game/AMusicManager.h"

AConceptArtScreen::AConceptArtScreen(AFrontEndMainMenuState *a_pState)
    : AGalleryScreen(a_pState, 0x107, 50, "bkg_Concept")
{
    AInputMapManagerView::ms_pSingleton->PushInputMap(m_pState->m_pInputMap);
    AButtonHintTexts oText;
    AButtonHintTexts *pText = &oText;
    GetMenuText(5, pText);
    CreateCaption(*pText);
    AInputMapManagerView::ms_pSingleton->PopInputMap();

    AMusicManager::ms_pSingleton->Stop();
    AMusicManager::ms_pSingleton->Play(0x29, 1.0f, 1.0f);
}

AConceptArtScreen::~AConceptArtScreen()
{
    SetMenuMusic(1);

    if (m_pCaption) {
        m_pCaption->RemoveFromParent();
        if (m_pCaption)
            delete m_pCaption;
        m_pCaption = TNULL;
    }
}

void AConceptArtScreen::Update(TFLOAT a_fDeltaTime)
{
    if (m_iStep == 0)
        SwitchTo(new AUnlocksScreen(m_pState));
}

void AConceptArtScreen::CreateCaption(AButtonHintTexts a_oText)
{
    T2GUIElement *pRoot = AGUISystemView::ms_pSingleton->GetRootElement();
    AButtonHintRow *pCaption = new AButtonHintRow(a_oText, AHudData::ms_pSingleton->m_pMenu->m_fHintScale);
    m_pCaption = pCaption;
    pCaption->m_iAnchor = 7;
    pCaption->m_iPivot = 7;
    pRoot->AddChildTail(m_pCaption);
}
