// Unit 0x7F0958F0-0x7F095BE0: the four-entry holder embedded in the
// characters (include/game/AAttackSlots.h). Its vtable has one slot, a
// destructor. Its .rodata is "bad_alloc", one float constant per function
// (each function has its own 0.0f), and the vtable.
#include <new>
#include "toshi/TMemory.h"
#include "game/AAttackSlots.h"

extern const TFLOAT g_fPi;

AAttackSlots::AAttackSlots()
{
    TVector4 vDirection = TVector4::VEC_POSX;
    TFLOAT fAngle = g_fPi * 0.33333334f;
    for (TINT i = 0; i < 4; i++) {
        m_aEntries[i].m_vPosition = vDirection * 1.0f;
        vDirection.RotateY(fAngle);
        vDirection.Normalise();
    }
}

AAttackSlots::~AAttackSlots()
{
}

TINT AAttackSlots::TakeSlot(TVector4 *a_pOut, TINT a_iIndex, void *a_pOwner, TFLOAT a_fValue)
{
    Entry *pEntry = &m_aEntries[a_iIndex];
    if (pEntry->m_fTakenTime <= 0.0f || a_pOwner == pEntry->m_pOwner) {
        pEntry->m_fTakenTime = a_fValue;
        pEntry->m_pOwner = a_pOwner;
        *a_pOut = pEntry->m_vPosition;
        return a_iIndex;
    }
    for (TINT i = 0; i < 4; i++) {
        Entry &rEntry = m_aEntries[i];
        if (rEntry.m_fTakenTime <= 0.0f) {
            rEntry.m_fTakenTime = a_fValue;
            rEntry.m_pOwner = a_pOwner;
            *a_pOut = rEntry.m_vPosition;
            return i;
        }
    }
    return -1;
}

AAttackSlots::Entry *AAttackSlots::GetSlot(TINT a_iIndex)
{
    return &m_aEntries[a_iIndex];
}

void AAttackSlots::UpdateSlots(TFLOAT a_fValue)
{
    Entry *pEntry = m_aEntries;
    for (TINT i = 0; i < 4; i++, pEntry++) {
        if (pEntry->m_fTakenTime <= 0.0f)
            continue;
        TFLOAT fValue = pEntry->m_fTakenTime - a_fValue;
        pEntry->m_fTakenTime = fValue;
        if (fValue > 0.0f)
            continue;
        pEntry->m_pOwner = TNULL;
    }
}

TINT AAttackSlots::GetNumTaken()
{
    TINT iCount = 0;
    for (TINT i = 0; i < 4; i++) {
        if (m_aEntries[i].m_fTakenTime > 0.0f)
            iCount++;
    }
    return iCount;
}

void AAttackSlots::ReleaseOwner(void *a_pOwner)
{
    Entry *pEntry = m_aEntries;
    for (TINT i = 0; i < 4; i++, pEntry++) {
        if (pEntry->m_pOwner != a_pOwner)
            continue;
        pEntry->m_pOwner = TNULL;
        pEntry->m_fTakenTime = 0.0f;
    }
}
