// Unit 0x7F1E50DC-0x7F1E52B8: a value with a speed moved through keyframes,
// AKeyframedSpeed (include/game/AKeyframedSpeed.h).

#pragma implementation "AKeyframedSpeed.h"

#include <new>
#include "toshi/TMemory.h"
#include "game/AKeyframedSpeed.h"

AKeyframedSpeed::AKeyframedSpeed(TFLOAT a_fStart, TFLOAT a_fStartSpeed)
    : m_iNumKeys(0)
    , m_fStart(a_fStart)
    , m_fStartSpeed(a_fStartSpeed)
{
    Reset();
}

void AKeyframedSpeed::AddKey(TFLOAT a_fAccel, TFLOAT a_fTarget)
{
    GetKey(m_iNumKeys)->m_fAccel = a_fAccel;
    GetKey(m_iNumKeys)->m_fTarget = a_fTarget;
    if (m_iNumKeys == 0)
        GetKey(0)->m_bRising = a_fTarget >= m_fStart;
    else
        GetKey(m_iNumKeys)->m_bRising = a_fTarget >= GetKey(m_iNumKeys - 1)->m_fTarget;
    m_iNumKeys++;
}

void AKeyframedSpeed::Reset()
{
    m_fUnk24 = m_fStart;
    m_fSpeed = m_fStartSpeed;
    m_iCurrent = 0;
}

void AKeyframedSpeed::Update(TFLOAT a_fDelta)
{
    TINT iCurrent = m_iCurrent;
    if (m_iNumKeys > iCurrent) {
        Key *pKey = GetKey(iCurrent);
        TFLOAT fSpeedChange = pKey->m_fAccel * a_fDelta;
        m_fUnk24 = (fSpeedChange * 0.5f + m_fSpeed) * a_fDelta + m_fUnk24;
        m_fSpeed = m_fSpeed + fSpeedChange;
        if (pKey->m_bRising) {
            if (pKey->m_fTarget <= m_fUnk24 + 0.01f) {
                if (pKey->m_bRising != GetKey(iCurrent + 1)->m_bRising)
                    m_fSpeed = 0.0f;
                m_iCurrent++;
            }
        } else {
            if (pKey->m_fTarget >= m_fUnk24 - 0.01f)
                m_iCurrent++;
        }
    }
}
