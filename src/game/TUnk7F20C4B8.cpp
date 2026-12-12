// Unit 0x7F20C4B8-0x7F20CD9C: TUnk7F20C4B8.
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

// ---- TUnk7F20C4B8: a player's HUD icon ----

TUnk7F20C4B8::TUnk7F20C4B8(APlayerEntity *a_pPlayer, TFLOAT a_fScale)
    : m_pFont(TNULL), m_pUnkB8(TNULL), m_pUnkBC(TNULL), m_pUnkC0(TNULL), m_pUnkC4(TNULL), m_pUnkC8(TNULL),
      m_iUnkCC(0), m_pPlayer(a_pPlayer), m_iUnkD4(4)
{
    const TFLOAT fTextScale = 1.0f;
    TUnk8019565C38 *pBlock = TUnk8019565C::ms_pSingleton->m_pUnk38;
    m_pFont = TUnk801956C0::ms_pUnk801956C4;
    Unk7F20CD20(a_pPlayer);
    Unk7F0124B0(m_awszUnkD8, 0x20, 0x5D, PPropertyValue(m_iUnkCC));
    TUINT32 uiColour = (TINT)(pBlock->m_fNameR * 255.0f) << 24 | (TINT)(pBlock->m_fNameG * 255.0f) << 16 |
                       (TINT)(pBlock->m_fNameB * 255.0f) << 8 | 0xFF;

    m_pUnkB8 = new TUnk7F20E4B0();
    m_pUnkB8->Unk7F20E544((TINT)m_pFont, m_awszUnkD8, m_pFont->GetWidth(m_awszUnkD8, fTextScale));
    m_pUnkB8->m_iUnk30 = m_pUnkB8->m_iUnk2C = 8;
    m_pUnkB8->m_uiFlags |= 1;
    m_pUnkB8->m_oTransform.Scale(pBlock->m_fNameScale, pBlock->m_fNameScale);
    m_pUnkB8->m_oText.m_iUnk3C = uiColour;
    m_pUnkB8->m_oText.SetFixedSize(1, pBlock->m_fNameWidth, m_pFont->GetLineHeight());
    m_pUnkB8->SetDimensions(pBlock->m_fNameWidth, m_pFont->GetLineHeight());
    m_pUnkB8->m_oText.SetUnk58(0);

    TUnk7F2AECAC *pEntry = TUnk80195DE0::ms_pSingleton->Unk7F209A9C(a_pPlayer->m_pUnk318);
    m_pUnkBC = new TUnk7F20E260();
    m_pUnkBC->Unk7F20E338((TFLOAT)(pEntry->m_iUnk10 - pEntry->m_iUnk08), (TFLOAT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C));
    m_pUnkBC->m_iUnk30 = 7;
    m_pUnkBC->m_iUnk2C = 4;
    m_pUnkBC->Unk7F20E35C(pEntry);
    m_pUnkBC->m_uiFlags |= 1;
    m_pUnkBC->Unk7F2AC944(pBlock->m_fUnk48, pBlock->m_fUnk44, 0.0f);
    m_pUnkBC->m_oTransform.Scale(a_fScale, a_fScale);

    m_pUnkC0 = new TUnk7F20E260();
    m_pUnkC0->Unk7F20E338((TFLOAT)(pEntry->m_iUnk10 - pEntry->m_iUnk08), (TFLOAT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C));
    m_pUnkC0->SetAttachment(4, 7);
    m_pUnkC0->Unk7F20E35C(pEntry);
    m_pUnkC0->m_uiFlags |= 1;
    m_pUnkC0->Unk7F2AC944(pBlock->m_fUnk48 - pBlock->m_fUnk50, pBlock->m_fUnk44 + pBlock->m_fUnk54, 0.0f);
    m_pUnkC0->m_oTransform.Scale(a_fScale, a_fScale);
    m_pUnkC0->m_oPicture.m_iUnk3C = 0xFF;

    TUnk7F2AECAC *pArrow = Unk7F2AECAC("SelectArrow");
    m_pUnkC4 = new TUnk7F20E260();
    m_pUnkC4->Unk7F20E338((TFLOAT)(pArrow->m_iUnk10 - pArrow->m_iUnk08), (TFLOAT)(pArrow->m_iUnk14 - pArrow->m_iUnk0C));
    m_pUnkC4->m_iUnk30 = m_pUnkC4->m_iUnk2C = 7;
    m_pUnkC4->Unk7F20E35C(pArrow);
    m_pUnkC4->m_uiFlags |= 1;
    m_pUnkC4->m_oTransform.Scale(pBlock->m_fArrowScale, pBlock->m_fArrowScale);
    TFLOAT fWidth, fHeight;
    m_pUnkC4->GetDimensions(fWidth, fHeight);

    m_pUnkC8 = new TUnk7F2AE5C0();
    m_pUnkC8->Unk7F2AE640(fWidth, fHeight);
    m_pUnkC8->m_iUnk30 = m_pUnkC8->m_iUnk2C = 6;
    m_pUnkC8->m_uiFlags |= 1;
    m_pUnkC8->m_iUnk3C = 0;
    SetDimensions(pBlock->m_fWidth, pBlock->m_fHeight);
    m_pUnkC8->AddChildTail(m_pUnkC4);
    m_pUnkC8->AddChildTail(m_pUnkC0);
    m_pUnkC8->AddChildTail(m_pUnkBC);
    AddChildTail(m_pUnkC8);
    AddChildTail(m_pUnkB8);
}

TUnk7F20C4B8::~TUnk7F20C4B8()
{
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
    if (m_pUnkC4) {
        m_pUnkC4->RemoveFromParent();
        if (m_pUnkC4)
            delete m_pUnkC4;
        m_pUnkC4 = TNULL;
    }
    if (m_pUnkC8) {
        m_pUnkC8->RemoveFromParent();
        if (m_pUnkC8)
            delete m_pUnkC8;
        m_pUnkC8 = TNULL;
    }
    if (m_pUnkB8) {
        m_pUnkB8->RemoveFromParent();
        if (m_pUnkB8)
            delete m_pUnkB8;
        m_pUnkB8 = TNULL;
    }
}

void TUnk7F20C4B8::Tick(TFLOAT a_fDeltaTime)
{
    if (m_pPlayer) {
        TINT iController = m_pPlayer->m_iUnk314;
        if (iController != 4) {
            if (m_iUnkD4 != iController) {
                Unk7F20CD88(TUnk80195D14::ms_pSingleton->Unk7F1C7440(iController));
                m_pUnkC4->m_uiFlags |= 1;
            }
        } else if (m_pUnkC4->IsVisible() == TTRUE) {
            m_pUnkC4->m_uiFlags &= ~1;
        }
        m_iUnkD4 = iController;
    }
    TUnk7F20DA24::Tick(a_fDeltaTime);
}

void TUnk7F20C4B8::Unk7F20CD20(APlayerEntity *a_pPlayer)
{
    if (TUnk80195D1C::IsSingletonCreated() == TTRUE) {
        if (a_pPlayer->m_iUnk314 != 4)
            m_iUnkCC = TUnk80195D1C::ms_pSingleton->Unk7F1C77F8(a_pPlayer->m_iUnk314);
        else
            m_iUnkCC = 0;
    }
}

void TUnk7F20C4B8::Unk7F20CD88(TUINT32 a_uiColour)
{
    if (m_pUnkC4)
        m_pUnkC4->m_oPicture.m_iUnk3C = a_uiColour;
}
