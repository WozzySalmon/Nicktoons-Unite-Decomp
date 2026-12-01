// Unit 0x7F00BD3C-0x7F00C614: TUnk7F00BD3C, the main menu's question
// dialog (include/game/TUnk7F00BD3C.h).
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TPString8.h"
#include "toshi/TStringManager.h"
#include "game/TUnk7F00BD3C.h"
#include "game/AApplication.h"
#include "game/AGoddardSaveState.h"
#include "game/AGoddardSlotSelect.h"
#include "game/ALoadingScreenState.h"
#include "game/TUnkGUIElement.h"
#include "game/TUnk80196100.h"
#include "toshi/TTextureFactory.h"

TUnk7F00BD3C::TUnk7F00BD3C(TINT a_iText, TINT *a_pAnswer, TINT a_iNumAnswers, TBOOL a_bNoFirst)
    : m_iAnswer(2), m_pMenu(TNULL), m_pElement(TNULL), m_iStyle(3), m_iNumAnswers(a_iNumAnswers),
      m_pAnswer(a_pAnswer), m_iText(a_iText), m_pPanel(TNULL), m_bNoFirst(a_bNoFirst)
{

    void *pInputMap = TUnk801956AC::ms_pSingleton->GetInputMap(
        TPString8::Create(TUnk80196050::GetTPString8Pool(), "FrontEndInputMap"));
    m_pInputMap = pInputMap;

    // The text and the answers.
    TINT iNumItems = a_iNumAnswers + 1;
    if (iNumItems > 0) {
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

        m_pMenu = new TUnk7F20EFA4(iNumItems, m_pElement, 4, 4, 0xFF, -1, 10.0f, fWidth, fHeight);
        m_pMenu->Unk7F20F5D0(0.9f, fScale);
    }
}

TUnk7F00BD3C::~TUnk7F00BD3C()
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

void TUnk7F00BD3C::Unk7F00C014()
{
}

void Unk7F00C5F4(void *a_pData);
void Unk7F00C604(void *a_pData);

void TUnk7F00BD3C::OnInsertion()
{
    AFrontEndState::OnInsertion();
    Unk7F00C014();

    const TFLOAT fOffset = 0.0f;
    TFLOAT fWidth, fHeight;
    lbl_80196140->m_pRootElement->GetDimensions(fWidth, fHeight);

    m_pPanel = new TUnk7F2AE5C0();
    m_pPanel->Unk7F2AE640(fWidth, fHeight);
    m_pPanel->SetAttachment(4, 4);
    m_pPanel->m_iUnk3C = 0xFF;
    m_pPanel->Show();

    m_pSelf = this;

    TFLOAT fMenuWidth, fMenuHeight;
    m_pMenu->m_pUnkC->GetDimensions(fMenuWidth, fMenuHeight);
    m_strText.Copy(TUnk80196100::ms_pSingleton->GetString(m_iText));
    m_pMenu->Unk7F20F5DC(m_strText.GetString(), TNULL, &m_pSelf, TUnk801956C0::ms_pSingleton, -1.0f,
                         fMenuWidth * 0.6f);
    m_pMenu->Unk7F210164(0, -1, 1);

    if (m_iNumAnswers == 2) {
        if (m_bNoFirst) {
            m_pMenu->Unk7F20F5DC(TUnk80196100::ms_pSingleton->GetString(0x157), Unk7F00C604, &m_pSelf, TNULL, -1.0f, -1.0f)
                ->SetEnabled(TTRUE);
            m_pMenu->Unk7F20F5DC(TUnk80196100::ms_pSingleton->GetString(0x156), Unk7F00C5F4, &m_pSelf, TNULL, -1.0f, -1.0f)
                ->SetEnabled(TTRUE);
        } else {
            m_pMenu->Unk7F20F5DC(TUnk80196100::ms_pSingleton->GetString(0x156), Unk7F00C5F4, &m_pSelf, TNULL, -1.0f, -1.0f)
                ->SetEnabled(TTRUE);
            m_pMenu->Unk7F20F5DC(TUnk80196100::ms_pSingleton->GetString(0x157), Unk7F00C604, &m_pSelf, TNULL, -1.0f, -1.0f)
                ->SetEnabled(TTRUE);
        }
    } else {
        m_pMenu->Unk7F20F5DC(TUnk80196100::ms_pSingleton->GetString(0), Unk7F00C5F4, &m_pSelf, TNULL, -1.0f, -1.0f)
            ->SetEnabled(TTRUE);
    }

    m_pMenu->Unk7F20F970(-1, fOffset, fOffset, -1.0f, 50.0f);

    TUnk801956AC::ms_pSingleton->Unk7F02D464(m_pInputMap);
    TUnk7F2103A4 oStyle;
    TUnk7F2103A4 *pStyle = &oStyle;
    pStyle->m_iUnk00 = 0;
    Unk7F2039CC(m_iStyle, &pStyle->m_iUnk00);
    TUnk7F2103A4 oCopy = *pStyle;
    m_pMenu->Unk7F2103A4(&oCopy);
    TUnk801956AC::ms_pSingleton->Unk7F02D4A8();
}

