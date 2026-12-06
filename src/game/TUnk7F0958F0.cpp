// Unit 0x7F0958F0-0x7F095BE0: the four-entry holder embedded in the
// characters (include/game/TUnk7F0958F0.h). Its vtable has one slot, a
// destructor. Its .rodata is "bad_alloc", one float constant per function
// (each function has its own 0.0f), and the vtable.
#include <new>
#include "toshi/TMemory.h"
#include "game/TUnk7F0958F0.h"

extern const TFLOAT lbl_801984C8;

TUnk7F0958F0::TUnk7F0958F0()
{
    TVector4 vDirection = TVector4::VEC_POSX;
    TFLOAT fAngle = lbl_801984C8 * 0.33333334f;
    for (TINT i = 0; i < 4; i++) {
        m_aEntries[i].m_vUnk00 = vDirection * 1.0f;
        vDirection.RotateY(fAngle);
        vDirection.Normalise();
    }
}

TUnk7F0958F0::~TUnk7F0958F0()
{
}

TINT TUnk7F0958F0::Unk7F095A74(TVector4 *a_pOut, TINT a_iIndex, void *a_pOwner, TFLOAT a_fValue)
{
    Entry *pEntry = &m_aEntries[a_iIndex];
    if (pEntry->m_fUnk10 <= 0.0f || a_pOwner == pEntry->m_pOwner) {
        pEntry->m_fUnk10 = a_fValue;
        pEntry->m_pOwner = a_pOwner;
        *a_pOut = pEntry->m_vUnk00;
        return a_iIndex;
    }
    for (TINT i = 0; i < 4; i++) {
        Entry &rEntry = m_aEntries[i];
        if (rEntry.m_fUnk10 <= 0.0f) {
            rEntry.m_fUnk10 = a_fValue;
            rEntry.m_pOwner = a_pOwner;
            *a_pOut = rEntry.m_vUnk00;
            return i;
        }
    }
    return -1;
}

TUnk7F0958F0::Entry *TUnk7F0958F0::Unk7F095B20(TINT a_iIndex)
{
    return &m_aEntries[a_iIndex];
}

void TUnk7F0958F0::Unk7F095B2C(TFLOAT a_fValue)
{
    Entry *pEntry = m_aEntries;
    for (TINT i = 0; i < 4; i++, pEntry++) {
        if (pEntry->m_fUnk10 <= 0.0f)
            continue;
        TFLOAT fValue = pEntry->m_fUnk10 - a_fValue;
        pEntry->m_fUnk10 = fValue;
        if (fValue > 0.0f)
            continue;
        pEntry->m_pOwner = TNULL;
    }
}

TINT TUnk7F0958F0::Unk7F095B70()
{
    TINT iCount = 0;
    for (TINT i = 0; i < 4; i++) {
        if (!(m_aEntries[i].m_fUnk10 <= 0.0f))
            iCount++;
    }
    return iCount;
}

void TUnk7F0958F0::Unk7F095BAC(void *a_pOwner)
{
    Entry *pEntry = m_aEntries;
    for (TINT i = 0; i < 4; i++, pEntry++) {
        if (pEntry->m_pOwner != a_pOwner)
            continue;
        pEntry->m_pOwner = TNULL;
        pEntry->m_fUnk10 = 0.0f;
    }
}
