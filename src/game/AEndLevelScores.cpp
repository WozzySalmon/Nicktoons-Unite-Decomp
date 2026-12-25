// Unit 0x7F218EAC-0x7F219740: a column of one element per player,
// AEndLevelScores (include/game/AEndLevelScores.h), and its T2Vector's template
// copies.

#include <new>
#include "game/AGUIMenu.h"
#include "toshi/TMemory.h"
#include "game/AEndLevelScores.h"
#include "game/APlayerManager.h"
#include "game/ATokenManager.h"
#include "game/AHudData.h"
#include "game/APlayerEntity.h"

template <>
TINT AEndLevelScores::ItemList::Size() const;
template <>
AEndLevelScoreRow *&AEndLevelScores::ItemList::Back();
template <>
void AEndLevelScores::ItemList::PopBack();
template <>
void AEndLevelScores::ItemList::PushBack(AEndLevelScoreRow *const &a_rItem);
template <>
AEndLevelScores::ItemList::Iterator AEndLevelScores::ItemList::Begin();
template <>
AEndLevelScores::ItemList::Iterator AEndLevelScores::ItemList::End();

AEndLevelScores::AEndLevelScores(TFLOAT a_fSpacing)
    : m_fSpacing(a_fSpacing)
{
    Entry *pEntry;

    pEntry = &m_aEntries[0];
    pEntry->m_pPlayer = GetPlayer(0);
    if (pEntry->m_pPlayer) {
        pEntry->m_fPlayerScale = GetScale(pEntry->m_pPlayer->m_iPlayerIndex);
        pEntry->m_iTokens = GetTokens(pEntry->m_pPlayer->m_iCharacterId);
    }
    pEntry = &m_aEntries[1];
    pEntry->m_pPlayer = GetPlayer(1);
    if (pEntry->m_pPlayer) {
        pEntry->m_fPlayerScale = GetScale(pEntry->m_pPlayer->m_iPlayerIndex);
        pEntry->m_iTokens = GetTokens(pEntry->m_pPlayer->m_iCharacterId);
    }
    pEntry = &m_aEntries[2];
    pEntry->m_pPlayer = GetPlayer(2);
    if (pEntry->m_pPlayer) {
        pEntry->m_fPlayerScale = GetScale(pEntry->m_pPlayer->m_iPlayerIndex);
        pEntry->m_iTokens = GetTokens(pEntry->m_pPlayer->m_iCharacterId);
    }
    pEntry = &m_aEntries[3];
    pEntry->m_pPlayer = GetPlayer(3);
    if (pEntry->m_pPlayer) {
        pEntry->m_fPlayerScale = GetScale(pEntry->m_pPlayer->m_iPlayerIndex);
        pEntry->m_iTokens = GetTokens(pEntry->m_pPlayer->m_iCharacterId);
    }

    CreateItems();
}

AEndLevelScores::~AEndLevelScores()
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

void AEndLevelScores::CreateItems()
{
    // The players with the highest value first.
    for (TINT i = 0; i < 3; i++) {
        TINT iBest = i + 1;
        TINT iBestValue = -1;
        for (TINT j = i + 1; j < 4; j++) {
            if (m_aEntries[j].m_iTokens > iBestValue) {
                iBestValue = m_aEntries[j].m_iTokens;
                iBest = j;
            }
        }
        Entry &rEntry = m_aEntries[i];
        Entry &rBest = m_aEntries[iBest];
        if (rBest.m_iTokens > rEntry.m_iTokens) {
            Entry oTemp;
            oTemp = rEntry;
            rEntry = rBest;
            rBest = oTemp;
        }
    }

    for (TINT k = 0; k < 4; k++) {
        if (m_aEntries[k].m_pPlayer) {
            AEndLevelScoreRow *pItem = new AEndLevelScoreRow(m_aEntries[k].m_pPlayer, m_aEntries[k].m_fPlayerScale, m_aEntries[k].m_iTokens);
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
        if (fWidth2 > fWidth)
            fWidth = fWidth2;
        ++it;
    }

    SetDimensions(fWidth, fHeight);
    ItemList::Iterator itTop = m_oItems.Begin();
    AddChildTail(itTop.Value());
    Show();
}

TINT AEndLevelScores::GetTokens(TINT a_iCharacter)
{
    TINT iValue = 0;
    if (ATokenManager::IsSingletonCreated() == TTRUE && a_iCharacter != 4)
        iValue = ATokenManager::ms_pSingleton->GetTokens(a_iCharacter);
    return iValue;
}

TFLOAT AEndLevelScores::GetScale(TINT a_iIndex)
{
    AHudMenuData *pData = AHudData::ms_pSingleton->m_pMenu;
    TFLOAT fValue = 1.0f;
    switch (a_iIndex) {
    case 0:
        fValue = pData->m_afScoreColumns[0];
        break;
    case 1:
        fValue = pData->m_afScoreColumns[1];
        break;
    case 3:
        fValue = pData->m_afScoreColumns[2];
        break;
    case 2:
        fValue = pData->m_afScoreColumns[3];
        break;
    }
    return fValue;
}

APlayerEntity *AEndLevelScores::GetPlayer(TINT a_iIndex)
{
    APlayerEntity *pPlayer = TNULL;
    if (APlayerManager::IsSingletonCreated() == TTRUE)
        pPlayer = APlayerManager::ms_pSingleton->FindByCharacter(a_iIndex);
    return pPlayer;
}

void AEndLevelScores::GetItemSize(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    ItemList::Iterator it = m_oItems.Begin();
    ItemList::Iterator itEnd = m_oItems.End();
    if (it != itEnd)
        it.Value()->GetDimensions(a_rfWidth, a_rfHeight);
}

template <>
TINT AEndLevelScores::ItemList::Size() const
{
    return m_iNumElements;
}

template <>
AEndLevelScoreRow *&AEndLevelScores::ItemList::Back()
{
    return m_aItems[m_iNumElements - 1];
}

template <>
void AEndLevelScores::ItemList::PopBack()
{
    m_iNumElements--;
    m_aItems[m_iNumElements] = TNULL;
}

template <>
void AEndLevelScores::ItemList::PushBack(AEndLevelScoreRow *const &a_rItem)
{
    m_aItems[m_iNumElements] = a_rItem;
    m_iNumElements++;
}

template <>
AEndLevelScores::ItemList::Iterator AEndLevelScores::ItemList::Begin()
{
    return Iterator(0, this);
}

template <>
AEndLevelScores::ItemList::Iterator AEndLevelScores::ItemList::End()
{
    return Iterator(m_iNumElements, this);
}
