// Unit 0x7F20A894-0x7F20B0CC: TUnk7F20A894.
#include <new>
#include "toshi/TRenderName.h"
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

// ---- TUnk7F20A894: a HUD counter ----

// ---- TUnk7F20A894: the constructor ----

TUnk7F20A894::TUnk7F20A894()
{
    TFLOAT fZero = 0.0f;
    const TFLOAT fTextScale = 1.0f;
    TFLOAT fScale = 255.0f;
    m_iUnk108 = -1;
    m_iUnkB4 = 0;
    m_pUnkB8 = TNULL;
    m_pUnkBC = TNULL;
    m_pUnkC0 = TNULL;
    m_fUnk104 = fZero;
    m_uiUnk10C = 0xFF;
    m_iUnk110 = 0;
    m_fUnk114 = fZero;
    TUnk8019565C00 *pBlock = TUnk8019565C::ms_pSingleton->m_pUnk00;
    m_iUnk108 = TUnk80195D0C::ms_pSingleton->Unk7F1C555C();
    Unk7F0124B0(m_awszUnkC4, 0x20, 0x5D, PPropertyValue(m_iUnk108));

    m_pUnkB8 = new TUnk7F20E4B0();
    TUnk801956C0 *pFont = TUnk801956C0::ms_pUnk801956C4;
    m_iUnkB4 = (TINT)pFont;
    m_pUnkB8->Unk7F20E544((TINT)pFont, TS16_LITERAL("\000\000\000"), pFont->GetWidth(m_awszUnkC4, fTextScale));
    m_pUnkB8->m_iUnk30 = m_pUnkB8->m_iUnk2C = 4;
    m_pUnkB8->m_uiFlags |= 1;
    T2GUITransform *pTransform = &m_pUnkB8->m_oTransform;
    TFLOAT fHudScale = pBlock->m_fUnk18C;
    T2GUITransform oTransform;
    oTransform.m_aVectors[0].x = fHudScale;
    oTransform.m_aVectors[0].y = fZero;
    oTransform.m_aVectors[1].x = fZero;
    oTransform.m_aVectors[1].y = fHudScale;
    oTransform.m_aVectors[2].x = fZero;
    oTransform.m_aVectors[2].y = fZero;
    pTransform->PreMultiply(oTransform);
    m_pUnkB8->m_fUnk84 = pBlock->m_fUnk174;
    m_pUnkB8->m_fUnk80 = pBlock->m_fUnk16C;
    m_pUnkB8->m_uiUnk58 = m_pUnkB8->m_uiUnk5C = (TINT)(pBlock->m_fUnk1A4 * fScale) << 24 | (TINT)(pBlock->m_fUnk1A8 * fScale) << 16 | (TINT)(pBlock->m_fUnk1AC * fScale) << 8 | 0xFF;
    m_pUnkB8->m_fUnk54 = pBlock->m_fUnk1B0;
    TFLOAT fUnusedW, fUnusedH;
    m_pUnkB8->GetDimensions(fUnusedW, fUnusedH);
    m_pUnkB8->Unk7F20E1F0(pBlock->m_fUnk1C0, pBlock->m_fUnk1BC, pBlock->m_fUnk1B8);
    m_pUnkB8->m_fUnkA0 = pBlock->m_fUnk1B4;
    m_pUnkB8->m_fUnkAC = pBlock->m_fUnk18C;
    m_pUnkB8->m_iUnk98 = 1;

    TUnk7F2AECAC *pEntry = Unk7F2AECAC("LivesBit");
    m_pUnkBC = new TUnk7F20E260();
    m_pUnkBC->Unk7F20E338((TFLOAT)(pEntry->m_iUnk10 - pEntry->m_iUnk08), (TFLOAT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C));
    m_pUnkBC->m_iUnk30 = m_pUnkBC->m_iUnk2C = 4;
    m_pUnkBC->Unk7F20E35C(pEntry);
    m_pUnkBC->m_uiFlags |= 1;
    m_pUnkBC->m_fUnk84 = TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnk174;
    m_pUnkBC->m_fUnk80 = TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnk16C;
    TFLOAT fW, fH;
    m_pUnkBC->GetDimensions(fW, fH);
    Unk7F2AC9D8(fW, fH);

    m_pUnkC0 = new TUnk7F2AE5C0();
    m_pUnkC0->Unk7F2AE640(fW * pBlock->m_fUnk194, fH);
    m_pUnkC0->m_iUnk30 = m_pUnkC0->m_iUnk2C = 3;
    m_pUnkC0->m_iUnk3C = 0;
    m_pUnkC0->m_uiFlags |= 1;
    m_pUnkC0->AddChildTail(m_pUnkB8);
    AddChildTail(m_pUnkBC);
    AddChildTail(m_pUnkC0);
    m_pUnkB8->m_pUnkB0 = this;
}

