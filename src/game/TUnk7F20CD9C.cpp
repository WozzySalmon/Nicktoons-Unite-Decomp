// Unit 0x7F20CD9C-0x7F20D7D0: TUnk7F20CD9C.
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

// The weapon icon's owner: its weapon at 0x174 and its character at 0x318.
class TUnk7F20CD9COwner {
public:
    TUINT8 m_aUnk00[0x174];
    TINT m_iUnk174;
    TUINT8 m_aUnk178[0x318 - 0x178];
    TINT m_iUnk318;
};

// ---- TUnk7F20CD9C: the constructor ----

void Unk7F2AF2A4(void *a_pUnk, TFLOAT a_fUnk) __asm__("Rotate__14T2GUITransformf");

TUnk7F20CD9C::TUnk7F20CD9C(void *a_pOwner, TFLOAT a_fUnk)
{
    TFLOAT fScale = 255.0f;
    m_fUnkC4 = 0.0f;
    m_iUnkC0 = -1;
    m_iUnkCC = 0;
    m_pUnkB4 = TNULL;
    m_pUnkB8 = TNULL;
    m_iUnkC8 = 0;
    m_pUnkBC = a_pOwner;
    m_uiUnkD0 = 0xFF;
    TUnk8019565C00 *pBlock = TUnk8019565C::ms_pSingleton->m_pUnk00;

    m_pUnkB4 = new TUnk7F20E260();
    TUnk7F2AECAC *pEntry = TUnk80195DE0::ms_pSingleton->Unk7F209A9C(((TUnk7F20CD9COwner *)m_pUnkBC)->m_iUnk318);
    m_pUnkB4->Unk7F20E338((TFLOAT)(pEntry->m_iUnk10 - pEntry->m_iUnk08), (TFLOAT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C));
    m_pUnkB4->m_iUnk30 = m_pUnkB4->m_iUnk2C = 4;
    m_pUnkB4->Unk7F20E35C(pEntry);
    m_pUnkB4->m_uiFlags |= 1;
    TUINT32 uiColour = (TINT)(pBlock->m_fUnk1C4 * fScale) << 24 | (TINT)(pBlock->m_fUnk1C8 * fScale) << 16 | (TINT)(pBlock->m_fUnk1CC * fScale) << 8 | 0xFF;
    m_uiUnkD0 = uiColour;
    m_pUnkB4->m_uiUnk5C = uiColour;
    m_pUnkB4->m_uiUnk58 = m_uiUnkD0;
    m_pUnkB4->m_fUnk54 = pBlock->m_fUnkF8;
    m_pUnkB4->m_fUnk68 = pBlock->m_fUnk1D0;
    m_pUnkB4->m_fUnk80 = TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnkD8;
    m_pUnkB4->m_fUnk84 = TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnkD4;

    m_pUnkB8 = new TUnk7F20E260();
    TINT iKey = TUnk80195C40::ms_pSingleton->Unk7F196324(((TUnk7F20CD9COwner *)m_pUnkBC)->m_iUnk174, 0);
    pEntry = TUnk80195DE0::ms_pSingleton->Unk7F20992C(iKey);
    m_pUnkB8->Unk7F20E338((TFLOAT)(pEntry->m_iUnk10 - pEntry->m_iUnk08), (TFLOAT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C));
    m_pUnkB8->m_iUnk30 = m_pUnkB8->m_iUnk2C = 4;
    m_pUnkB8->Unk7F20E35C(pEntry);
    m_pUnkB8->m_uiFlags &= ~1;
    m_pUnkB8->m_fUnk80 = TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnkD8;
    m_pUnkB8->m_fUnk84 = TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnkD4;
    AddChildTail(m_pUnkB4);
    AddChildTail(m_pUnkB8);
    m_uiFlags |= 1;
    TFLOAT fW, fH;
    m_pUnkB8->GetDimensions(fW, fH);
    Unk7F2AC9D8(fW, fH);
    Unk7F2AF2A4(&m_oTransform, a_fUnk);
    m_pUnkB4->m_pUnkB0 = this;
}

// ---- TUnk7F20CD9C: a HUD icon of two animated pictures ----

TUnk7F20CD9C::~TUnk7F20CD9C()
{
    if (m_pUnkB4) {
        m_pUnkB4->RemoveFromParent();
        if (m_pUnkB4)
            delete m_pUnkB4;
        m_pUnkB4 = TNULL;
    }
    if (m_pUnkB8) {
        m_pUnkB8->RemoveFromParent();
        if (m_pUnkB8)
            delete m_pUnkB8;
        m_pUnkB8 = TNULL;
    }
}

void TUnk7F20CD9C::Tick(TFLOAT a_fDeltaTime)
{
    if (!m_pUnkBC)
        TUnk7F20DA24::Tick(a_fDeltaTime);
    if (m_iUnkC0 == ((TUnk7F20CD9COwner *)m_pUnkBC)->m_iUnk174) {
        if (m_iUnkC8 == 0)
            m_fUnkC4 += a_fDeltaTime;
    } else {
        Unk7F20D40C();
    }
    if (m_iUnkC8 == 0)
        Unk7F20D374();
    TUnk7F20DA24::Tick(a_fDeltaTime);
}

