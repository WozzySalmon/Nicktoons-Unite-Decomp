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

void APropPausedPlatform::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    m_iUnk170 = 1;
}

void APropPausedPlatform::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    AWorldPropAnimated::Unk7F082B5C(a_fDeltaTime);

    if (m_iUnk170 != 1)
        return;

    if (m_iUnk198 == 0) {
        if (m_iUnk260 == 0) {
            if (m_iUnk194 >= m_oEntries.Unk7F0D5074() - 1)
                m_iUnk260 = 1;
        } else if (m_iUnk260 == 1) {
            if (m_iUnk194 <= 0)
                m_iUnk260 = 0;
        }

        if (m_iUnk260 == 0) {
            if (m_iUnk194 < m_oEntries.Unk7F0D5074() - 1) {
                m_oUnk1B0 = m_oEntries.GetEntries()[m_iUnk194].m_oUnk10.m_oPos;
                m_oUnk1C0 = m_oEntries.GetEntries()[++m_iUnk194].m_oUnk10.m_oPos;
                Unk7F14FEEC(m_oUnk1B0, m_oUnk1C0, &m_vUnk1E0,
                            m_oEntries.GetEntries()[m_iUnk194 - 1].m_af20[0]);
            }
        } else if (m_iUnk260 == 1) {
            if (m_iUnk194 > 0) {
                m_oUnk1B0 = m_oEntries.GetEntries()[m_iUnk194].m_oUnk10.m_oPos;
                m_oUnk1C0 = m_oEntries.GetEntries()[--m_iUnk194].m_oUnk10.m_oPos;
                Unk7F14FEEC(m_oUnk1B0, m_oUnk1C0, &m_vUnk1E0,
                            m_oEntries.GetEntries()[m_iUnk194 + 1].m_af20[0]);
            }
        }
    }

    Unk7F14F90C(m_oUnk1B0, m_oUnk1C0, a_fDeltaTime);
    Unk7F14FDE4(m_oEntries.GetEntries()[m_iUnk194], a_fDeltaTime);
    if (m_iUnk224 == 0)
        Unk7F14FC98(m_oEntries.GetEntries()[m_iUnk194], a_fDeltaTime);

    if (m_iUnk198 == 0 && TUnk7F13ED24::Unk7F13F218() != TNULL) {
        TUnk7F13ED24::Unk7F13F218()->Unk7F08467C(this, TNULL);
        m_iUnk170 = 0;
    }
}
