// Unit 0x7F203F38-0x7F204B5C: TUnk7F203F38.
#include <new>
#include "game/TUnk7F20EFA4.h"
#include "toshi/TSkeleton.h"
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

// ---- TUnk7F203F38: a HUD icon made of two animated pictures ----

// ---- TUnk7F203F38: the constructor ----

TUnk7F203F38::TUnk7F203F38(TINT a_iUnk, const TCHAR *a_szName)
{
    TFLOAT fScale = 255.0f;
    m_iUnkB4 = a_iUnk;
    m_pUnkB8 = TNULL;
    m_pUnkBC = TNULL;
    m_uiUnkC0 = 0xFF;
    m_pUnkC4 = TNULL;
    m_pUnkC8 = TNULL;
    TUnk8019565C00 *pBlock = TUnk8019565C::ms_pSingleton->m_pUnk00;
    TUnk7F2AECAC *pEntry = Unk7F2AECAC(a_szName);

    m_pUnkB8 = new TUnk7F20E260();
    m_pUnkB8->Unk7F20E338((TFLOAT)(pEntry->m_iUnk10 - pEntry->m_iUnk08), (TFLOAT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C));
    m_pUnkB8->m_iUnk30 = m_pUnkB8->m_iUnk2C = 0;
    m_pUnkB8->Unk7F20E35C(pEntry);
    m_pUnkB8->m_uiFlags |= 1;
    m_pUnkB8->m_fUnk84 = pBlock->m_fUnkB0;
    m_pUnkB8->m_fUnk80 = pBlock->m_fUnkB4;
    TUINT32 uiColour = (TINT)(pBlock->m_fUnkC0 * fScale) << 24 | (TINT)(pBlock->m_fUnkC4 * fScale) << 16 | (TINT)(pBlock->m_fUnkC8 * fScale) << 8 | 0xFF;
    m_pUnkB8->m_uiUnk5C = uiColour;
    m_pUnkB8->m_uiUnk58 = uiColour;
    m_pUnkB8->m_uiUnk60 = 0xFF;
    m_pUnkB8->m_fUnk54 = pBlock->m_fUnkD0;
    m_pUnkB8->m_fUnk68 = pBlock->m_fUnkCC;
    m_pUnkB8->m_pUnkB0 = this;

    m_pUnkBC = new TUnk7F20E260();
    m_pUnkBC->Unk7F20E338((TFLOAT)(pEntry->m_iUnk10 - pEntry->m_iUnk08), (TFLOAT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C));
    m_pUnkBC->m_iUnk30 = m_pUnkBC->m_iUnk2C = 0;
    m_pUnkBC->Unk7F20E35C(pEntry);
    m_pUnkBC->m_uiFlags |= 1;
    m_pUnkBC->m_fUnk84 = pBlock->m_fUnkB0;
    m_pUnkBC->m_fUnk80 = pBlock->m_fUnkB4;
    uiColour = (TINT)(pBlock->m_fUnkC0 * fScale) << 24 | (TINT)(pBlock->m_fUnkC4 * fScale) << 16 | (TINT)(pBlock->m_fUnkC8 * fScale) << 8 | 0xFF;
    m_pUnkBC->m_uiUnk5C = uiColour;
    m_pUnkBC->m_uiUnk58 = uiColour;
    m_pUnkBC->m_fUnk54 = pBlock->m_fUnkD0;
    m_pUnkBC->m_fUnk68 = pBlock->m_fUnkCC;

    m_pUnkC4 = new TUnk7F2AE5C0();
    m_pUnkC4->Unk7F2AE640((TFLOAT)(pEntry->m_iUnk10 - pEntry->m_iUnk08), (TFLOAT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C));
    m_pUnkC4->m_iUnk30 = m_pUnkC4->m_iUnk2C = 0;
    m_pUnkC4->Unk7F2AE710(pEntry);
    m_pUnkC4->m_uiFlags &= ~1;
    TFLOAT fW, fH;
    m_pUnkBC->GetDimensions(fW, fH);

    m_pUnkC8 = new TUnk7F2AE5C0();
    m_pUnkC8->Unk7F2AE640(fW, fH);
    m_pUnkC8->m_iUnk3C = 0;
    m_pUnkC8->m_iUnk30 = m_pUnkC8->m_iUnk2C = 4;
    m_pUnkC8->m_uiFlags |= 1;
    m_pUnkC8->AddChildTail(m_pUnkC4);
    m_pUnkC8->AddChildTail(m_pUnkB8);
    AddChildTail(m_pUnkC8);
    m_pUnkC8->GetDimensions(fW, fH);
    Unk7F2AC9D8(fW * pBlock->m_fUnk74, fH);
    m_uiFlags |= 1;
}

TUnk7F203F38::~TUnk7F203F38()
{
    if (m_pUnkB8) {
        m_pUnkB8->RemoveFromParent();
        if (m_pUnkB8)
            delete m_pUnkB8;
        m_pUnkB8 = TNULL;
    }
    if (m_pUnkC4) {
        m_pUnkC4->RemoveFromParent();
        if (m_pUnkC4)
            delete m_pUnkC4;
        m_pUnkC4 = TNULL;
    }
    if (m_pUnkBC) {
        m_pUnkBC->RemoveFromParent();
        if (m_pUnkBC)
            delete m_pUnkBC;
        m_pUnkBC = TNULL;
    }
    if (m_pUnkC8) {
        m_pUnkC8->RemoveFromParent();
        if (m_pUnkC8)
            delete m_pUnkC8;
        m_pUnkC8 = TNULL;
    }
}

