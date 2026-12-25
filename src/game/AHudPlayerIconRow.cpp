// Unit 0x7F20BF94-0x7F20C4B8: AHudPlayerIconRow.
#include <new>
#include "game/AHudPlayerIconRow.h"
#include "game/AApplication.h"

// AHudPlayerIconRow).
template <>
TINT T2Vector<AHudPlayerIcon *, 4>::Size() const;

template <>
AHudPlayerIcon *&T2Vector<AHudPlayerIcon *, 4>::Back();

template <>
void T2Vector<AHudPlayerIcon *, 4>::PopBack();

template <>
void T2Vector<AHudPlayerIcon *, 4>::PushBack(AHudPlayerIcon *const &a_rItem);

template <>
T2Vector<AHudPlayerIcon *, 4>::Iterator T2Vector<AHudPlayerIcon *, 4>::Begin();

template <>
T2Vector<AHudPlayerIcon *, 4>::Iterator T2Vector<AHudPlayerIcon *, 4>::End();

// ---- AHudPlayerIconRow: the players' icon row ----

AHudPlayerIconRow::AHudPlayerIconRow(TFLOAT a_fSpacing)
    : m_fSpacing(a_fSpacing)
{
    AHudPlayerIconData *pScales = AHudData::ms_pSingleton->m_pPlayerIcons;
    m_aEntries[0].m_iPlayer = 3;
    m_aEntries[0].m_fScale = pScales->m_fIconScale0;
    m_aEntries[1].m_iPlayer = 1;
    m_aEntries[1].m_fScale = pScales->m_fIconScale1;
    m_aEntries[2].m_iPlayer = 0;
    m_aEntries[2].m_fScale = pScales->m_fIconScale2;
    m_aEntries[3].m_iPlayer = 2;
    m_aEntries[3].m_fScale = pScales->m_fIconScale3;
    Init();
}

AHudPlayerIconRow::~AHudPlayerIconRow()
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

void AHudPlayerIconRow::Init()
{
    for (TINT i = 0; i < 4; i++) {
        AHudPlayerIcon *pIcon = new AHudPlayerIcon(APlayerManager::ms_pSingleton->GetPlayer(m_aEntries[i].m_iPlayer),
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
        if (fNewHeight > fHeight)
            fHeight = fNewHeight;
    }
    SetDimensions(fWidth, fHeight);
    AddChildTail(m_oIcons.Begin().Value());
    Show();
}

template <>
TINT AHudPlayerIconRow::IconVector::Size() const
{
    return m_iNumElements;
}

template <>
AHudPlayerIcon *&AHudPlayerIconRow::IconVector::Back()
{
    return m_aItems[m_iNumElements - 1];
}

template <>
void AHudPlayerIconRow::IconVector::PopBack()
{
    m_iNumElements--;
    m_aItems[m_iNumElements] = TNULL;
}

template <>
void AHudPlayerIconRow::IconVector::PushBack(AHudPlayerIcon *const &a_rItem)
{
    m_aItems[m_iNumElements] = a_rItem;
    m_iNumElements++;
}

template <>
AHudPlayerIconRow::IconVector::Iterator AHudPlayerIconRow::IconVector::Begin()
{
    return Iterator(0, this);
}

template <>
AHudPlayerIconRow::IconVector::Iterator AHudPlayerIconRow::IconVector::End()
{
    return Iterator(m_iNumElements, this);
}
