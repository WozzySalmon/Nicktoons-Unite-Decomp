// Unit 0x7F14D7EC-0x7F14E008: APropLift (include/game/APropLift.cpp).

#include <new>
// The original's .rodata has this header's string after "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/APropLift.h"

TDEFINE_CLASS(APropLift, APropPlatform, 0x10000, 16);

APropLift::APropLift()
    : m_iUnk260(0)
{
    m_iUnk170 = 0;
    m_iUnk1D0 = 1;
}

APropLift::~APropLift()
{
}

void APropLift::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    AWorldPropAnimated::Unk7F082B5C(a_fDeltaTime);

    if (m_iUnk1D0 == 0)
        m_iUnk170 = 1;
    if (m_iUnk170 != 1)
        return;

    if (m_iUnk198 == 0) {
        if (m_iUnk260 == 0) {
            if (m_iUnk194 >= m_oEntries.Unk7F0D5074() - 1) {
                Unk7F14FE8C();
                m_iUnk260 = 1;
                m_iUnk170 = 0;
                m_iUnk1F8 = 0;
            } else {
                m_oUnk1B0 = m_oEntries.GetEntries()[m_iUnk194].m_oUnk10.m_oPos;
                m_oUnk1C0 = m_oEntries.GetEntries()[++m_iUnk194].m_oUnk10.m_oPos;
                Unk7F14FEEC(m_oUnk1B0, m_oUnk1C0, &m_vUnk1E0,
                            m_oEntries.GetEntries()[m_iUnk194 - 1].m_af20[0]);
            }
        } else if (m_iUnk260 == 1) {
            if (m_iUnk194 <= 0) {
                Unk7F14FE8C();
                m_iUnk260 = 0;
                m_iUnk170 = 0;
                m_iUnk1F8 = 0;
            } else {
                m_oUnk1B0 = m_oEntries.GetEntries()[m_iUnk194].m_oUnk10.m_oPos;
                m_oUnk1C0 = m_oEntries.GetEntries()[--m_iUnk194].m_oUnk10.m_oPos;
                Unk7F14FEEC(m_oUnk1B0, m_oUnk1C0, &m_vUnk1E0,
                            m_oEntries.GetEntries()[m_iUnk194 + 1].m_af20[0]);
            }
        }
    }

    if (m_iUnk1F8 == 1 && m_iUnk198 == 2) {
        if (m_iUnk260 == 0) {
            m_oUnk1B0 = m_vTranslation;
            m_oUnk1C0 = m_oEntries.GetEntries()[++m_iUnk194].m_oUnk10.m_oPos;
            Unk7F14FEEC(m_oUnk1B0, m_oUnk1C0, &m_vUnk1E0,
                        m_oEntries.GetEntries()[m_iUnk194].m_af20[0]);
        } else {
            m_oUnk1B0 = m_vTranslation;
            m_oUnk1C0 = m_oEntries.GetEntries()[--m_iUnk194].m_oUnk10.m_oPos;
            Unk7F14FEEC(m_oUnk1B0, m_oUnk1C0, &m_vUnk1E0,
                        m_oEntries.GetEntries()[m_iUnk194].m_af20[0]);
        }
        m_iUnk1F8 = 0;
    }

    Unk7F14F90C(m_oUnk1B0, m_oUnk1C0, a_fDeltaTime);
    Unk7F14FDE4(m_oEntries.GetEntries()[m_iUnk194], a_fDeltaTime);
    if (m_iUnk224 == 0)
        Unk7F14FC98(m_oEntries.GetEntries()[m_iUnk194], a_fDeltaTime);

    if (m_iUnk1F8 == 1) {
        Unk7F14FE8C();
        if (m_iUnk260 == 0)
            m_iUnk260 = 1;
        else
            m_iUnk260 = 0;
    }
}
