// Unit 0x7F218EAC-0x7F219740: a column of one element per player,
// TUnk7F218EAC (include/game/TUnk7F218EAC.h), and its T2Vector's template
// copies.

#include <new>
#include "game/TUnk7F20EFA4.h"
#include "toshi/TMemory.h"
#include "game/TUnk7F218EAC.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk80195D1C.h"
#include "game/TUnk8019565C.h"
#include "game/APlayerEntity.h"

template <>
TINT TUnk7F218EAC::ItemList::Size() const;
template <>
TUnk7F219740 *&TUnk7F218EAC::ItemList::Back();
template <>
void TUnk7F218EAC::ItemList::PopBack();
template <>
void TUnk7F218EAC::ItemList::PushBack(TUnk7F219740 *const &a_rItem);
template <>
TUnk7F218EAC::ItemList::Iterator TUnk7F218EAC::ItemList::Begin();
template <>
TUnk7F218EAC::ItemList::Iterator TUnk7F218EAC::ItemList::End();

TUnk7F218EAC::TUnk7F218EAC(TFLOAT a_fSpacing)
    : m_fSpacing(a_fSpacing)
{
    Entry *pEntry;

    pEntry = &m_aEntries[0];
    pEntry->m_pPlayer = Unk7F2195C4(0);
    if (pEntry->m_pPlayer) {
        pEntry->m_fUnk4 = Unk7F219568(pEntry->m_pPlayer->m_pUnk318);
        pEntry->m_iUnk8 = Unk7F219518(pEntry->m_pPlayer->m_iUnk314);
    }
    pEntry = &m_aEntries[1];
    pEntry->m_pPlayer = Unk7F2195C4(1);
    if (pEntry->m_pPlayer) {
        pEntry->m_fUnk4 = Unk7F219568(pEntry->m_pPlayer->m_pUnk318);
        pEntry->m_iUnk8 = Unk7F219518(pEntry->m_pPlayer->m_iUnk314);
    }
    pEntry = &m_aEntries[2];
    pEntry->m_pPlayer = Unk7F2195C4(2);
    if (pEntry->m_pPlayer) {
        pEntry->m_fUnk4 = Unk7F219568(pEntry->m_pPlayer->m_pUnk318);
        pEntry->m_iUnk8 = Unk7F219518(pEntry->m_pPlayer->m_iUnk314);
    }
    pEntry = &m_aEntries[3];
    pEntry->m_pPlayer = Unk7F2195C4(3);
    if (pEntry->m_pPlayer) {
        pEntry->m_fUnk4 = Unk7F219568(pEntry->m_pPlayer->m_pUnk318);
        pEntry->m_iUnk8 = Unk7F219518(pEntry->m_pPlayer->m_iUnk314);
    }

    Unk7F219108();
}

TUnk7F218EAC::~TUnk7F218EAC()
{
    while (m_oItems.Size() != 0) {
        if (m_oItems.Back()) {
            m_oItems.Back()->RemoveFromParent();
            delete m_oItems.Back();
            m_oItems.Back() = TNULL;
        }
        m_oItems.PopBack();
    }
}

