// Unit 0x7F203068-0x7F2034D0: TUnk7F203068.
#include <new>
#include "toshi/TMemory.h"
#include "toshi/TUtil.h"
#include "toshi/TColor.h"
#include "game/ALoadingScreenState.h"
#include "game/TUnk7F202744.h"
#include "game/TUnk7F2029D8.h"
#include "game/TUnk7F219FDC.h"
#include "game/TUnk7F20E260.h"
#include "game/TUnk7F20E4B0.h"
#include "game/TUnk7F203F38.h"
#include "game/TUnk7F204B5C.h"
#include "game/TUnk7F204C60.h"
#include "game/TUnk7F20A894.h"
#include "game/TUnk7F20B2E8.h"
#include "game/TUnk7F20C4B8.h"
#include "game/TUnk7F20B0CC.h"
#include "game/TUnk7F20CD9C.h"
#include "game/TUnk7F204E20.h"
#include "game/TUnk7F20E668.h"
#include "game/TUnk7F203B2C.h"
#include "game/TUnk7F20EFA4.h"
#include "game/TUnk7F2034D0.h"
#include "game/TUnk7F20BF94.h"
#include "game/ARandom.h"
#include "game/TUnk7F21171C.h"
#include "game/TUnk7F2132F0.h"
#include "toshi/TStringManager.h"
#include "game/TUnk80195C40.h"
#include "game/AInputMapManager.h"
#include "game/AApplication.h"
#include "game/AGameState.h"
#include "game/ASoundManager.h"
#include "game/TUnk8019565C.h"
#include "game/TUnk7F2AE338.h"
#include "game/TUnk7F215A70.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/ANickToonsWorldState.h"
#include "game/AAINetworkCreationState.h"
#include "toshi/TMath.h"
#include "toshi/TVector2.h"
#include "game/TUnk801956C0.h"
#include "toshi/T2Locale.h"
#include "game/TUnk80195DE0.h"
#include "game/APlayerEntity.h"
#include "game/TUnk80195D1C.h"
#include "game/TUnk7F20D7D0.h"
#include "game/TUnk80195D0C.h"
#include "toshi/PPropertyReader.h"
#include "game/TUnk7F21A4EC.h"
#include "game/AGUISystem.h"
#include "toshi/TGUIScreen.h"
#include "toshi/TInputDeviceMouse.h"
#include "toshi/TInputInterface.h"
#include "toshi/T2GUITransform.h"
#include "game/TUnk7F038FFC.h"

// ---- TUnk7F203068: the AI network editor's debug button ----

TUnk7F203068::TUnk7F203068(const void *a_pStyle, void *a_pFont)
    : TUnk7F21A4EC(-1, 0x77000000, 0, 0, (const TCHAR **)a_pStyle), m_pText(TNULL), m_pfnCallback(TNULL), m_pUserData(TNULL), m_pFont(a_pFont)
{
    m_bUnkD0 = 0;
    m_bPressed = 0;
    m_bUnkD4 = 1;
    m_pText = new TUnk7F2AE940();
    Unk7F2AE9D0(m_pText, m_pFont, 0.0f);
    m_pText->m_iUnk30 = m_pText->m_iUnk2C = 1;
    AddChildTail(m_pText);
}

TUnk7F203068::~TUnk7F203068()
{
    m_pText->RemoveFromParent();
    if (m_pText)
        delete m_pText;
}

void TUnk7F203068::SetText(const TWCHAR *a_wszText)
{
    m_strText = a_wszText;
    m_pText->SetText((const TWCHAR *)m_strText.GetString(0));
    TFLOAT fScale = Unk7F2AD250(m_pFont, m_strText.GetString(0), 1.0f);
    m_pText->SetLayoutWidth(fScale);
    TFLOAT fWidth, fHeight;
    Unk7F21AF44(fWidth, fHeight);
    TFLOAT fTextWidth, fTextHeight;
    m_pText->GetDimensions(fTextWidth, fTextHeight);
    fTextWidth += fWidth;
    fTextHeight += fHeight;
    SetDimensions(fTextWidth, fTextHeight);
}

void TUnk7F203068::SetVisible(TBOOL a_bVisible)
{
    m_bUnkD4 = a_bVisible;
    if (a_bVisible != 0) {
        m_pText->m_iUnk3C = -1;
        return;
    }
    m_pText->m_iUnk3C = 0x7F7F7FFF;
}

// Follows the pointer: notes whether it is over the button, and while the
// button is enabled calls the callback once per press of the left mouse
// button over it.
void TUnk7F203068::Tick(TFLOAT a_fDeltaTime)
{
    TGUIScreen *pScreen = AGUISystem::GetSingleton()->m_pScreen;
    TFLOAT fX = (TFLOAT)pScreen->m_iPointerX;
    TFLOAT fY = (TFLOAT)pScreen->m_iPointerY;
    lbl_80196140->GetUnk00()->Unk7F0391F8(&fX, &fY);
    T2GUITransform oTransform;
    Unk7F2ACABC(oTransform);
    TVector2 vPoint;
    oTransform.GetTranslation(vPoint);
    fX -= vPoint.x;
    fY -= vPoint.y;
    vPoint.Set(fX, fY);
    m_bPressed = Unk10(&vPoint.x);
    if (m_bUnkD4) {
        switch (m_bUnkD0) {
        case 0:
            if (m_bPressed) {
                TInputDeviceMouse *pMouse = (TInputDeviceMouse *)TInputInterface::GetSingleton()->GetDeviceByIndex(
                    &TInputDeviceMouse::ms_oClass, 0);
                if (pMouse && pMouse->IsDown(TInputDeviceMouse::BUTTON_1)) {
                    m_bUnkD0 = 1;
                    if (m_pfnCallback)
                        m_pfnCallback(this, m_pUserData);
                }
            }
            break;
        case 1: {
            TInputDeviceMouse *pMouse = (TInputDeviceMouse *)TInputInterface::GetSingleton()->GetDeviceByIndex(
                &TInputDeviceMouse::ms_oClass, 0);
            if (pMouse && !pMouse->IsDown(TInputDeviceMouse::BUTTON_1))
                m_bUnkD0 = 0;
            break;
        }
        }
    }
    TUnkGUIElement::Tick(a_fDeltaTime);
}
