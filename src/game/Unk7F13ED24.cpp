// Unit 0x7F13ED24-0x7F13F35C: the targets of a trigger, TUnk7F13ED24
// (include/game/TUnk7F13ED24.h), and the free list of their nodes.
#include <new>
#include "toshi/TSkeleton.h"
#include "toshi/TMemory.h"
#include "toshi/TStringManager.h"
#include "game/TUnk7F13ED24.h"
#include "game/TUnk7F069E78.h"
#include "game/ANTWorldEntity.h"

// The free target nodes.
T2SList<TUnk7F13F218Node> lbl_80197400;

TUnk7F13F218Node *Unk7F13F1E0() __asm__("fn_7F13F1E0");

void Unk7F13F0E4() __asm__("fn_7F13F0E4");

void Unk7F13F104() __asm__("fn_7F13F104");

void Unk7F13F178() __asm__("fn_7F13F178");

TUnk7F13ED24::TUnk7F13ED24()
{
}

TUnk7F13ED24::~TUnk7F13ED24()
{
    while (!m_oList.IsEmpty())
        lbl_80197400.PushBack(m_oList.PopBack());
}

void TUnk7F13ED24::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    const TCHAR *szTarget;

    if (a_pProperties->Unk7F069ED8(szTarget, "Target")) {
        TUnk7F13F218Node *pNode = Unk7F13F1E0();
        pNode->m_strName = szTarget;
        m_oList.PushBack(pNode);
    }

    TUnk7F0699C0 *pExtra = a_pProperties->Unk7F0699C0("ExtraTargets");
    if (pExtra) {
        if (pExtra->m_iUnk08 == 7) {
            const TCHAR **ppNames = pExtra->m_pUnk10;
            for (TINT i = 0; i < pExtra->m_iUnk0C; i++) {
                TUnk7F13F218Node *pNode = Unk7F13F1E0();
                pNode->m_strName = ppNames[i];
                m_oList.PushBack(pNode);
            }
        } else {
            TUnk7F13F218Node *pNode = Unk7F13F1E0();
            pNode->m_strName = (const TCHAR *)pExtra->m_pUnk10;
            m_oList.PushBack(pNode);
        }
    }

    szTarget = "";
    if (a_pProperties->Unk7F069ED8(szTarget, "SpecialTarget") &&
        TStringManager::String8CompareNoCase(szTarget, "") != 0) {
        TUnk7F13F218Node *pNode = Unk7F13F1E0();
        pNode->m_strName = szTarget;
        m_oList.PushBack(pNode);
    }
}

TString8 TUnk7F13ED24::Unk7F13EF18(TINT a_iIndex)
{
    if (m_oList.IsEmpty())
        return TString8();

    List::Iterator it = m_oList.Begin();
    for (TINT i = 0; i < a_iIndex; i++) {
        if (it == List::Iterator(m_oList.End()))
            return TString8();
        it++;
    }

    TBOOL bNone = it == m_oList.End() || it->m_strName.Length() == 0;
    if (bNone)
        return TString8();
    return TString8(it->m_strName);
}

TBOOL TUnk7F13ED24::Unk7F13EFD0(ANTWorldEntity *a_pEntity)
{
    if (a_pEntity == TNULL)
        return TFALSE;
    TUnk7F13F218Node *pNode = Unk7F13F1E0();
    pNode->m_pUnk4 = a_pEntity;
    m_oList.PushBack(pNode);
    return TTRUE;
}

void TUnk7F13ED24::Unk7F13F020(ANTWorldEntity *a_pEntity, TINT a_iIndex)
{
    List::Iterator it = m_oList.Begin();
    for (TINT i = 0; i < a_iIndex; i++, it++) {
        if (it == m_oList.End())
            return;
    }
    it->m_pUnk4 = a_pEntity;
}

void TUnk7F13ED24::Unk7F13F060()
{
    List::Iterator it = m_oList.Begin();
    for (TINT i = 0; i < (TINT)m_oList.Size(); i++) {
        it->m_pUnk4 = TNULL;
        it++;
    }
    while (!m_oList.IsEmpty())
        lbl_80197400.PushBack(m_oList.PopBack());
}

void Unk7F13F0E4()
{
    Unk7F13F104();
}

// Fills the free list with 0x80 nodes.
void Unk7F13F104()
{
    for (TINT i = 0; i < 0x80; i++)
        lbl_80197400.PushBack(new TUnk7F13F218Node);
}

void Unk7F13F178()
{
    while (!lbl_80197400.IsEmpty())
        delete static_cast<TUnk7F13F218Node *>(lbl_80197400.PopBack());
}

TUnk7F13F218Node *Unk7F13F1E0()
{
    if (lbl_80197400.IsEmpty())
        Unk7F13F104();
    return static_cast<TUnk7F13F218Node *>(lbl_80197400.PopBack());
}

ANTWorldEntity *TUnk7F13ED24::Unk7F13F218()
{
    if (m_oList.IsEmpty())
        return TNULL;
    return static_cast<TUnk7F13F218Node *>(m_oList.Begin())->m_pUnk4;
}

void TUnk7F13ED24::Unk7F13F230(ANTWorldEntity *a_pEntity)
{
    for (List::Iterator it = m_oList.Begin(), itEnd = m_oList.End(); it != itEnd; it++) {
        if (it->m_pUnk4)
            it->m_pUnk4->Unk7F08467C(a_pEntity, TNULL);
    }
}

