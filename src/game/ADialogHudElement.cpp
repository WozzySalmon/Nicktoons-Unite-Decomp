// Unit 0x7F014F30-0x7F015224 (the third file of the old
// game/AModelViewState.cpp): ADialogHudElement (include/game/ADialogHudElement.h).
#include <new>
#include "game/ADialogHudElement.h"
#include "game/AGUISystem.h"
#include "toshi/TGUIWidget.h"

TDEFINE_CLASS_NORUNTIME(ADialogHudElement, AHudElement, 0x10000, 1);

ADialogHudElement::~ADialogHudElement()
{
    if (m_pDialog)
        delete m_pDialog;
}

TBOOL ADialogHudElement::OnAttach()
{
    AGUISystem::GetSingleton()->ShowDialog(m_pDialog, TFALSE);
    m_pDialog->Layout(-1, -1);
    m_pDialog->Pack();
    return TTRUE;
}

void ADialogHudElement::OnDetach()
{
    AGUISystem::GetSingleton()->HideDialog(m_pDialog);
}

TBOOL ADialogHudElement::Show()
{
    if (!m_bForceHide)
        m_pDialog->SetState(4, 4);
    m_bCurrentlyVisible = TTRUE;
    return TTRUE;
}

void ADialogHudElement::Hide()
{
    TBOOL bVisible = TFALSE;
    m_pDialog->SetState(4, bVisible);
    m_bCurrentlyVisible = bVisible;
}

void ADialogHudElement::SetScreenPosition(TINT a_iX, TINT a_iY)
{
    m_pDialog->SetPosition(a_iX, a_iY);
}

void ADialogHudElement::GetDimensions(TINT &a_rWidth, TINT &a_rHeight)
{
    a_rWidth = m_pDialog->m_iWidth;
    a_rHeight = m_pDialog->m_iHeight;
}
