// Unit 0x7F1D9410-0x7F1DFF10 (game/Unk7F1D9410.cpp): effect managers and the
// beam/glow effects (include/game/TUnk7F1D9410.h).

#include <new>
#include "toshi/T2GlobalAllocator.h"
#include "game/TUnk7F1D9410.h"

extern T2GlobalAllocator lbl_80197624;

// fn_7F08FDEC is the original's Clear for this list.
template <>
void T2DynamicVector<TUnk7F1D8D04>::Clear() __asm__("fn_7F08FDEC");

template <>
void T2DynamicVector<TUnk7F1D8D04>::PushBack(const TUnk7F1D8D04 &a_rEntry)
{
    Grow(1, sizeof(TUnk7F1D8D04));
    TUnk7F1D8D04 *pEntry = (TUnk7F1D8D04 *)(m_iNumElements * sizeof(TUnk7F1D8D04) + (TUINT)m_poElements);
    if (pEntry != TNULL)
        new (pEntry) TUnk7F1D8D04(a_rEntry);
    m_iNumElements++;
}

template T2DynamicVector<TUnk7F1D8D04>::Iterator T2DynamicVector<TUnk7F1D8D04>::Begin();
template T2DynamicVector<TUnk7F1D8D04>::Iterator T2DynamicVector<TUnk7F1D8D04>::End();

TUnk7F1D9410::TUnk7F1D9410()
    : m_oList(&lbl_80197624, 0x200, 0x200)
{
    Unk7F1D9558();
}

TUnk7F1D9410::~TUnk7F1D9410()
{
}

void TUnk7F1D9410::Unk7F1D947C(void *a_pOwner, TFLOAT a_fUnk)
{
    T2DynamicVector<TUnk7F1D8D04> *pList = &m_oList;
    TUnk7F1D8D04 oElement(a_pOwner, a_fUnk);
    pList->PushBack(oElement);
}

void TUnk7F1D9410::Unk7F1D94B8()
{
    T2DynamicVector<TUnk7F1D8D04>::Iterator it = m_oList.Begin();
    while (it != m_oList.End()) {
        it.Get()->Unk7F1D8D90();
        ++it;
    }
}

void TUnk7F1D9410::Unk7F1D9558()
{
    m_oList.Clear();
    TUnk7F1D8D04::Unk7F1D8D84();
}

TUnk7F1D9754::TUnk7F1D9754()
    : m_pUnk14(TNULL)
{
    for (TINT i = 3; i >= 0; i--)
        m_apUnk04[i] = TNULL;
}

void TUnk7F1D9754::Unk7F1D9818(TINT a_iKey)
{
    TUnk7F1D9EBC *pGlow = Unk7F1D9D60(a_iKey);
    if (pGlow == TNULL) {
        pGlow = Unk7F1D9CE4();
        if (pGlow != TNULL)
            pGlow->Unk7F1DA1A4(a_iKey);
    } else {
        pGlow->Unk7F1DA2C8();
    }
}

void TUnk7F1D9754::Unk7F1D9C68()
{
    for (TINT i = 0; i < 6; i++)
        m_aGlows[i].Unk7F1DA56C();
    for (TINT i = 0; i < 4; i++) {
        for (TINT j = 0; j < 4; j++)
            m_aRows[i].m_aRings[j].Unk7F1DAA84();
    }
}

TUnk7F1D9EBC *TUnk7F1D9754::Unk7F1D9CE4()
{
    TUnk7F1D9EBC *pGlow = m_aGlows;
    for (TINT i = 0; i < 6; i++, pGlow++) {
        if (pGlow->m_fTimer <= 0.0f)
            return pGlow;
    }
    return TNULL;
}

TUnk7F1DA5E4 *TUnk7F1D9754::Unk7F1D9D18(TINT a_iRow)
{
    for (TINT i = 0; i < 4; i++) {
        if (m_aRows[a_iRow].m_aRings[i].m_fTimer <= 0.0f)
            return &m_aRows[a_iRow].m_aRings[i];
    }
    return TNULL;
}

TUnk7F1D9EBC *TUnk7F1D9754::Unk7F1D9D60(TINT a_iKey)
{
    TUnk7F1D9EBC *pGlow = m_aGlows;
    for (TINT i = 0; i < 6; i++, pGlow++) {
        if (!(pGlow->m_fTimer <= 0.0f) && a_iKey == pGlow->m_iKey)
            return pGlow;
    }
    return TNULL;
}

TUnk7F1DA5E4 *TUnk7F1D9754::Unk7F1D9DA0(TINT a_iKey, TINT a_iRow)
{
    for (TINT i = 0; i < 4; i++) {
        if (!(m_aRows[a_iRow].m_aRings[i].m_fTimer <= 0.0f) && a_iKey == m_aRows[a_iRow].m_aRings[i].m_iKey)
            return &m_aRows[a_iRow].m_aRings[i];
    }
    return TNULL;
}

void TUnk7F1D9754::Unk7F1D9B38(TFLOAT a_fDeltaTime)
{
    for (TINT i = 0; i < 6; i++)
        m_aGlows[i].Unk7F1DA328(a_fDeltaTime);
    for (TINT i = 0; i < 4; i++) {
        TBOOL bActive = TFALSE;
        for (TINT j = 0; j < 4; j++) {
            if (m_aRows[i].m_aRings[j].Unk7F1DA820(a_fDeltaTime))
                bActive = TTRUE;
        }
        if (!bActive && m_apUnk04[i] != TNULL) {
            m_apUnk04[i]->m_pUnkC->m_pUnk0->Unk7F22CF78();
            m_apUnk04[i] = TNULL;
        }
    }
    if (m_pUnk14 != TNULL) {
        TBOOL bInUse = TFALSE;
        for (TINT j = 0; j < 4; j++) {
            if (m_apUnk04[j] != TNULL) {
                bInUse = TTRUE;
                break;
            }
        }
        if (!bInUse) {
            m_pUnk14->m_pUnkC->m_pUnk0->Unk7F22CF78();
            m_pUnk14 = TNULL;
        }
    }
}
