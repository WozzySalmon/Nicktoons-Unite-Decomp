// Unit 0x7F20E668-0x7F20EFA4: TUnk7F20E668.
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

// ---- TUnk7F20E668: a HUD icon with six children ----

// ---- TUnk7F20E668: the constructor ----

TUnk7F20E668::TUnk7F20E668(TINT a_iUnk, TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    m_pUnkB4 = TNULL;
    m_pUnkB8 = TNULL;
    m_pUnkBC = TNULL;
    m_pUnkC0 = TNULL;
    m_pUnkC4 = TNULL;
    m_pUnkC8 = TNULL;
    m_iUnk11C = 1;
    m_iUnk118 = -1;
    m_fUnkCC = (TFLOAT)a_iUnk;
    TFLOAT fZero = 0.0f;
    const TFLOAT fTextScale = 1.0f;
    TFLOAT fScale = 255.0f;
    m_fUnkD0 = fZero;
    m_iUnk114 = 0;
    TUnk8019565C2C *pBlock = TUnk8019565C::ms_pSingleton->m_pUnk2C;
    TUINT32 uiColour = (TINT)(pBlock->m_fUnk174 * fScale) << 24 | (TINT)(pBlock->m_fUnk178 * fScale) << 16 | (TINT)(pBlock->m_fUnk17C * fScale) << 8 | 0xFF;

    m_pUnkB4 = new TUnk7F20E4B0();
    m_pUnkB4->Unk7F20E544((TINT)TUnk801956C0::ms_pUnk801956C8, T2Locale::ms_pSingleton->GetString(0x161), pBlock->m_fUnk180);
    m_pUnkB4->m_iUnk30 = m_pUnkB4->m_iUnk2C = 3;
    m_pUnkB4->m_oText.m_iUnk30 = m_pUnkB4->m_oText.m_iUnk2C = 3;
    m_pUnkB4->m_oText.m_iUnk3C = uiColour;
    m_pUnkB4->m_oText.m_iUnk58 = 0;
    m_pUnkB4->m_uiFlags |= 1;
    TFLOAT fW1, fH1;
    m_pUnkB4->GetDimensions(fW1, fH1);

    m_pUnkB8 = new TUnk7F2AE5C0();
    m_pUnkB8->Unk7F2AE640(pBlock->m_fUnk180, Unk7F2AD1B8(TUnk801956C0::ms_pUnk801956C8));
    m_pUnkB8->m_iUnk30 = m_pUnkB8->m_iUnk2C = 3;
    m_pUnkB8->m_uiFlags |= 1;
    m_pUnkB8->m_iUnk3C = 0;

    Unk7F0124B0(m_awszUnkD4, 0x20, 0x171, PPropertyValue(0));
    m_iUnk114 = (TINT)TUnk801956C0::ms_pUnk801956C4;
    m_pUnkBC = new TUnk7F20E4B0();
    m_pUnkBC->Unk7F20E544(m_iUnk114, m_awszUnkD4, ((TUnk801956C0 *)m_iUnk114)->GetWidth(m_awszUnkD4, fTextScale));
    m_pUnkBC->m_iUnk30 = m_pUnkBC->m_iUnk2C = 5;
    m_pUnkBC->m_uiFlags |= 1;
    m_pUnkBC->m_oText.m_iUnk3C = uiColour;
    m_pUnkBC->m_oText.m_iUnk58 = 0;
    TFLOAT fW, fH;
    m_pUnkBC->GetDimensions(fW, fH);

    m_pUnkC0 = new TUnk7F2AE5C0();
    m_pUnkC0->Unk7F2AE640(pBlock->m_fUnk184, fH);
    m_pUnkC0->m_iUnk2C = 3;
    m_pUnkC0->m_iUnk30 = 5;
    m_pUnkC0->m_uiFlags |= 1;
    m_pUnkC0->m_iUnk3C = 0;

    TUnk7F2AECAC *pEntry = Unk7F2AECAC("LivesBg");
    m_pUnkC4 = new TUnk7F20E260();
    m_pUnkC4->Unk7F20E338((TFLOAT)(pEntry->m_iUnk10 - pEntry->m_iUnk08), (TFLOAT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C));
    m_pUnkC4->m_iUnk30 = m_pUnkC4->m_iUnk2C = 4;
    m_pUnkC4->Unk7F20E35C(pEntry);
    m_pUnkC4->m_uiFlags |= 1;
    T2GUITransform *pTransform = &m_pUnkC4->m_oTransform;
    TFLOAT fHudScale = pBlock->m_fUnk18C;
    T2GUITransform oTransform;
    oTransform.m_aVectors[0].x = fHudScale;
    oTransform.m_aVectors[0].y = fZero;
    oTransform.m_aVectors[1].x = fZero;
    oTransform.m_aVectors[1].y = fHudScale;
    oTransform.m_aVectors[2].x = fZero;
    oTransform.m_aVectors[2].y = fZero;
    pTransform->PreMultiply(oTransform);
    TFLOAT fW2, fH2;
    m_pUnkC4->GetDimensions(fW2, fH2);

    m_pUnkC8 = new TUnk7F2AE5C0();
    m_pUnkC8->Unk7F2AE640(fW2, fH2);
    m_pUnkC8->m_iUnk30 = m_pUnkC8->m_iUnk2C = 5;
    m_pUnkC8->m_uiFlags |= 1;
    m_pUnkC8->m_iUnk3C = 0;

    m_pUnkB8->AddChildTail(m_pUnkB4);
    AddChildTail(m_pUnkB8);
    m_pUnkC0->AddChildTail(m_pUnkBC);
    m_pUnkC8->AddChildTail(m_pUnkC4);
    m_pUnkC8->AddChildTail(m_pUnkC0);
    AddChildTail(m_pUnkC8);
    Unk7F2AC9D8(a_fWidth, a_fHeight);
    m_uiFlags |= 1;
}

