// Unit 0x7F00BD3C-0x7F00C614: AMainMenuDialogState, the main menu's question
// dialog (include/game/AMainMenuDialogState.h).
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TPString8.h"
#include "toshi/TStringManager.h"
#include "game/AMainMenuDialogState.h"
#include "game/AApplication.h"
#include "game/AGoddardSaveState.h"
#include "game/AGoddardSlotSelect.h"
#include "game/ALoadingScreenState.h"
#include "game/T2GUIElement.h"
#include "toshi/T2Locale.h"
#include "toshi/TTextureFactory.h"
#include "game/ALocaleString.h"

AMainMenuDialogState::AMainMenuDialogState(TINT a_iText, TINT *a_pAnswer, TINT a_iNumAnswers, TBOOL a_bNoFirst)
    : m_iAnswer(2), m_pMenu(TNULL), m_pElement(TNULL), m_iStyle(3), m_iNumAnswers(a_iNumAnswers),
      m_pAnswer(a_pAnswer), m_iText(a_iText), m_pPanel(TNULL), m_bNoFirst(a_bNoFirst)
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
}

AMainMenuDialogState::~AMainMenuDialogState()
{
    if (m_pPanel) {
        m_pPanel->RemoveFromParent();
        delete m_pPanel;
        m_pPanel = TNULL;
    }

    if (m_pMenu)
        delete m_pMenu;

    if (m_pElement) {
        m_pElement->RemoveFromParent();
        delete m_pElement;
    }
}

void AMainMenuDialogState::Unk7F00C014()
{
}

void QuestionAnswer0Callback(void *a_pData);
void QuestionAnswer1Callback(void *a_pData);

void AMainMenuDialogState::OnInsertion()
{
    AFrontEndState::OnInsertion();
    Unk7F00C014();

    const TFLOAT fOffset = 0.0f;
    TFLOAT fWidth, fHeight;
    g_pT2GUI->m_pRootElement->GetDimensions(fWidth, fHeight);

    m_pPanel = new T2GUIRectangle();
    m_pPanel->Create(fWidth, fHeight);
    m_pPanel->SetAttachment(4, 4);
    m_pPanel->m_iColour = 0xFF;
    m_pPanel->Show();

    m_pSelf = this;

    TFLOAT fMenuWidth, fMenuHeight;
    m_pMenu->m_pHighlightBar->GetDimensions(fMenuWidth, fMenuHeight);
    m_strText.Copy(T2Locale::ms_pSingleton->GetString(m_iText));
    m_pMenu->AddTextEntry(m_strText.GetString(), TNULL, &m_pSelf, g_pMenuFont, -1.0f,
                         fMenuWidth * 0.6f);
    m_pMenu->SetEntryColour(0, -1, 1);

    if (m_iNumAnswers == 2) {
        if (m_bNoFirst) {
            m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_NO), QuestionAnswer1Callback, &m_pSelf, TNULL, -1.0f, -1.0f)
                ->SetEnabled(TTRUE);
            m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_YES), QuestionAnswer0Callback, &m_pSelf, TNULL, -1.0f, -1.0f)
                ->SetEnabled(TTRUE);
        } else {
            m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_YES), QuestionAnswer0Callback, &m_pSelf, TNULL, -1.0f, -1.0f)
                ->SetEnabled(TTRUE);
            m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_NO), QuestionAnswer1Callback, &m_pSelf, TNULL, -1.0f, -1.0f)
                ->SetEnabled(TTRUE);
        }
    } else {
        m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(ALocaleString::InputCommand_OK), QuestionAnswer0Callback, &m_pSelf, TNULL, -1.0f, -1.0f)
            ->SetEnabled(TTRUE);
    }

    m_pMenu->LayOut(-1, fOffset, fOffset, -1.0f, 50.0f);

    AInputMapManager::ms_pSingleton->PushInputMap(m_pInputMap);
    AButtonHintTexts oStyle;
    AButtonHintTexts *pStyle = &oStyle;
    GetMenuText(m_iStyle, pStyle);
    AButtonHintTexts oCopy = *pStyle;
    m_pMenu->SetScrollText(&oCopy);
    AInputMapManager::ms_pSingleton->PopInputMap();
}

void AMainMenuDialogState::OnRemoval()
{
    AFrontEndState::OnRemoval();
}

TBOOL AMainMenuDialogState::OnUpdate(TFLOAT a_fDeltaTime)
{
    m_pMenu->Update(a_fDeltaTime);

    // An answer was chosen: pass it on and remove the dialog.
    TINT iAnswer = m_iAnswer;
    switch (iAnswer) {
    case 0:
        ARenderer::ms_pSingleton->m_iDialogAnswered = 1;
        if (m_pAnswer)
            *m_pAnswer = iAnswer;
        RemoveSelf();
        return TTRUE;
    case 1:
        ARenderer::ms_pSingleton->m_iDialogAnswered = 1;
        if (m_pAnswer)
            *m_pAnswer = iAnswer;
        RemoveSelf();
        return TTRUE;
    }
    return AGameState::OnUpdate(a_fDeltaTime);
}

void AMainMenuDialogState::OnDeactivate()
{
    m_pElement->RemoveFromParent();
    m_pPanel->RemoveFromParent();
    AFrontEndState::OnDeactivate();
}

void AMainMenuDialogState::OnActivate()
{
    m_pPanel->RemoveFromParent();
    m_pElement->RemoveFromParent();
    T2GUIElement *pRoot = AGUISystem::ms_pSingleton->m_pRootElement;
    pRoot->AddChildTail(m_pPanel);
    pRoot->AddChildTail(m_pElement);
    AFrontEndState::OnActivate();
}

void AMainMenuDialogState::OnSuspend()
{
}

void AMainMenuDialogState::OnResume(AGameState *a_pPreviousState)
{
}

TBOOL AMainMenuDialogState::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pInputEvent)
{
    if ((m_bStateFlags & 1) == 0 || m_pMenu == TNULL)
        return TFALSE;
    return m_pMenu->ProcessCommand(a_iCommand, a_pInputEvent);
}

TBOOL AMainMenuDialogState::ProcessInput(const TInputInterface::InputEvent *a_pInputEvent)
{
    if ((m_bStateFlags & 1) == 0 || m_pMenu == TNULL)
        return TFALSE;
    return m_pMenu->ProcessInput(a_pInputEvent);
}

void AMainMenuDialogState::OnInputEvent(const TInputInterface::InputEvent *a_pInputEvent)
{
}

// The answers' callbacks: a_pData is the dialog's m_pSelf.
void QuestionAnswer0Callback(void *a_pData)
{
    (*static_cast<AMainMenuDialogState **>(a_pData))->m_iAnswer = 0;
}

void QuestionAnswer1Callback(void *a_pData)
{
    (*static_cast<AMainMenuDialogState **>(a_pData))->m_iAnswer = 1;
}
