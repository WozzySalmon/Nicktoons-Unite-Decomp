// Unit 0x7F20D7D0-0x7F20DA24: AGUIQuestionBox.
#include <new>
#include "toshi/TRenderName.h"
#include "game/AGUIQuestionBox.h"

// ---- AGUIQuestionBox: a two-choice prompt box ----

TFLOAT AGUIQuestionBox::UnkStripped(TFLOAT a_fValue, TFLOAT a_fOther)
{
    if (a_fValue == 1.0f)
        return 0.0f;
    return a_fOther < -5.0f ? -5.0f : 5.0f;
}

AGUIQuestionBox::~AGUIQuestionBox()
{
    if (m_pElement2) {
        m_pElement2->RemoveFromParent();
        delete m_pElement2;
        m_pElement2 = TNULL;
    }
    if (m_pElement1) {
        m_pElement1->RemoveFromParent();
        delete m_pElement1;
        m_pElement1 = TNULL;
    }
    m_pText->RemoveFromParent();
    delete m_pText;
    m_pFrame->RemoveFromParent();
    delete m_pFrame;
}

void AGUIQuestionBox::Layout()
{
    TFLOAT fWidth, fHeight;
    GetDimensions(fWidth, fHeight);
    m_pFrame->SetDimensions(fWidth, fHeight);
    TFLOAT fBorderWidth, fBorderHeight;
    m_pFrame->GetMinimumSize(fBorderWidth, fBorderHeight);
    fWidth -= fBorderWidth * 2.0f;
    m_pText->SetLayoutWidth(fWidth);
}

void AGUIQuestionBox::Tick(TFLOAT a_fDeltaTime)
{
}

TBOOL AGUIQuestionBox::OnKey(TINT a_iKey)
{
    if (m_iWaiting == 1 && m_iChoice == 0) {
        if (m_iKeyForChoice2 == a_iKey) {
            m_iChoice = 2;
            return TTRUE;
        }
        if (m_iKeyForChoice1 == a_iKey) {
            m_iChoice = 1;
            return TTRUE;
        }
        return TFALSE;
    }
    return TFALSE;
}

TINT AGUIQuestionBox::GetChoice()
{
    return m_iChoice;
}
