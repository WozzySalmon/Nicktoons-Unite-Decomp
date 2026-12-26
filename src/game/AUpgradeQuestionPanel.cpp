// Unit 0x7F1D517C-0x7F1D56A0: AUpgradeQuestionPanel, the upgrade info text box, split from game/AWeaponUpgradeInfoState.cpp.
#include <new>
#include "toshi/TColor.h"
// Its "[ERROR] %s is to long..." is the second string of this unit's .rodata.
#include "toshi/TRenderName.h"
#include "toshi/TUtil.h"
#include "toshi/TPString8.h"
#include "game/AGameplayData.h"
#include "game/AWeaponUpgradeInfoState.h"
#include "game/AWeaponUpgradeState.h"
#include "game/AWeaponManager.h"
#include "game/ALocaleString.h"

// The GUI element's vtable pointer is the last word of its own data (0x48).
extern TCHAR g_apszFrameStyle[];

AUpgradeQuestionPanel::AUpgradeQuestionPanel(void *a_pState, const TWCHAR *a_wszText, TINT a_iYesCommand, TINT a_iNoCommand)
    : AUpgradePanel(a_pState), m_iWaitingForAnswer(1), m_iAnswer(0xD), m_iYesCommand(a_iYesCommand), m_iNoCommand(a_iNoCommand)
{
    m_pFrame = TNULL;
    m_pText = TNULL;
    TUtil::MemClear(&m_pHint2, 8);
    Create(1, a_wszText, a_iYesCommand, a_iNoCommand);
}

void AUpgradeQuestionPanel::Create(TINT a_iUnk, const TWCHAR *a_wszText, TINT a_iUnk1, TINT a_iUnk2)
{
    // White and opaque black, written as float colours: their 0.0f stays in
    // f31 for the offsets at the end.
    m_pFrame = new AGUIFrame(MakeColourFromFloats(1.0f, 1.0f, 1.0f, 1.0f), MakeColourFromFloats(0.0f, 0.0f, 0.0f, 1.0f),
                                0, 1, (const TCHAR **)g_apszFrameStyle);
    AddChildTail(m_pFrame);

    m_pText = new T2GUITextBox();
    T2GUIFont *pFont = g_pMenuFont;
    m_pText->SetFont(pFont, pFont->GetTextWidth(a_wszText, 1.0f));
    m_pText->SetText(a_wszText);
    m_pFrame->m_pContent->AddChildTail(m_pText);
    AInputMapManager::ms_pSingleton->PushInputMap(m_pState->m_pInputMap);

    if (m_iWaitingForAnswer == 1) {
        const TWCHAR *pName = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_YES);
        m_pHint2 = new AButtonHint(a_iUnk2, pName, 1.0f);
        m_pHint2->UpdateIcon();
        m_pFrame->m_pContent->AddChildTail(m_pHint2);

        pName = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_NO);
        m_pHint1 = new AButtonHint(a_iUnk1, pName, 1.0f);
        m_pHint1->UpdateIcon();
        m_pFrame->m_pContent->AddChildTail(m_pHint1);
    }

    switch (m_iWaitingForAnswer) {
    case 1:
        m_pText->SetAttachment(4, 4);
        m_pHint1->SetAttachment(7, 8);
        m_pHint1->SetTransform(-5.0f, 0.0f, 0.0f);
        m_pHint2->SetAttachment(7, 6);
        m_pHint2->SetTransform(5.0f, 0.0f, 0.0f);
        break;
    case 0:
        m_pText->SetAttachment(4, 4);
        break;
    }
    AInputMapManager::ms_pSingleton->PopInputMap();
}

AUpgradeQuestionPanel::~AUpgradeQuestionPanel()
{
    if (m_pHint1) {
        m_pHint1->RemoveFromParent();
        delete m_pHint1;
        m_pHint1 = TNULL;
    }
    if (m_pHint2) {
        m_pHint2->RemoveFromParent();
        delete m_pHint2;
        m_pHint2 = TNULL;
    }
    m_pText->RemoveFromParent();
    delete m_pText;
    m_pFrame->RemoveFromParent();
    delete m_pFrame;
}

void AUpgradeQuestionPanel::Layout()
{
    TFLOAT fX, fY;
    GetDimensions(fX, fY);
    m_pFrame->SetDimensions(fX, fY);
    TFLOAT fWidth;
    TFLOAT fUnk;
    m_pFrame->GetMinimumSize(fWidth, fUnk);
    T2GUITextBox *pText = m_pText;
    TINT iShown = 1;
    TFLOAT fNewWidth = fX - (fWidth + fWidth);
    fX = fNewWidth;
    pText->m_fWidth = fNewWidth;
    pText->m_iHeightDirty = iShown;
}

void AUpgradeQuestionPanel::Tick(TFLOAT a_fDeltaTime)
{
}

TBOOL AUpgradeQuestionPanel::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    if (m_iWaitingForAnswer == 1) {
        if (m_iYesCommand == a_iCommand) {
            m_pState->OnAnswer(0xB);
            return TTRUE;
        }
        if (m_iNoCommand == a_iCommand) {
            m_pState->OnAnswer(0xA);
            return TTRUE;
        }
    }
    return TFALSE;
}

TINT AUpgradeQuestionPanel::GetAnswer()
{
    return m_iAnswer;
}
