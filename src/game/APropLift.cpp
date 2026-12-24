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

void APropLift::Tick(TFLOAT a_fDeltaTime)
{
    AWorldPropAnimated::Tick(a_fDeltaTime);

    if (m_iUnk1D0 == 0)
        m_iUnk170 = 1;
    if (m_iUnk170 != 1)
        return;

    if (m_iUnk198 == 0) {
        if (m_iUnk260 == 0) {
            if (m_iUnk194 >= m_oEntries.Size() - 1) {
                ReverseRotations();
                m_iUnk260 = 1;
                m_iUnk170 = 0;
                m_iUnk1F8 = 0;
            } else {
                m_oUnk1B0 = m_oEntries.Data()[m_iUnk194].m_oUnk10.m_oPos;
                m_oUnk1C0 = m_oEntries.Data()[++m_iUnk194].m_oUnk10.m_oPos;
                GetStep(m_oUnk1B0, m_oUnk1C0, &m_vUnk1E0,
                            m_oEntries.Data()[m_iUnk194 - 1].m_af20[0]);
            }
        } else if (m_iUnk260 == 1) {
            if (m_iUnk194 <= 0) {
                ReverseRotations();
                m_iUnk260 = 0;
                m_iUnk170 = 0;
                m_iUnk1F8 = 0;
            } else {
                m_oUnk1B0 = m_oEntries.Data()[m_iUnk194].m_oUnk10.m_oPos;
                m_oUnk1C0 = m_oEntries.Data()[--m_iUnk194].m_oUnk10.m_oPos;
                GetStep(m_oUnk1B0, m_oUnk1C0, &m_vUnk1E0,
                            m_oEntries.Data()[m_iUnk194 + 1].m_af20[0]);
            }
        }
    }

    if (m_iUnk1F8 == 1 && m_iUnk198 == 2) {
        if (m_iUnk260 == 0) {
            m_oUnk1B0 = m_vTranslation;
            m_oUnk1C0 = m_oEntries.Data()[++m_iUnk194].m_oUnk10.m_oPos;
            GetStep(m_oUnk1B0, m_oUnk1C0, &m_vUnk1E0,
                        m_oEntries.Data()[m_iUnk194].m_af20[0]);
        } else {
            m_oUnk1B0 = m_vTranslation;
            m_oUnk1C0 = m_oEntries.Data()[--m_iUnk194].m_oUnk10.m_oPos;
            GetStep(m_oUnk1B0, m_oUnk1C0, &m_vUnk1E0,
                        m_oEntries.Data()[m_iUnk194].m_af20[0]);
        }
        m_iUnk1F8 = 0;
    }

    MoveTowards(m_oUnk1B0, m_oUnk1C0, a_fDeltaTime);
    UpdateDelay(m_oEntries.Data()[m_iUnk194], a_fDeltaTime);
    if (m_iUnk224 == 0)
        UpdateRotation(m_oEntries.Data()[m_iUnk194], a_fDeltaTime);

    if (m_iUnk1F8 == 1) {
        ReverseRotations();
        if (m_iUnk260 == 0)
            m_iUnk260 = 1;
        else
            m_iUnk260 = 0;
    }
}