TUnk7F20E668::~TUnk7F20E668()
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
    if (m_pUnkBC) {
        m_pUnkBC->RemoveFromParent();
        if (m_pUnkBC)
            delete m_pUnkBC;
        m_pUnkBC = TNULL;
    }
    if (m_pUnkC0) {
        m_pUnkC0->RemoveFromParent();
        if (m_pUnkC0)
            delete m_pUnkC0;
        m_pUnkC0 = TNULL;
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
}

// Rolls the number up towards m_fUnkCC (the huddata 0x2C block's 0x190 is
// the time it takes), with the counting sound while it moves.
void TUnk7F20E668::Tick(TFLOAT a_fDeltaTime)
{
    if (!(m_fUnkCC <= m_fUnkD0)) {
        m_fUnkD0 += m_fUnkCC * a_fDeltaTime / TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk190;
        TMath::Clip(m_fUnkD0, 0.0f, m_fUnkCC);
        Unk7F20EF38(1);
        Unk7F0124B0(m_awszUnkD4, 0x20, 0x171, PPropertyValue(TMath::Round(m_fUnkD0)));
        m_pUnkBC->GetText()->SetText(m_awszUnkD4);
        if (m_iUnk114) {
            TFLOAT fWidth, fHeight;
            m_pUnkBC->GetText()->GetDimensions(fWidth, fHeight);
            m_pUnkBC->SetDimensions(((TUnk801956C0 *)m_iUnk114)->GetWidth(m_awszUnkD4, 1.0f), fHeight);
            m_pUnkBC->GetText()->SetLayoutWidth(((TUnk801956C0 *)m_iUnk114)->GetWidth(m_awszUnkD4, 1.0f));
        }
    } else {
        Unk7F20EF38(0);
        if (m_iUnk11C == 1) {
            ASoundManager::ms_pSingleton->Unk7F03CBE8(3);
            m_iUnk11C = 0;
        }
    }
    TUnk7F20DA24::Tick(a_fDeltaTime);
}

void TUnk7F20E668::Render()
{
    TUnkGUIElement::Render();
}

void TUnk7F20E668::Unk7F20EF38(TINT a_iOn)
{
    if (a_iOn == 1) {
        if (m_iUnk118 == -1)
            m_iUnk118 = ASoundManager::ms_pSingleton->Unk7F03CBE8(0xC);
    } else if (m_iUnk118 != -1) {
        ASoundManager::ms_pSingleton->Unk7F03D078(m_iUnk118);
        m_iUnk118 = -1;
    }
}
