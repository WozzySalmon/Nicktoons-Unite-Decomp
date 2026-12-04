// Unit 0x7F0147DC-0x7F014F30 (the second file of the old
// game/Unk7F014118.cpp): TUnk7F0147DC, a question dialog state
// (include/game/TUnk7F0147DC.h). Its code is game/Unk7F00BD3C.cpp's
// without the dark panel.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TPString8.h"
#include "toshi/TStringManager.h"
#include "game/TUnk7F0147DC.h"
#include "game/AApplication.h"
#include "game/AGoddardSaveState.h"
#include "game/AGoddardSlotSelect.h"
#include "game/TUnkGUIElement.h"
#include "game/TUnk801956D8.h"
#include "toshi/T2Locale.h"

TUnk7F0147DC::TUnk7F0147DC(TINT a_iText, TINT *a_pAnswer, TINT a_iNumAnswers, TINT a_iUnk84)
    : m_iAnswer(2), m_pMenu(TNULL), m_pElement(TNULL), m_iStyle(3), m_iNumAnswers(a_iNumAnswers),
      m_pAnswer(a_pAnswer), m_iText(a_iText), m_iUnk84(a_iUnk84)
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

    if (m_pAnswer)
        *m_pAnswer = 2;
}

TUnk7F0147DC::~TUnk7F0147DC()
{
    if (m_pMenu)
        delete m_pMenu;

    if (m_pElement) {
        m_pElement->RemoveFromParent();
        delete m_pElement;
    }
}

void TUnk7F0147DC::Unk7F014A7C()
{
}

void Unk7F014F10(void *a_pData);
void Unk7F014F20(void *a_pData);

void TUnk7F0147DC::OnInsertion()
{
    AGameState::OnInsertion();
    Unk7F014A7C();

    TFLOAT fWidth, fHeight;
    lbl_80196140->m_pRootElement->GetDimensions(fWidth, fHeight);

    m_pSelf = this;

    TFLOAT fMenuWidth, fMenuHeight;
    m_pMenu->m_pUnkC->GetDimensions(fMenuWidth, fMenuHeight);
    m_strText.Copy(T2Locale::ms_pSingleton->GetString(m_iText));
    m_pMenu->Unk7F20F5DC(m_strText.GetString(), TNULL, &m_pSelf, TUnk801956C0::ms_pSingleton, -1.0f,
                         fMenuWidth * 0.6f);
    m_pMenu->Unk7F210164(0, -1, 1);

    if (m_iNumAnswers == 2) {
        m_pMenu->Unk7F20F5DC(T2Locale::ms_pSingleton->GetString(0x156), Unk7F014F10, &m_pSelf, TNULL, -1.0f, -1.0f)
            ->SetEnabled(TTRUE);
        m_pMenu->Unk7F20F5DC(T2Locale::ms_pSingleton->GetString(0x157), Unk7F014F20, &m_pSelf, TNULL, -1.0f, -1.0f)
            ->SetEnabled(TTRUE);
    } else {
        m_pMenu->Unk7F20F5DC(T2Locale::ms_pSingleton->GetString(0), Unk7F014F10, &m_pSelf, TNULL, -1.0f, -1.0f)
            ->SetEnabled(TTRUE);
    }

    m_pMenu->Unk7F20F970(m_iUnk84 + 1, 0.0f, 0.0f, -1.0f, 50.0f);

    TUnk801956AC::ms_pSingleton->Unk7F02D464(m_pInputMap);
    TUnk7F2103A4 oStyle;
    TUnk7F2103A4 *pStyle = &oStyle;
    pStyle->m_iUnk00 = 0;
    Unk7F2039CC(m_iStyle, &pStyle->m_iUnk00);
    TUnk7F2103A4 oCopy = *pStyle;
    m_pMenu->Unk7F2103A4(&oCopy);
    TUnk801956AC::ms_pSingleton->Unk7F02D4A8();
}

void TUnk7F0147DC::OnRemoval()
{
    AGameState::OnRemoval();
}

TBOOL TUnk7F0147DC::OnUpdate(TFLOAT a_fDeltaTime)
{
    m_pMenu->Unk7F20FE48(a_fDeltaTime);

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

void TUnk7F0147DC::OnDeactivate()
{
    m_pElement->RemoveFromParent();
    AGameState::OnDeactivate();
}

void TUnk7F0147DC::OnActivate()
{
    m_pElement->RemoveFromParent();
    TUnk801956D8::ms_pSingleton->GetRootElement()->AddChildTail(m_pElement);
    AGameState::OnActivate();
}

TBOOL TUnk7F0147DC::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pInputEvent)
{
    if (m_pMenu)
        m_pMenu->ProcessCommand(a_iCommand, a_pInputEvent);
    return TTRUE;
}

TBOOL TUnk7F0147DC::ProcessInput(const TInputInterface::InputEvent *a_pInputEvent)
{
    if (m_pMenu)
        m_pMenu->ProcessInput(a_pInputEvent);
    return TTRUE;
}

// The answers' callbacks: a_pData is the dialog's m_pSelf.
void Unk7F014F10(void *a_pData)
{
    (*static_cast<TUnk7F0147DC **>(a_pData))->m_iAnswer = 0;
}

void Unk7F014F20(void *a_pData)
{
    (*static_cast<TUnk7F0147DC **>(a_pData))->m_iAnswer = 1;
}
