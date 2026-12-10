// Unit 0x7F203B2C-0x7F203F38: TUnk7F203B2C.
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

// ---- TUnk7F203B2C: a menu line with a key or a text ----

TUnk7F203B2C::TUnk7F203B2C(TINT a_iCommand, const TWCHAR *a_wszLabel, TFLOAT a_fScale)
    : m_fScale(a_fScale), m_strLabel(a_wszLabel), m_strText()
{
    m_iCommand = a_iCommand;
    m_pText = TNULL;
    m_iFixed = 0;
}

TUnk7F203B2C::TUnk7F203B2C(const TWCHAR *a_wszText, const TWCHAR *a_wszLabel, TFLOAT a_fScale)
    : m_fScale(a_fScale), m_strLabel(a_wszLabel), m_strText(a_wszText)
{
    m_iCommand = 0;
    m_pText = TNULL;
    m_iFixed = 1;
}

TUnk7F203B2C::~TUnk7F203B2C()
{
    if (m_pText) {
        m_pText->RemoveFromParent();
        if (m_pText)
            delete m_pText;
    }
}

void TUnk7F203B2C::Tick(TFLOAT a_fDeltaTime)
{
    TUnkGUIElement::Tick(a_fDeltaTime);
    TINT iValue = m_iUnk3C;
    m_pText->m_iUnk3C = iValue;
}

void TUnk7F203B2C::Unk7F203D2C()
{
    AInputMapManager *pManager = AInputMapManager::ms_pSingleton;
    TINT iPushed = 0;
    if (pManager->m_pActiveInputMap == TNULL) {
        iPushed = 1;
        pManager->PushInputMap((AInputMap *)TUnk7F0115C4::ms_pSingleton->GetCurrentState()->m_pInputMap);
    }
    TINT iDoodad = AInputMapManager::ms_pSingleton->Unk7F02D18C(m_iCommand);
    if (iPushed != 0)
        AInputMapManager::ms_pSingleton->PopInputMap();
    TString16 *pString;
    TINT iAction;
    if (m_iFixed == 0) {
        if (!AInputMapManager::ms_pSingleton->Unk7F02CD4C((AInputMapManager::Doodad)iDoodad, iAction)) {
            pString = &(m_strLabel += TString16("[*not found*]"));
        } else {
            m_strLabel += (const TWCHAR *)L" ";
            m_strLabel += (const TWCHAR *)iAction;
            pString = &m_strLabel;
        }
    } else {
        m_strLabel += (const TWCHAR *)L" ";
        m_strLabel += m_strText;
        pString = &m_strLabel;
    }
    TFLOAT fWidth = TUnk801956C0::ms_pUnk801956C4->GetWidth(pString->GetString(0), m_fScale);
    m_pText = new TUnk7F2AE940();
    Unk7F2AE9D0(m_pText, TUnk801956C0::ms_pUnk801956C4, fWidth);
    TUnk7F2AE940 *pText = m_pText;
    pText->m_iUnk30 = pText->m_iUnk2C = 0;
    pText = m_pText;
    pText->m_pUnk4C = (void *)pString->GetString(0);
    pText->m_iUnk5C = 1;
    m_pText->m_iUnk5C = 1;
    m_pText->m_fUnk54 = m_fScale;
    m_pText->m_iUnk58 = 0;
    AddChildTail(m_pText);
    TFLOAT fW, fH;
    m_pText->GetDimensions(fW, fH);
    SetDimensions(fW, fH);
}