void TUnk7F20CD9C::Unk7F20D260(TINT a_iMode)
{
    TUnk8019565C00 *pBlock = TUnk8019565C::ms_pSingleton->m_pUnk00;
    if (a_iMode == 1)
        m_pUnkB4->m_oPicture.m_iUnk3C = (TINT)(pBlock->m_fUnkFC * 255.0f) << 24 | (TINT)(pBlock->m_fUnk100 * 255.0f) << 16 |
                                        (TINT)(pBlock->m_fUnk104 * 255.0f) << 8 | (TINT)(m_pUnkB8->Unk16() * 255.0f);
    else {
        TINT iWhite = 0xFF;
        m_pUnkB4->m_oPicture.m_iUnk3C = iWhite << 24 | iWhite << 16 | iWhite << 8 | (TINT)(m_pUnkB4->Unk16() * 255.0f);
    }
}

void TUnk7F20CD9C::Unk7F20D374()
{
    if (!(m_fUnkC4 < TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnkAC)) {
        Unk7F20D4DC(1);
        Unk7F20D508(0);
    }
}

void TUnk7F20CD9C::Unk7F20D3C8()
{
    Unk7F20D4DC(1);
    Unk7F20D508(0);
    m_iUnkC8 = 0;
}

void TUnk7F20CD9C::Unk7F20D40C()
{
    m_iUnkC0 = TUnk80195C40::ms_pSingleton->Unk7F194FCC(((TUnk7F20CD9COwner *)m_pUnkBC)->m_iUnk318);
    TUnk7F2AECAC *pEntry = TUnk80195DE0::ms_pSingleton->Unk7F20992C(
        TUnk80195C40::ms_pSingleton->Unk7F196394(((TUnk7F20CD9COwner *)m_pUnkBC)->m_iUnk318, m_iUnkC0));
    m_pUnkB8->Unk7F20E35C(pEntry);
    Unk7F20D4DC(0);
    Unk7F20D508(1);
    m_fUnkC4 = 0.0f;
}

void TUnk7F20CD9C::Unk7F20D49C()
{
    Unk7F20D40C();
    m_iUnkC8 = 1;
}

void TUnk7F20CD9C::Unk7F20D4D0()
{
    m_iUnkC8 = 0;
}

void TUnk7F20CD9C::Unk7F20D4DC(TINT a_iShown)
{
    TUnk7F20E260 *pPicture = m_pUnkB4;
    if (a_iShown == 1) {
        pPicture->m_uiFlags |= 1;
        return;
    }
    pPicture->m_uiFlags &= ~1;
}

void TUnk7F20CD9C::Unk7F20D508(TINT a_iShown)
{
    TUnk7F20E260 *pPicture = m_pUnkB8;
    if (a_iShown == 1) {
        pPicture->m_uiFlags |= 1;
        return;
    }
    pPicture->m_uiFlags &= ~1;
}

void TUnk7F20CD9C::Unk7F20D534()
{
    m_pUnkB4->Unk7F20DE58();
    m_pUnkB8->Unk7F20DE58();
}

void TUnk7F20CD9C::Unk7F20D56C(TINT a_iRunning)
{
    m_pUnkB4->Unk14(a_iRunning, 0, 1);
    m_pUnkB8->Unk14(a_iRunning, 0, 1);
}

void TUnk7F20CD9C::Unk7F20D5E4(TFLOAT a_fScale)
{
    if (m_pUnkB4)
        m_pUnkB4->m_oTransform.Scale(a_fScale, a_fScale);
}

void TUnk7F20CD9C::Unk7F20D658(TFLOAT a_fScale)
{
    if (m_pUnkB8)
        m_pUnkB8->m_oTransform.Scale(a_fScale, a_fScale);
}

void TUnk7F20CD9C::Unk7F20D6CC(TINT a_iAnchor, TINT a_iPivot)
{
    TUnk7F20E260 *pPicture = m_pUnkB4;
    pPicture->m_iUnk2C = a_iAnchor;
    pPicture->m_iUnk30 = a_iPivot;
}

void TUnk7F20CD9C::Unk7F20D6DC(TINT a_iMode)
{
    if (m_iUnkCC != a_iMode) {
        TUnk7F2AECAC *pEntry;
        if (a_iMode == 0)
            pEntry = TUnk80195DE0::ms_pSingleton->Unk7F209A9C(((TUnk7F20CD9COwner *)m_pUnkBC)->m_iUnk318);
        else
            pEntry = TUnk80195DE0::ms_pSingleton->Unk7F209C0C(((TUnk7F20CD9COwner *)m_pUnkBC)->m_iUnk318);
        if (pEntry) {
            m_pUnkB4->Unk7F20E35C(pEntry);
            m_iUnkCC = a_iMode;
        }
    }
}

void TUnk7F20CD9C::Unk7F20D758(TFLOAT a_fUnk)
{
    m_pUnkB4->m_fUnk74 = a_fUnk;
    m_pUnkB8->m_fUnk74 = a_fUnk;
}

void TUnk7F20CD9C::Unk13()
{
    m_pUnkB4->Unk15(m_pUnkB8->Unk16());
}
