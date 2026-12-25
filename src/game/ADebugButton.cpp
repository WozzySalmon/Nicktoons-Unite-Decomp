// Unit 0x7F203068-0x7F2034D0: ADebugButton.
#include <new>
#include "toshi/TRenderName.h"
#include "game/ALoadingScreenState.h"
#include "game/AApplication.h"
#include "game/AAINetworkCreationState.h"
#include "toshi/TGUIScreen.h"
#include "game/A2GUIRenderer.h"
#include "game/T2GUIFont.h"

// ---- ADebugButton: the AI network editor's debug button ----

const AGUIFrameStyle g_oDebugButtonStyle = {
    { "window_edge", "window_edge", "window_edge", "window_edge",
      "window_corner", "window_corner", "window_corner", "window_corner" },
    { 1, 7, 3, 5, 0, 2, 6, 8 },
    0, 0.0f, 0
};

ADebugButton::ADebugButton(const void *a_pStyle, T2GUIFont *a_pFont)
    : AGUIFrame(-1, 0x77000000, 0, 0, (const TCHAR **)a_pStyle), m_pText(TNULL), m_pfnCallback(TNULL), m_pUserData(TNULL), m_pFont(a_pFont)
{
    m_bClicked = 0;
    m_bPressed = 0;
    m_bVisible = 1;
    m_pText = new T2GUITextBox();
    m_pText->SetFont(m_pFont, 0.0f);
    m_pText->m_iPivot = m_pText->m_iAnchor = 1;
    AddChildTail(m_pText);
}

ADebugButton::~ADebugButton()
{
    m_pText->RemoveFromParent();
    if (m_pText)
        delete m_pText;
}

void ADebugButton::SetText(const TWCHAR *a_wszText)
{
    m_strText = a_wszText;
    m_pText->SetText((const TWCHAR *)m_strText.GetString(0));
    TFLOAT fScale = m_pFont->GetTextWidth(m_strText.GetString(0), 1.0f);
    m_pText->SetLayoutWidth(fScale);
    TFLOAT fWidth, fHeight;
    GetMinimumSize(fWidth, fHeight);
    TFLOAT fTextWidth, fTextHeight;
    m_pText->GetDimensions(fTextWidth, fTextHeight);
    fTextWidth += fWidth;
    fTextHeight += fHeight;
    SetDimensions(fTextWidth, fTextHeight);
}

void ADebugButton::SetVisible(TBOOL a_bVisible)
{
    m_bVisible = a_bVisible;
    if (a_bVisible != 0) {
        m_pText->m_iColour = -1;
        return;
    }
    m_pText->m_iColour = 0x7F7F7FFF;
}

// Follows the pointer: notes whether it is over the button, and while the
// button is enabled calls the callback once per press of the left mouse
// button over it.
void ADebugButton::Tick(TFLOAT a_fDeltaTime)
{
    TGUIScreen *pScreen = AGUISystem::GetSingleton()->m_pScreen;
    TFLOAT fX = (TFLOAT)pScreen->m_iPointerX;
    TFLOAT fY = (TFLOAT)pScreen->m_iPointerY;
    g_pT2GUI->GetRenderer()->ScaleCoords(&fX, &fY);
    T2GUITransform oTransform;
    GetScreenTransform(oTransform);
    TVector2 vPoint;
    oTransform.GetTranslation(vPoint);
    fX -= vPoint.x;
    fY -= vPoint.y;
    vPoint.Set(fX, fY);
    m_bPressed = IsPointInside(&vPoint.x);
    if (m_bVisible) {
        switch (m_bClicked) {
        case 0:
            if (m_bPressed) {
                TInputDeviceMouse *pMouse = (TInputDeviceMouse *)TInputInterface::GetSingleton()->GetDeviceByIndex(
                    &TInputDeviceMouse::ms_oClass, 0);
                if (pMouse && pMouse->IsDown(TInputDeviceMouse::BUTTON_1)) {
                    m_bClicked = 1;
                    if (m_pfnCallback)
                        m_pfnCallback(this, m_pUserData);
                }
            }
            break;
        case 1: {
            TInputDeviceMouse *pMouse = (TInputDeviceMouse *)TInputInterface::GetSingleton()->GetDeviceByIndex(
                &TInputDeviceMouse::ms_oClass, 0);
            if (pMouse && !pMouse->IsDown(TInputDeviceMouse::BUTTON_1))
                m_bClicked = 0;
            break;
        }
        }
    }
    T2GUIElement::Tick(a_fDeltaTime);
}
