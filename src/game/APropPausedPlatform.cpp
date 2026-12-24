// Unit 0x7F14E008-0x7F14E698 (will be game/APropPausedPlatform.cpp):
// APropPausedPlatform (include/game/APropPausedPlatform.h).

#include <new>
// The original's .rodata has this header's message after "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/APropPausedPlatform.h"

TDEFINE_CLASS(APropPausedPlatform, APropLift, 0x10000, 16);

APropPausedPlatform::APropPausedPlatform()
{
    m_iUnk1D0 = 1;
}

APropPausedPlatform::~APropPausedPlatform()
{
}

void APropPausedPlatform::OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    m_iUnk170 = 1;
}

void APropPausedPlatform::Tick(TFLOAT a_fDeltaTime)
{
    AWorldPropAnimated::Tick(a_fDeltaTime);

    if (m_iUnk170 != 1)
        return;

    if (m_iUnk198 == 0) {
        if (m_iUnk260 == 0) {
            if (m_iUnk194 >= m_oEntries.Size() - 1)
                m_iUnk260 = 1;
        } else if (m_iUnk260 == 1) {
            if (m_iUnk194 <= 0)
                m_iUnk260 = 0;
        }

        if (m_iUnk260 == 0) {
            if (m_iUnk194 < m_oEntries.Size() - 1) {
                m_oUnk1B0 = m_oEntries.Data()[m_iUnk194].m_oUnk10.m_oPos;
                m_oUnk1C0 = m_oEntries.Data()[++m_iUnk194].m_oUnk10.m_oPos;
                Unk7F14FEEC(m_oUnk1B0, m_oUnk1C0, &m_vUnk1E0,
                            m_oEntries.Data()[m_iUnk194 - 1].m_af20[0]);
            }
        } else if (m_iUnk260 == 1) {
            if (m_iUnk194 > 0) {
                m_oUnk1B0 = m_oEntries.Data()[m_iUnk194].m_oUnk10.m_oPos;
                m_oUnk1C0 = m_oEntries.Data()[--m_iUnk194].m_oUnk10.m_oPos;
                Unk7F14FEEC(m_oUnk1B0, m_oUnk1C0, &m_vUnk1E0,
                            m_oEntries.Data()[m_iUnk194 + 1].m_af20[0]);
            }
        }
    }

    Unk7F14F90C(m_oUnk1B0, m_oUnk1C0, a_fDeltaTime);
    Unk7F14FDE4(m_oEntries.Data()[m_iUnk194], a_fDeltaTime);
    if (m_iUnk224 == 0)
        Unk7F14FC98(m_oEntries.Data()[m_iUnk194], a_fDeltaTime);

    if (m_iUnk198 == 0 && ATriggerUtil::GetFirstTarget() != TNULL) {
        ATriggerUtil::GetFirstTarget()->OnTriggered(this, TNULL);
        m_iUnk170 = 0;
    }
}
