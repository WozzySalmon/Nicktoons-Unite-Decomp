// Unit 0x7F20BF94-0x7F20C4B8: TUnk7F20BF94.
#include <new>
#include "game/TUnk7F20BF94.h"
#include "game/AApplication.h"

// TUnk7F20BF94).
template <>
TINT T2Vector<TUnk7F20C4B8 *, 4>::Size() const;

template <>
TUnk7F20C4B8 *&T2Vector<TUnk7F20C4B8 *, 4>::Back();

template <>
void T2Vector<TUnk7F20C4B8 *, 4>::PopBack();

template <>
void T2Vector<TUnk7F20C4B8 *, 4>::PushBack(TUnk7F20C4B8 *const &a_rItem);

template <>
T2Vector<TUnk7F20C4B8 *, 4>::Iterator T2Vector<TUnk7F20C4B8 *, 4>::Begin();

template <>
T2Vector<TUnk7F20C4B8 *, 4>::Iterator T2Vector<TUnk7F20C4B8 *, 4>::End();

// ---- TUnk7F20BF94: the players' icon row ----

TUnk7F20BF94::TUnk7F20BF94(TFLOAT a_fSpacing)
    : m_fSpacing(a_fSpacing)
{
    TUnk8019565C38 *pScales = TUnk8019565C::ms_pSingleton->m_pUnk38;
    m_aEntries[0].m_iPlayer = 3;
    m_aEntries[0].m_fScale = pScales->m_fUnk10;
    m_aEntries[1].m_iPlayer = 1;
    m_aEntries[1].m_fScale = pScales->m_fUnk0C;
    m_aEntries[2].m_iPlayer = 0;
    m_aEntries[2].m_fScale = pScales->m_fUnk08;
    m_aEntries[3].m_iPlayer = 2;
    m_aEntries[3].m_fScale = pScales->m_fUnk14;
    Init();
}

TUnk7F20BF94::~TUnk7F20BF94()
{
    while (m_oIcons.Size() != 0) {
        if (m_oIcons.Back() != TNULL) {
            m_oIcons.Back()->RemoveFromParent();
            delete m_oIcons.Back();
            m_oIcons.Back() = TNULL;
        }
        m_oIcons.PopBack();
    }
}

void TUnk7F20BF94::Init()
{
    for (TINT i = 0; i < 4; i++) {
        TUnk7F20C4B8 *pIcon = new TUnk7F20C4B8(TUnk80195D14::ms_pSingleton->GetPlayer(m_aEntries[i].m_iPlayer),
                                               m_aEntries[i].m_fScale);
        pIcon->SetAttachment(5, 3);
        m_oIcons.PushBack(pIcon);
    }

    IconVector::Iterator itFirst = m_oIcons.Begin();
    TFLOAT fHeight = 0.0f;
    TFLOAT fWidth = fHeight;
    itFirst.Value()->SetAttachment(3, 3);
    IconVector::Iterator itIcon = m_oIcons.Begin();
    IconVector::Iterator itIconsEnd = m_oIcons.End();
    for (; itIcon != itIconsEnd; ++itIcon) {
        TFLOAT fIconWidth, fIconHeight;
        itIcon.Value()->GetDimensions(fIconWidth, fIconHeight);
        itIcon.Value()->SetDimensions(fIconWidth + m_fSpacing, fIconHeight);
        IconVector::Iterator itSaved = itIcon;
        IconVector::Iterator itNext = ++itIcon;
        itIcon = itSaved;
        if (itNext != itIconsEnd)
            itSaved.Value()->AddChildTail(itNext.Value());
        TFLOAT fNewWidth, fNewHeight;
        itIcon.Value()->GetDimensions(fNewWidth, fNewHeight);
        fWidth += fNewWidth;
        if (!(fNewHeight <= fHeight))
            fHeight = fNewHeight;
    }
    SetDimensions(fWidth, fHeight);
    AddChildTail(m_oIcons.Begin().Value());
    Show();
}

template <>
TINT TUnk7F20BF94::IconVector::Size() const
{
    return m_iNumElements;
}

template <>
TUnk7F20C4B8 *&TUnk7F20BF94::IconVector::Back()
{
    return m_aItems[m_iNumElements - 1];
}

template <>
void TUnk7F20BF94::IconVector::PopBack()
{
    m_iNumElements--;
    m_aItems[m_iNumElements] = TNULL;
}

template <>
void TUnk7F20BF94::IconVector::PushBack(TUnk7F20C4B8 *const &a_rItem)
{
    m_aItems[m_iNumElements] = a_rItem;
    m_iNumElements++;
}

template <>
TUnk7F20BF94::IconVector::Iterator TUnk7F20BF94::IconVector::Begin()
{
    return Iterator(0, this);
}

template <>
TUnk7F20BF94::IconVector::Iterator TUnk7F20BF94::IconVector::End()
{
    return Iterator(m_iNumElements, this);
}
