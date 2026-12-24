// Unit 0x7F1D517C-0x7F1D56A0: AUpgradeQuestionPanel, the upgrade info text box, split from game/AWeaponUpgradeInfoState.cpp.
#include <new>
#include "toshi/TColor.h"
// Its "[ERROR] %s is to long..." is the second string of this unit's .rodata.
#include "toshi/TRenderName.h"
#include "toshi/TUtil.h"
#include "toshi/TPString8.h"
#include "game/AWeaponFlareGunImpl.h"
#include "game/AWeaponUpgradeInfoState.h"
#include "game/AWeaponUpgradeState.h"
#include "game/AWeaponManager.h"

// The GUI element's vtable pointer is the last word of its own data (0x48).
extern TCHAR lbl_800A5004[];

AUpgradeQuestionPanel::AUpgradeQuestionPanel(void *a_pUnk, const TWCHAR *a_wszText, TINT a_iUnk1, TINT a_iUnk2)
    : AUpgradePanel(a_pUnk), m_iUnk50(1), m_iUnk54(0xD), m_iUnk68(a_iUnk1), m_iUnk6C(a_iUnk2)
{
    m_pUnk58 = TNULL;
    m_pUnk5C = TNULL;
    TUtil::MemClear(&m_pUnk60, 8);
    Create(1, a_wszText, a_iUnk1, a_iUnk2);
}

void AUpgradeQuestionPanel::Create(TINT a_iUnk, const TWCHAR *a_wszText, TINT a_iUnk1, TINT a_iUnk2)
{
    // White and opaque black, written as float colours: their 0.0f stays in
    // f31 for the offsets at the end.
    m_pUnk58 = new AGUIFrame(Unk7F211480Colour(1.0f, 1.0f, 1.0f, 1.0f), Unk7F211480Colour(0.0f, 0.0f, 0.0f, 1.0f),
                                0, 1, (const TCHAR **)lbl_800A5004);
    AddChildTail(m_pUnk58);

    m_pUnk5C = new T2GUITextBox();
    AMenuFont *pFont = AMenuFont::ms_pSingleton;
    m_pUnk5C->SetFont(pFont, pFont->GetWidth(a_wszText, 1.0f));
    m_pUnk5C->SetText(a_wszText);
    m_pUnk58->m_pContent->AddChildTail(m_pUnk5C);
    AInputMapManagerView::ms_pSingleton->Unk7F02D464(m_pUnk4C->m_pInputMap);

    if (m_iUnk50 == 1) {
        const TWCHAR *pName = T2Locale::ms_pSingleton->GetString(0x156);
        m_pUnk60 = new AButtonHint(a_iUnk2, pName, 1.0f);
        m_pUnk60->UpdateIcon();
        m_pUnk58->m_pContent->AddChildTail(m_pUnk60);

        pName = T2Locale::ms_pSingleton->GetString(0x157);
        m_pUnk64 = new AButtonHint(a_iUnk1, pName, 1.0f);
        m_pUnk64->UpdateIcon();
        m_pUnk58->m_pContent->AddChildTail(m_pUnk64);
    }

    switch (m_iUnk50) {
    case 1:
        m_pUnk5C->SetAttachment(4, 4);
        m_pUnk64->SetAttachment(7, 8);
        m_pUnk64->SetTransform(-5.0f, 0.0f, 0.0f);
        m_pUnk60->SetAttachment(7, 6);
        m_pUnk60->SetTransform(5.0f, 0.0f, 0.0f);
        break;
    case 0:
        m_pUnk5C->SetAttachment(4, 4);
        break;
    }
    AInputMapManagerView::ms_pSingleton->Unk7F02D4A8();
}

AUpgradeQuestionPanel::~AUpgradeQuestionPanel()
{
    if (m_pUnk64) {
        m_pUnk64->RemoveFromParent();
        delete m_pUnk64;
        m_pUnk64 = TNULL;
    }
    if (m_pUnk60) {
        m_pUnk60->RemoveFromParent();
        delete m_pUnk60;
        m_pUnk60 = TNULL;
    }
    m_pUnk5C->RemoveFromParent();
    delete m_pUnk5C;
    m_pUnk58->RemoveFromParent();
    delete m_pUnk58;
}

void AUpgradeQuestionPanel::Layout()
{
    TFLOAT fX, fY;
    GetDimensions(fX, fY);
    m_pUnk58->SetDimensions(fX, fY);
    TFLOAT fWidth;
    TFLOAT fUnk;
    m_pUnk58->GetMinimumSize(fWidth, fUnk);
    T2GUITextBox *pText = m_pUnk5C;
    TINT iShown = 1;
    TFLOAT fNewWidth = fX - (fWidth + fWidth);
    fX = fNewWidth;
    pText->m_fUnk34 = fNewWidth;
    pText->m_iHeightDirty = iShown;
}

void AUpgradeQuestionPanel::Tick(TFLOAT a_fDeltaTime)
{
}

TBOOL AUpgradeQuestionPanel::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    if (m_iUnk50 == 1) {
        if (m_iUnk68 == a_iCommand) {
            m_pUnk4C->OnAnswer(0xB);
            return TTRUE;
        }
        if (m_iUnk6C == a_iCommand) {
            m_pUnk4C->OnAnswer(0xA);
            return TTRUE;
        }
    }
    return TFALSE;
}

TINT AUpgradeQuestionPanel::GetAnswer()
{
    return m_iUnk54;
}
