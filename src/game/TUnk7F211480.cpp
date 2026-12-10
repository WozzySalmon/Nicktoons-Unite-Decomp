// Unit 0x7F211480-0x7F21171C: TUnk7F211480.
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

// ---- TUnk7F211480: a menu entry with a picture ----

TUnk7F211480::TUnk7F211480()
{
    m_pPicture = TNULL;
    m_iUnk5C = 0;
    m_fUnk60 = 0.0f;
}

TUnk7F211480::~TUnk7F211480()
{
    if (m_pPicture) {
        m_pPicture->RemoveFromParent();
        if (m_pPicture)
            delete m_pPicture;
        m_pPicture = TNULL;
    }
}

void TUnk7F211480::Unk7F211560(const TUnk7F211560Record *a_pRecord)
{
    m_fUnk60 = a_pRecord->m_fUnkC;
    m_pPicture = new TUnk7F2AE5C0();
    m_pPicture->Unk7F2AE640(a_pRecord->m_fWidth, a_pRecord->m_fHeight);
    Unk7F2AE710(m_pPicture, a_pRecord->m_pMaterial);
    m_pPicture->m_iUnk3C = a_pRecord->m_uiColour;
    m_pPicture->m_iUnk30 = m_pPicture->m_iUnk2C = 4;
    m_pPicture->m_uiFlags |= 1;
}

void TUnk7F211480::Unk11()
{
    TUnk7F2AE5C0 *pPicture = m_pPicture;
    pPicture->RemoveFromParent();
    AddChildTail(m_pPicture);
    m_iUnk5C = 1;
}

void TUnk7F211480::Unk12()
{
    TUnk7F2AE5C0 *pPicture = m_pPicture;
    pPicture->RemoveFromParent();
    m_iUnk5C = 0;
}

void TUnk7F211480::SetEnabled(TBOOL a_bEnabled)
{
    m_bEnabled = a_bEnabled;
}

void TUnk7F211480::Render()
{
    TUnkGUIElement::Render();
}

TFLOAT TUnk7F211480::Unk17()
{
    return m_fUnk60;
}

TFLOAT TUnk7F211480::Unk18()
{
    return m_fUnk60;
}

void TUnk7F211480::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    m_pPicture->GetDimensions(a_rfWidth, a_rfHeight);
}

void TUnk7F211480::Unk13(TFLOAT a_fUnk)
{
    TUnk7F038B90::Unk13(a_fUnk);
}

TINT TUnk7F211480::Unk16()
{
    return 0;
}
