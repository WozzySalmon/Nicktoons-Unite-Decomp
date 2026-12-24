// Unit 0x7F203B2C-0x7F203F38: TUnk7F203B2C.
#include <new>
#include "game/ALoadingScreenState.h"
#include "game/TUnk7F203B2C.h"
#include "game/TUnk801956C0.h"
#include "game/T2GUITextBox.h"
#include "toshi/TString16.h"
#include "game/AInputMapManager.h"
#include "game/AApplication.h"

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
    T2GUIElement::Tick(a_fDeltaTime);
    TINT iValue = m_iUnk3C;
    m_pText->m_iUnk3C = iValue;
}

void TUnk7F203B2C::Unk7F203D2C()
{
    AInputMapManager *pManager = AInputMapManager::ms_pSingleton;
    TINT iPushed = 0;
    if (pManager->m_pActiveInputMap == TNULL) {
        iPushed = 1;
        pManager->PushInputMap((AInputMap *)AGameStateController::ms_pSingleton->GetCurrentState()->m_pInputMap);
    }
    TINT iDoodad = AInputMapManager::ms_pSingleton->GetCommandDoodad(m_iCommand);
    if (iPushed != 0)
        AInputMapManager::ms_pSingleton->PopInputMap();
    TINT iAction;
    if (m_iFixed == 0) {
        if (!AInputMapManager::ms_pSingleton->FindAction((AInputMapManager::Doodad)iDoodad, iAction)) {
            m_strLabel += TString16("[*not found*]");
        } else {
            m_strLabel += TS16_LITERAL("\000 \000");
            m_strLabel += (const TWCHAR *)iAction;
        }
    } else {
        m_strLabel += TS16_LITERAL("\000 \000");
        m_strLabel += m_strText;
    }
    TFLOAT fWidth = TUnk801956C0::ms_pUnk801956C4->GetWidth(m_strLabel.GetString(0), m_fScale);
    m_pText = new T2GUITextBox();
    Unk7F2AE9D0(m_pText, TUnk801956C0::ms_pUnk801956C4, fWidth);
    T2GUITextBox *pText = m_pText;
    pText->m_iUnk30 = pText->m_iUnk2C = 0;
    m_pText->SetText(m_strLabel.GetString(0));
    m_pText->SetScale(m_fScale);
    m_pText->SetUnk58(0);
    AddChildTail(m_pText);
    TFLOAT fW, fH;
    m_pText->GetDimensions(fW, fH);
    SetDimensions(fW, fH);
}
