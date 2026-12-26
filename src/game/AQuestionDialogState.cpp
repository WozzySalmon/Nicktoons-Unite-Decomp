// Unit 0x7F0147DC-0x7F014F30 (the second file of the old
// game/AModelViewState.cpp): AQuestionDialogState, a question dialog state
// (include/game/AQuestionDialogState.h). Its code is game/AMainMenuDialogState.cpp's
// without the dark panel.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TPString8.h"
#include "toshi/TStringManager.h"
#include "game/AQuestionDialogState.h"
#include "game/AApplication.h"
#include "game/AGoddardSaveState.h"
#include "game/AGoddardSlotSelect.h"
#include "game/T2GUIElement.h"
#include "game/AGUISystem.h"
#include "toshi/T2Locale.h"
#include "game/ALocaleString.h"

AQuestionDialogState::AQuestionDialogState(TINT a_iText, TINT *a_pAnswer, TINT a_iNumAnswers, TINT a_iDefaultEntry)
    : m_iAnswer(2), m_pMenu(TNULL), m_pElement(TNULL), m_iStyle(3), m_iNumAnswers(a_iNumAnswers),
      m_pAnswer(a_pAnswer), m_iText(a_iText), m_iDefaultEntry(a_iDefaultEntry)
{
    AInputMap *pInputMap = AInputMapManager::ms_pSingleton->FindMap(
        TPString8::Create(TStringPools::GetTPString8Pool(), "FrontEndInputMap"));
    m_pInputMap = pInputMap;

    // The text and the answers.
    TINT iNumItems = a_iNumAnswers + 1;
    if (iNumItems > 0) {
        TFLOAT fWidth, fHeight;
        const TFLOAT fScale = 1.0f;
        T2GUIElement *pRoot = AGUISystem::ms_pSingleton->m_pRootElement;
        pRoot->GetDimensions(fWidth, fHeight);

        T2GUIElement *pElement = new T2GUIElement();
        m_pElement = pElement;
        pElement->m_iAnchor = 4;
        pElement->m_iPivot = 4;
        m_pElement->SetDimensions(fWidth, fHeight);
        pRoot->AddChildHead(m_pElement);

        m_pMenu = new AGUIMenu(iNumItems, m_pElement, 4, 4, 0xFF, -1, 10.0f, fWidth, fHeight);
        m_pMenu->SetMargins(0.9f, fScale);
    }

    if (m_pAnswer)
        *m_pAnswer = 2;
}

AQuestionDialogState::~AQuestionDialogState()
{
    if (m_pMenu)
        delete m_pMenu;

    if (m_pElement) {
        m_pElement->RemoveFromParent();
        delete m_pElement;
    }
}

void AQuestionDialogState::Unk7F014A7C()
{
}

void Answer0Callback(void *a_pData);
void Answer1Callback(void *a_pData);

void AQuestionDialogState::OnInsertion()
{
    AGameState::OnInsertion();
    Unk7F014A7C();

    TFLOAT fWidth, fHeight;
    g_pT2GUI->m_pRootElement->GetDimensions(fWidth, fHeight);

    m_pSelf = this;

    TFLOAT fMenuWidth, fMenuHeight;
    m_pMenu->m_pHighlightBar->GetDimensions(fMenuWidth, fMenuHeight);
    m_strText.Copy(T2Locale::ms_pSingleton->GetString(m_iText));
    m_pMenu->AddTextEntry(m_strText.GetString(), TNULL, &m_pSelf, g_pMenuFont, -1.0f,
                         fMenuWidth * 0.6f);
    m_pMenu->SetEntryColour(0, -1, 1);

    if (m_iNumAnswers == 2) {
        m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_YES), Answer0Callback, &m_pSelf, TNULL, -1.0f, -1.0f)
            ->SetEnabled(TTRUE);
        m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_NO), Answer1Callback, &m_pSelf, TNULL, -1.0f, -1.0f)
            ->SetEnabled(TTRUE);
    } else {
        m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(ALocaleString::InputCommand_OK), Answer0Callback, &m_pSelf, TNULL, -1.0f, -1.0f)
            ->SetEnabled(TTRUE);
    }

    m_pMenu->LayOut(m_iDefaultEntry + 1, 0.0f, 0.0f, -1.0f, 50.0f);

    AInputMapManager::ms_pSingleton->PushInputMap(m_pInputMap);
    AButtonHintTexts oStyle;
    AButtonHintTexts *pStyle = &oStyle;
    GetMenuText(m_iStyle, pStyle);
    AButtonHintTexts oCopy = *pStyle;
    m_pMenu->SetScrollText(&oCopy);
    AInputMapManager::ms_pSingleton->PopInputMap();
}

void AQuestionDialogState::OnRemoval()
{
    AGameState::OnRemoval();
}

TBOOL AQuestionDialogState::OnUpdate(TFLOAT a_fDeltaTime)
{
    m_pMenu->Update(a_fDeltaTime);

    // An answer was chosen: pass it on and have the owner remove the dialog.
    TINT iAnswer = m_iAnswer;
    switch (iAnswer) {
    case 0:
        if (m_pAnswer)
            *m_pAnswer = iAnswer;
        m_pOwnerState->RemoveChildState(this);
        return TFALSE;
    case 1:
        if (m_pAnswer)
            *m_pAnswer = iAnswer;
        m_pOwnerState->RemoveChildState(this);
        return TFALSE;
    }
    return AGameState::OnUpdate(a_fDeltaTime);
}

void AQuestionDialogState::OnDeactivate()
{
    m_pElement->RemoveFromParent();
    AGameState::OnDeactivate();
}

void AQuestionDialogState::OnActivate()
{
    m_pElement->RemoveFromParent();
    AGUISystem::ms_pSingleton->m_pRootElement->AddChildTail(m_pElement);
    AGameState::OnActivate();
}

TBOOL AQuestionDialogState::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pInputEvent)
{
    if (m_pMenu)
        m_pMenu->ProcessCommand(a_iCommand, a_pInputEvent);
    return TTRUE;
}

TBOOL AQuestionDialogState::ProcessInput(const TInputInterface::InputEvent *a_pInputEvent)
{
    if (m_pMenu)
        m_pMenu->ProcessInput(a_pInputEvent);
    return TTRUE;
}

// The answers' callbacks: a_pData is the dialog's m_pSelf.
void Answer0Callback(void *a_pData)
{
    (*static_cast<AQuestionDialogState **>(a_pData))->m_iAnswer = 0;
}

void Answer1Callback(void *a_pData)
{
    (*static_cast<AQuestionDialogState **>(a_pData))->m_iAnswer = 1;
}