TUnk7F20A894::~TUnk7F20A894()
{
    if (m_pUnkB8) {
        m_pUnkB8->RemoveFromParent();
        if (m_pUnkB8)
            delete m_pUnkB8;
        m_pUnkB8 = TNULL;
    }
    if (m_pUnkC0) {
        m_pUnkC0->RemoveFromParent();
        if (m_pUnkC0)
            delete m_pUnkC0;
        m_pUnkC0 = TNULL;
    }
    if (m_pUnkBC) {
        m_pUnkBC->RemoveFromParent();
        if (m_pUnkBC)
            delete m_pUnkBC;
        m_pUnkBC = TNULL;
    }
}

void TUnk7F20A894::Tick(TFLOAT a_fDeltaTime)
{
    if (TUnk80195D0C::IsSingletonCreated()) {
        if (m_iUnk110 == 1) {
            m_fUnk114 += a_fDeltaTime;
            if (!(m_fUnk114 <= TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnk190))
                m_iUnk110 = 0;
        }
        TUnk7F20DA24::Tick(a_fDeltaTime);
        if (!(m_fUnk104 >= 0.25f)) {
            m_fUnk104 += a_fDeltaTime;
        } else {
            m_fUnk104 = 0.0f;
            Unk7F20AF50();
        }
    }
}

void TUnk7F20A894::Unk7F20AE74(TINT a_iRunning)
{
    m_pUnkBC->Unk14(a_iRunning, 0, 1);
    m_pUnkB8->Unk14(a_iRunning, 0, 1);
}

void TUnk7F20A894::Unk7F20AEEC()
{
    m_pUnkBC->Unk7F20DE58();
    m_pUnkB8->Unk7F20DE58();
}

void TUnk7F20A894::Unk7F20AF24(TFLOAT a_fUnk)
{
    m_pUnkBC->m_fUnk74 = a_fUnk;
    m_pUnkB8->m_fUnk74 = a_fUnk;
}

void TUnk7F20A894::Unk7F20AF38(TUINT32 a_uiColour)
{
    m_uiUnk10C = a_uiColour;
    m_pUnkB8->m_oText.m_iUnk3C = a_uiColour;
    m_pUnkB8->m_uiUnk60 = a_uiColour;
}

// Shows the lives count; it flashes when the count changed.
void TUnk7F20A894::Unk7F20AF50()
{
    TINT iLives = TUnk80195D0C::ms_pSingleton->Unk7F1C555C();
    if (m_iUnk108 != iLives) {
        m_iUnk110 = 1;
        m_pUnkB8->Unk7F20E200(1);
        m_pUnkB8->Unk7F20DC08(1, 0);
    }
    m_iUnk108 = iLives;
    if (iLives < 0)
        m_iUnk108 = 0;
    Unk7F0124B0(m_awszUnkC4, 0x20, 0x5D, PPropertyValue(m_iUnk108));
    m_pUnkB8->GetText()->SetText(m_awszUnkC4);
    m_pUnkB8->GetText()->SetLayoutWidth(((TUnk801956C0 *)m_iUnkB4)->GetWidth(m_awszUnkC4, 1.0f));
}

void TUnk7F20A894::Render()
{
    TUnkGUIElement::Render();
}

void TUnk7F20A894::Unk13()
{
    if (m_pUnkB8) {
        m_pUnkB8->Unk15(m_pUnkBC->Unk16());
        m_pUnkB8->m_oText.m_iUnk3C = m_uiUnk10C;
    }
}

// Stand-ins for stripped functions: -1.0f and a signed int-to-float
// conversion, then "0", sit after Unk7F20AF50's constants, before the vtable.
static TSTRIPPED void TUnk7F20A894_Stripped01(TFLOAT *a_pOut, TINT a_iValue)
{
    a_pOut[0] = -1.0f;
    a_pOut[1] = (TFLOAT)a_iValue;
}

static TSTRIPPED const TCHAR *TUnk7F20A894_Stripped02() { return "0"; }
