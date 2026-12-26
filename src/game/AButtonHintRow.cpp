// Unit 0x7F2034D0-0x7F203B2C: AButtonHintRow.
#include <new>
#include "game/ALoadingScreenState.h"
#include "game/AButtonHintRow.h"
#include "game/ALocaleString.h"

template <>
TINT T2Vector<AButtonHint *, 5>::Size() const;

template <>
AButtonHint *&T2Vector<AButtonHint *, 5>::Back();

template <>
void T2Vector<AButtonHint *, 5>::PopBack();

template <>
T2Vector<AButtonHintText, 5>::Iterator T2Vector<AButtonHintText, 5>::Begin();

template <>
T2Vector<AButtonHintText, 5>::Iterator T2Vector<AButtonHintText, 5>::End();

template <>
void T2Vector<AButtonHint *, 5>::PushBack(AButtonHint *const &a_rItem);

template <>
T2Vector<AButtonHint *, 5>::Iterator T2Vector<AButtonHint *, 5>::Begin();

template <>
T2Vector<AButtonHint *, 5>::Iterator T2Vector<AButtonHint *, 5>::End();

template <>
void T2Vector<AButtonHintText, 5>::PushBack(const AButtonHintText &a_rItem);

// ---- AButtonHintRow: a row of menu lines from a text record ----

struct AButtonHintSource {
    const AButtonHintText *m_pLines;
    TINT m_iNumLines;
};

extern const AButtonHintText g_aMenuText0[];
extern const AButtonHintText g_aMenuText1[];
extern const AButtonHintText g_aMenuText2[];
extern const AButtonHintText g_aMenuText3[];
extern const AButtonHintText g_aMenuText5[];
extern const AButtonHintText g_aMenuText4[];
extern const AButtonHintSource g_aMenuTexts[6];

// The text records GetMenuText copies: the button and text of each line
// (global: the original has them before the functions' constants).
const AButtonHintText g_aMenuText0[] = { { 1, ALocaleString::Dialog_Confirm, 1.0f }, { 2, ALocaleString::Dialog_Cancel, 1.0f } };
const AButtonHintText g_aMenuText1[] = { { 1, ALocaleString::Dialog_Confirm, 1.0f }, { 2, ALocaleString::Dialog_Cancel, 1.0f } };
const AButtonHintText g_aMenuText2[] = { { 1, ALocaleString::Dialog_Confirm, 1.0f }, { 2, ALocaleString::Dialog_Cancel, 1.0f } };
const AButtonHintText g_aMenuText3[] = { { 1, ALocaleString::Dialog_Confirm, 1.0f } };
const AButtonHintText g_aMenuText5[] = { { 6, ALocaleString::MENU_PREVIOUS, 1.0f }, { 1, ALocaleString::MENU_NEXT, 1.0f }, { 2, ALocaleString::MENU_EXIT, 1.0f } };
const AButtonHintText g_aMenuText4[] = { { 1, ALocaleString::Dialog_Confirm, 1.0f }, { 2, ALocaleString::Dialog_Cancel, 1.0f }, { 0, 0, 0.0f } };
const AButtonHintSource g_aMenuTexts[6] = {
    { g_aMenuText0, 2 }, { g_aMenuText1, 2 }, { g_aMenuText2, 2 }, { g_aMenuText3, 1 }, { g_aMenuText4, 3 }, { g_aMenuText5, 3 },
};

AButtonHintRow::AButtonHintRow(AButtonHintTexts a_oText, TFLOAT a_fSpacing)
{
    m_fSpacing = a_fSpacing;
    Init(a_oText);
}

AButtonHintRow::~AButtonHintRow()
{
    while (m_oLines.Size() != 0) {
        if (m_oLines.Back() != TNULL) {
            m_oLines.Back()->RemoveFromParent();
            delete m_oLines.Back();
            m_oLines.Back() = TNULL;
        }
        m_oLines.PopBack();
    }
}

void AButtonHintRow::Init(AButtonHintTexts a_oText)
{
    AButtonHintTexts::Iterator it = a_oText.Begin();
    AButtonHintTexts::Iterator itEnd = a_oText.End();
    for (; it != itEnd; ++it) {
        AButtonHint *pLine = new AButtonHint(it.Value().m_iCommand,
            T2Locale::ms_pSingleton->GetString(it.Value().m_iStringId), it.Value().m_fScale);
        pLine->UpdateIcon();
        pLine->SetAttachment(5, 3);
        m_oLines.PushBack(pLine);
    }

    LineVector::Iterator itFirst = m_oLines.Begin();
    TFLOAT fHeight = 0.0f;
    TFLOAT fWidth = fHeight;
    itFirst.Value()->SetAttachment(3, 3);
    LineVector::Iterator itLine = m_oLines.Begin();
    LineVector::Iterator itLinesEnd = m_oLines.End();
    for (; itLine != itLinesEnd; ++itLine) {
        TFLOAT fLineWidth, fLineHeight;
        itLine.Value()->GetDimensions(fLineWidth, fLineHeight);
        itLine.Value()->SetDimensions(fLineWidth + m_fSpacing, fLineHeight);
        LineVector::Iterator itSaved = itLine;
        LineVector::Iterator itNext = ++itLine;
        itLine = itSaved;
        if (itNext != itLinesEnd)
            itLine.Value()->AddChildTail(itNext.Value());
        TFLOAT fNewWidth, fNewHeight;
        itLine.Value()->GetDimensions(fNewWidth, fNewHeight);
        fWidth += fNewWidth;
        if (fNewHeight > fHeight)
            fHeight = fNewHeight;
    }
    SetDimensions(fWidth, fHeight);
    AddChildTail(m_oLines.Begin().Value());
    Show();
}

TBOOL GetMenuText(TUINT a_uiIndex, AButtonHintTexts *a_pText)
{
    if (a_uiIndex <= 5) {
        AButtonHintSource oSource = g_aMenuTexts[a_uiIndex];
        const AButtonHintText *pLine = oSource.m_pLines;
        for (TINT i = 0; i < oSource.m_iNumLines; i++)
            a_pText->PushBack(pLine[i]);
        return TTRUE;
    }
    return TFALSE;
}

template <>
TINT AButtonHintRow::LineVector::Size() const
{
    return m_iNumElements;
}

template <>
AButtonHint *&AButtonHintRow::LineVector::Back()
{
    return m_aItems[m_iNumElements - 1];
}

template <>
void AButtonHintRow::LineVector::PopBack()
{
    m_iNumElements--;
    m_aItems[m_iNumElements] = TNULL;
}

template <>
T2Vector<AButtonHintText, 5>::Iterator T2Vector<AButtonHintText, 5>::Begin()
{
    return Iterator(0, this);
}

template <>
T2Vector<AButtonHintText, 5>::Iterator T2Vector<AButtonHintText, 5>::End()
{
    return Iterator(m_iNumElements, this);
}

template <>
void AButtonHintRow::LineVector::PushBack(AButtonHint *const &a_rItem)
{
    m_aItems[m_iNumElements] = a_rItem;
    m_iNumElements++;
}

template <>
AButtonHintRow::LineVector::Iterator AButtonHintRow::LineVector::Begin()
{
    return Iterator(0, this);
}

template <>
AButtonHintRow::LineVector::Iterator AButtonHintRow::LineVector::End()
{
    return Iterator(m_iNumElements, this);
}

template <>
void T2Vector<AButtonHintText, 5>::PushBack(const AButtonHintText &a_rItem)
{
    m_aItems[m_iNumElements] = a_rItem;
    m_iNumElements++;
}
