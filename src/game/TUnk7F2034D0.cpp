// Unit 0x7F2034D0-0x7F203B2C: TUnk7F2034D0.
#include <new>
#include "game/ALoadingScreenState.h"
#include "game/TUnk7F2034D0.h"

template <>
TINT T2Vector<TUnk7F203B2C *, 5>::Size() const;

template <>
TUnk7F203B2C *&T2Vector<TUnk7F203B2C *, 5>::Back();

template <>
void T2Vector<TUnk7F203B2C *, 5>::PopBack();

template <>
T2Vector<TUnk7F2103A4Line, 5>::Iterator T2Vector<TUnk7F2103A4Line, 5>::Begin();

template <>
T2Vector<TUnk7F2103A4Line, 5>::Iterator T2Vector<TUnk7F2103A4Line, 5>::End();

template <>
void T2Vector<TUnk7F203B2C *, 5>::PushBack(TUnk7F203B2C *const &a_rItem);

template <>
T2Vector<TUnk7F203B2C *, 5>::Iterator T2Vector<TUnk7F203B2C *, 5>::Begin();

template <>
T2Vector<TUnk7F203B2C *, 5>::Iterator T2Vector<TUnk7F203B2C *, 5>::End();

template <>
void T2Vector<TUnk7F2103A4Line, 5>::PushBack(const TUnk7F2103A4Line &a_rItem);

// ---- TUnk7F2034D0: a row of menu lines from a text record ----

struct TUnk7F2103A4Source {
    const TUnk7F2103A4Line *m_pLines;
    TINT m_iNumLines;
};

extern const TUnk7F2103A4Line g_aMenuText0[];
extern const TUnk7F2103A4Line g_aMenuText1[];
extern const TUnk7F2103A4Line g_aMenuText2[];
extern const TUnk7F2103A4Line g_aMenuText3[];
extern const TUnk7F2103A4Line g_aMenuText5[];
extern const TUnk7F2103A4Line g_aMenuText4[];
extern const TUnk7F2103A4Source g_aMenuTexts[6];

// The text records Unk7F2039CC copies: the button and text of each line
// (global: the original has them before the functions' constants).
const TUnk7F2103A4Line g_aMenuText0[] = { { 1, 0x60, 1.0f }, { 2, 0x61, 1.0f } };
const TUnk7F2103A4Line g_aMenuText1[] = { { 1, 0x60, 1.0f }, { 2, 0x61, 1.0f } };
const TUnk7F2103A4Line g_aMenuText2[] = { { 1, 0x60, 1.0f }, { 2, 0x61, 1.0f } };
const TUnk7F2103A4Line g_aMenuText3[] = { { 1, 0x60, 1.0f } };
const TUnk7F2103A4Line g_aMenuText5[] = { { 6, 0x158, 1.0f }, { 1, 0x159, 1.0f }, { 2, 0x162, 1.0f } };
const TUnk7F2103A4Line g_aMenuText4[] = { { 1, 0x60, 1.0f }, { 2, 0x61, 1.0f }, { 0, 0, 0.0f } };
const TUnk7F2103A4Source g_aMenuTexts[6] = {
    { g_aMenuText0, 2 }, { g_aMenuText1, 2 }, { g_aMenuText2, 2 }, { g_aMenuText3, 1 }, { g_aMenuText4, 3 }, { g_aMenuText5, 3 },
};

TUnk7F2034D0::TUnk7F2034D0(TUnk7F2103A4 a_oText, TFLOAT a_fSpacing)
{
    m_fSpacing = a_fSpacing;
    Init(a_oText);
}

TUnk7F2034D0::~TUnk7F2034D0()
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

void TUnk7F2034D0::Init(TUnk7F2103A4 a_oText)
{
    TUnk7F2103A4::Iterator it = a_oText.Begin();
    TUnk7F2103A4::Iterator itEnd = a_oText.End();
    for (; it != itEnd; ++it) {
        TUnk7F203B2C *pLine = new TUnk7F203B2C(it.Value().m_iCommand,
            T2Locale::ms_pSingleton->GetString(it.Value().m_iStringId), it.Value().m_fScale);
        pLine->Unk7F203D2C();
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
        if (!(fNewHeight <= fHeight))
            fHeight = fNewHeight;
    }
    SetDimensions(fWidth, fHeight);
    AddChildTail(m_oLines.Begin().Value());
    Show();
}

TBOOL Unk7F2039CC(TUINT a_uiIndex, TUnk7F2103A4 *a_pText)
{
    if (a_uiIndex <= 5) {
        TUnk7F2103A4Source oSource = g_aMenuTexts[a_uiIndex];
        const TUnk7F2103A4Line *pLine = oSource.m_pLines;
        for (TINT i = 0; i < oSource.m_iNumLines; i++)
            a_pText->PushBack(pLine[i]);
        return TTRUE;
    }
    return TFALSE;
}

template <>
TINT TUnk7F2034D0::LineVector::Size() const
{
    return m_iNumElements;
}

template <>
TUnk7F203B2C *&TUnk7F2034D0::LineVector::Back()
{
    return m_aItems[m_iNumElements - 1];
}

template <>
void TUnk7F2034D0::LineVector::PopBack()
{
    m_iNumElements--;
    m_aItems[m_iNumElements] = TNULL;
}

template <>
T2Vector<TUnk7F2103A4Line, 5>::Iterator T2Vector<TUnk7F2103A4Line, 5>::Begin()
{
    return Iterator(0, this);
}

template <>
T2Vector<TUnk7F2103A4Line, 5>::Iterator T2Vector<TUnk7F2103A4Line, 5>::End()
{
    return Iterator(m_iNumElements, this);
}

template <>
void TUnk7F2034D0::LineVector::PushBack(TUnk7F203B2C *const &a_rItem)
{
    m_aItems[m_iNumElements] = a_rItem;
    m_iNumElements++;
}

template <>
TUnk7F2034D0::LineVector::Iterator TUnk7F2034D0::LineVector::Begin()
{
    return Iterator(0, this);
}

template <>
TUnk7F2034D0::LineVector::Iterator TUnk7F2034D0::LineVector::End()
{
    return Iterator(m_iNumElements, this);
}

template <>
void T2Vector<TUnk7F2103A4Line, 5>::PushBack(const TUnk7F2103A4Line &a_rItem)
{
    m_aItems[m_iNumElements] = a_rItem;
    m_iNumElements++;
}