void TUnk7F218EAC::Unk7F219108()
{
    // The players with the highest value first.
    for (TINT i = 0; i < 3; i++) {
        TINT iBest = i + 1;
        TINT iBestValue = -1;
        for (TINT j = i + 1; j < 4; j++) {
            if (m_aEntries[j].m_iUnk8 > iBestValue) {
                iBestValue = m_aEntries[j].m_iUnk8;
                iBest = j;
            }
        }
        Entry &rEntry = m_aEntries[i];
        Entry &rBest = m_aEntries[iBest];
        if (rBest.m_iUnk8 > rEntry.m_iUnk8) {
            Entry oTemp;
            oTemp = rEntry;
            rEntry = rBest;
            rBest = oTemp;
        }
    }

    for (TINT k = 0; k < 4; k++) {
        if (m_aEntries[k].m_pPlayer) {
            TUnk7F219740 *pItem = new TUnk7F219740(m_aEntries[k].m_pPlayer, m_aEntries[k].m_fUnk4, m_aEntries[k].m_iUnk8);
            pItem->SetAttachment(6, 0);
            m_oItems.PushBack(pItem);
        }
    }

    ItemList::Iterator itFirst = m_oItems.Begin();
    itFirst.Value()->SetAttachment(0, 0);

    TFLOAT fHeight = 0.0f;
    TFLOAT fWidth = fHeight;
    ItemList::Iterator it = m_oItems.Begin();
    ItemList::Iterator itEnd = m_oItems.End();
    while (it != itEnd) {
        TFLOAT fItemWidth, fItemHeight;
        it.Value()->GetDimensions(fItemWidth, fItemHeight);
        it.Value()->SetDimensions(fItemWidth, fItemHeight + m_fSpacing);

        ItemList::Iterator itPrev = it;
        ItemList::Iterator itNext = ++it;
        it = itPrev;
        if (itNext != itEnd)
            itPrev.Value()->AddChildTail(itNext.Value());

        TFLOAT fWidth2, fHeight2;
        it.Value()->GetDimensions(fWidth2, fHeight2);
        fHeight += fHeight2;
        if (!(fWidth2 <= fWidth))
            fWidth = fWidth2;
        ++it;
    }

    SetDimensions(fWidth, fHeight);
    ItemList::Iterator itTop = m_oItems.Begin();
    AddChildTail(itTop.Value());
    Show();
}

TINT TUnk7F218EAC::Unk7F219518(TINT a_iCharacter)
{
    TINT iValue = 0;
    if (TUnk80195D1C::IsSingletonCreated() == TTRUE && a_iCharacter != 4)
        iValue = TUnk80195D1C::ms_pSingleton->Unk7F1C77F8(a_iCharacter);
    return iValue;
}

TFLOAT TUnk7F218EAC::Unk7F219568(TINT a_iIndex)
{
    TUnk8019565C2C *pData = TUnk8019565C::ms_pSingleton->m_pUnk2C;
    TFLOAT fValue = 1.0f;
    switch (a_iIndex) {
    case 0:
        fValue = pData->m_afUnk100[0];
        break;
    case 1:
        fValue = pData->m_afUnk100[1];
        break;
    case 3:
        fValue = pData->m_afUnk100[2];
        break;
    case 2:
        fValue = pData->m_afUnk100[3];
        break;
    }
    return fValue;
}

APlayerEntity *TUnk7F218EAC::Unk7F2195C4(TINT a_iIndex)
{
    APlayerEntity *pPlayer = TNULL;
    if (TUnk80195D14::IsSingletonCreated() == TTRUE)
        pPlayer = TUnk80195D14::ms_pSingleton->Unk7F1C6AEC(a_iIndex);
    return pPlayer;
}

void TUnk7F218EAC::Unk7F21960C(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    ItemList::Iterator it = m_oItems.Begin();
    ItemList::Iterator itEnd = m_oItems.End();
    if (it != itEnd)
        it.Value()->GetDimensions(a_rfWidth, a_rfHeight);
}

template <>
TINT TUnk7F218EAC::ItemList::Size() const
{
    return m_iNumElements;
}

template <>
TUnk7F219740 *&TUnk7F218EAC::ItemList::Back()
{
    return m_aItems[m_iNumElements - 1];
}

template <>
void TUnk7F218EAC::ItemList::PopBack()
{
    m_iNumElements--;
    m_aItems[m_iNumElements] = TNULL;
}

template <>
void TUnk7F218EAC::ItemList::PushBack(TUnk7F219740 *const &a_rItem)
{
    m_aItems[m_iNumElements] = a_rItem;
    m_iNumElements++;
}

template <>
TUnk7F218EAC::ItemList::Iterator TUnk7F218EAC::ItemList::Begin()
{
    return Iterator(0, this);
}

template <>
TUnk7F218EAC::ItemList::Iterator TUnk7F218EAC::ItemList::End()
{
    return Iterator(m_iNumElements, this);
}