void TUnk7F00BD3C::OnRemoval()
{
    AFrontEndState::OnRemoval();
}

TBOOL TUnk7F00BD3C::OnUpdate(TFLOAT a_fDeltaTime)
{
    m_pMenu->Unk7F20FE48(a_fDeltaTime);

    // An answer was chosen: pass it on and remove the dialog.
    TINT iAnswer = m_iAnswer;
    switch (iAnswer) {
    case 0:
        TUnk7F055728::ms_pSingleton->m_iUnk58 = 1;
        if (m_pAnswer)
            *m_pAnswer = iAnswer;
        Unk7F0111E8();
        return TTRUE;
    case 1:
        TUnk7F055728::ms_pSingleton->m_iUnk58 = 1;
        if (m_pAnswer)
            *m_pAnswer = iAnswer;
        Unk7F0111E8();
        return TTRUE;
    }
    return AGameState::OnUpdate(a_fDeltaTime);
}

void TUnk7F00BD3C::OnDeactivate()
{
    m_pElement->RemoveFromParent();
    m_pPanel->RemoveFromParent();
    AFrontEndState::OnDeactivate();
}

void TUnk7F00BD3C::OnActivate()
{
    m_pPanel->RemoveFromParent();
    m_pElement->RemoveFromParent();
    TUnkGUIElement *pRoot = TUnk801956D8::ms_pSingleton->GetRootElement();
    pRoot->AddChildTail(m_pPanel);
    pRoot->AddChildTail(m_pElement);
    AFrontEndState::OnActivate();
}

void TUnk7F00BD3C::OnSuspend()
{
}

void TUnk7F00BD3C::OnResume(AGameState *a_pPreviousState)
{
}

TBOOL TUnk7F00BD3C::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pInputEvent)
{
    if ((m_bUnk50 & 1) == 0 || m_pMenu == TNULL)
        return TFALSE;
    return m_pMenu->ProcessCommand(a_iCommand, a_pInputEvent);
}

TBOOL TUnk7F00BD3C::ProcessInput(const TInputInterface::InputEvent *a_pInputEvent)
{
    if ((m_bUnk50 & 1) == 0 || m_pMenu == TNULL)
        return TFALSE;
    return m_pMenu->ProcessInput(a_pInputEvent);
}

void TUnk7F00BD3C::Unk4(const TInputInterface::InputEvent *a_pInputEvent)
{
}

// The answers' callbacks: a_pData is the dialog's m_pSelf.
void Unk7F00C5F4(void *a_pData)
{
    (*static_cast<TUnk7F00BD3C **>(a_pData))->m_iAnswer = 0;
}

void Unk7F00C604(void *a_pData)
{
    (*static_cast<TUnk7F00BD3C **>(a_pData))->m_iAnswer = 1;
}