void TUnk7F203F38::Unk7F204528(TUINT32 a_uiColour)
{
    if (m_pUnkB8) {
        m_uiUnkC0 = a_uiColour;
        m_pUnkB8->m_oPicture.m_iUnk3C = a_uiColour;
        m_pUnkB8->m_uiUnk60 = a_uiColour;
    }
}

void TUnk7F203F38::Unk7F204548(TUINT32 a_uiColour)
{
    if (m_pUnkBC) {
        m_pUnkBC->m_oPicture.m_iUnk3C = a_uiColour;
        m_pUnkBC->m_uiUnk60 = a_uiColour;
    }
}

// The index test of Unk7F204564 is an inline call: the argument's copy gives
// the original's saved-register assignment (a plain `a_iUnk == 1` swaps
// three of them).
static inline TBOOL IsSecondIndex(TINT a_iIndex) { return a_iIndex == 1; }

void TUnk7F203F38::Unk7F204564(TINT a_iUnk, TFLOAT a_fUnk)
{
    TVector2 vA0, vA1, vA2, vA3;
    TVector2 vB0, vB1, vB2, vB3;
    TVector2 vC0, vC1, vC2, vC3;
    m_pUnkB8->m_oPicture.Unk7F2AE748(&vA0, &vA1, &vA2, &vA3);
    m_pUnkBC->m_oPicture.Unk7F2AE748(&vB0, &vB1, &vB2, &vB3);
    m_pUnkC4->Unk7F2AE748(&vC0, &vC1, &vC2, &vC3);
    TVector2 vStep1 = (vC2 - vC1) * a_fUnk;
    TVector2 vStep2 = (vC2 - vC1) * (1.0f - a_fUnk);
    TFLOAT fW, fH;
    m_pUnkC4->GetDimensions(fW, fH);
    T2GUITransform *pTrans = &m_pUnkC4->m_oTransform;
    TFLOAT fX = pTrans->m_aVectors[2].x;
    TFLOAT fY = pTrans->m_aVectors[2].y;
    if (IsSecondIndex(a_iUnk)) {
        vA0 = vA3 - vStep1;
        vA1 = vA2 - vStep1;
        vB3 = vB0 + vStep2;
        vB2 = vB1 + vStep2;
    } else {
        vA3 = vA0 + vStep1;
        vA2 = vA1 + vStep1;
        vB0 = vB3 - vStep2;
        vB1 = vB2 - vStep2;
    }
    m_pUnkB8->m_oPicture.Unk7F2AE6CC(&vA0, &vA1, &vA2, &vA3);
    m_pUnkBC->m_oPicture.Unk7F2AE6CC(&vB0, &vB1, &vB2, &vB3);
    TFLOAT fB = fH * a_fUnk;
    TFLOAT fA = fH * (1.0f - a_fUnk);
    if (IsSecondIndex(a_iUnk)) {
        TFLOAT fW1, fH1;
        m_pUnkB8->GetDimensions(fW1, fH1);
        m_pUnkB8->m_oTransform.SetTranslation(fX, fY + fH - fB);
    } else {
        TFLOAT fW1, fH1;
        m_pUnkBC->GetDimensions(fW1, fH1);
        m_pUnkBC->m_oTransform.SetTranslation(fX, fY + fH - fA);
    }
    TUnkGUIElement *pA = &m_pUnkB8->m_oPicture;
    pA->SetDimensions(fW, fB);
    TUnkGUIElement *pB = &m_pUnkBC->m_oPicture;
    pB->SetDimensions(fW, fA);
}

void TUnk7F203F38::Unk18(TINT a_iActive)
{
    if (m_pUnkB8->m_iUnk4C == 0)
        m_pUnkB8->Unk7F20DC08(a_iActive, 1);
    if (m_pUnkBC->m_iUnk4C == 0)
        m_pUnkBC->Unk7F20DC08(a_iActive, 1);
    if (a_iActive == 0) {
        m_pUnkB8->Unk7F20DC08(0, 0);
        m_pUnkBC->Unk7F20DC08(0, 0);
    }
}

void TUnk7F203F38::Unk7F2049D8(TINT a_iRunning)
{
    m_pUnkB8->Unk14(a_iRunning, 0, 1);
    m_pUnkBC->Unk14(a_iRunning, 0, 1);
}

void TUnk7F203F38::Unk7F204A50(TFLOAT a_fUnk)
{
    if (m_pUnkB8)
        m_pUnkB8->m_fUnk74 = a_fUnk;
}

void TUnk7F203F38::Unk7F204A64(TFLOAT a_fUnk)
{
    if (m_pUnkBC)
        m_pUnkBC->m_fUnk74 = a_fUnk;
}

void TUnk7F203F38::Unk7F204A78()
{
    if (m_pUnkB8 && m_pUnkBC) {
        m_pUnkB8->Unk7F20DE58();
        m_pUnkBC->Unk7F20DE58();
    }
}

void TUnk7F203F38::Tick(TFLOAT a_fDeltaTime)
{
    TUnk7F20DA24::Tick(a_fDeltaTime);
}

void TUnk7F203F38::Unk13()
{
    if (m_pUnkB8) {
        m_pUnkB8->m_oPicture.m_iUnk3C = m_uiUnkC0;
        m_pUnkB8->Unk15(m_pUnkBC->Unk16());
    }
}
