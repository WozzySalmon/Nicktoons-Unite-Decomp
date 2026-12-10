// Unit 0x7F202744-0x7F2029D8: TUnk7F202744.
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

// ---- TUnk7F202744: a line of the credits ----

TUnk7F202744::TUnk7F202744(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    m_fUnk64 = a_fHeight * 0.5f;
    Unk7F2AE9D0(this, TNULL, a_fWidth);
    m_iUnk30 = m_iUnk2C = 7;
    m_uiFlags &= ~1;
}

void TUnk7F202744::SetText(const TWCHAR *a_wszText, TUnk801956C0 *a_pFont, TFLOAT a_fSpacing)
{
    m_iUnk50 = (TINT)a_pFont;
    m_pUnk4C = (void *)a_wszText;
    m_iUnk5C = 1;
    TFLOAT fWidth, fHeight;
    GetDimensions(fWidth, fHeight);
    TUnk801956C0 *pFont = TUnk801956C0::ms_pSingleton;
    SetDimensions(fWidth, Unk7F2AD1B8(pFont));
    m_fUnk68 = Unk7F2AD1B8(pFont) + a_fSpacing;
    Unk7F2AC944(0.0f, m_fUnk68, 0.0f);
    m_uiFlags |= 1;
}

TUnk7F202744::~TUnk7F202744()
{
    RemoveFromParent();
}

void TUnk7F202744::Tick(TFLOAT a_fDeltaTime)
{
    if (IsVisible()) {
        m_fUnk68 -= a_fDeltaTime * 25.0f;
        if (!(-m_fUnk68 <= m_fUnk64))
            m_uiFlags &= ~1;
        Unk7F2AC944(0.0f, m_fUnk68, 0.0f);
        TUnkGUIElement::Tick(a_fDeltaTime);
    }
}

TBOOL TUnk7F202744::Unk7F2029B8()
{
    return m_fUnk68 <= 0.0f;
}
