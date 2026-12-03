// Unit 0x7F1E4F50-0x7F1E50DC: a value moved through keyframes, TUnk7F1E4F50
// (include/game/TUnk7F1E4F50.h).

#pragma implementation "TUnk7F1E4F50.h"

#include <new>
#include "toshi/TMemory.h"
#include "game/TUnk7F1E4F50.h"

TUnk7F1E4F50::TUnk7F1E4F50(TFLOAT a_fStart)
    : m_fStart(a_fStart)
{
    Unk7F1E5010();
}

void TUnk7F1E4F50::Unk7F1E4F90(TFLOAT a_fRate, TFLOAT a_fTarget)
{
    GetKey(m_iNumKeys)->m_fRate = a_fRate;
    GetKey(m_iNumKeys)->m_fTarget = a_fTarget;
    if (m_iNumKeys == 0)
        GetKey(0)->m_bRising = a_fTarget >= m_fStart;
    else
        GetKey(m_iNumKeys)->m_bRising = a_fTarget >= GetKey(m_iNumKeys - 1)->m_fTarget;
    m_iNumKeys++;
}

void TUnk7F1E4F50::Unk7F1E5010()
{
    m_iNumKeys = 0;
    Unk7F1E5038();
}

void TUnk7F1E4F50::Unk7F1E5038()
{
    m_iCurrent = 0;
    m_fUnk38 = m_fStart;
}

void TUnk7F1E4F50::Unk7F1E504C(TFLOAT a_fDelta)
{
    TINT iCurrent = m_iCurrent;
    if (m_iNumKeys > iCurrent) {
        Key *pKey = &m_aKeys[iCurrent];
        m_fUnk38 = pKey->m_fRate * a_fDelta + m_fUnk38;
        if (pKey->m_bRising) {
            if (!(pKey->m_fTarget > m_fUnk38))
                m_iCurrent = iCurrent + 1;
        } else {
            if (!(pKey->m_fTarget < m_fUnk38))
                m_iCurrent = iCurrent + 1;
        }
    }
}
