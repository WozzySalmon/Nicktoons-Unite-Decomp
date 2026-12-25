// Unit 0x7F14D7EC-0x7F14E008: APropLift (include/game/APropLift.cpp).

#include <new>
// The original's .rodata has this header's string after "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/APropLift.h"

TDEFINE_CLASS(APropLift, APropPlatform, 0x10000, 16);

APropLift::APropLift()
    : m_iLiftState(0)
{
    m_iTriggered = 0;
    m_iMoveMode = 1;
}

APropLift::~APropLift()
{
}

void APropLift::Tick(TFLOAT a_fDeltaTime)
{
    AWorldPropAnimated::Tick(a_fDeltaTime);

    if (m_iMoveMode == 0)
        m_iTriggered = 1;
    if (m_iTriggered != 1)
        return;

    if (m_iMoving == 0) {
        if (m_iLiftState == 0) {
            if (m_iEntry >= m_oEntries.Size() - 1) {
                ReverseRotations();
                m_iLiftState = 1;
                m_iTriggered = 0;
                m_iTurningBack = 0;
            } else {
                m_vMoveFrom = m_oEntries.Data()[m_iEntry].m_oPosition.m_oPos;
                m_vMoveTo = m_oEntries.Data()[++m_iEntry].m_oPosition.m_oPos;
                GetStep(m_vMoveFrom, m_vMoveTo, &m_vStep,
                            m_oEntries.Data()[m_iEntry - 1].m_afValues[0]);
            }
        } else if (m_iLiftState == 1) {
            if (m_iEntry <= 0) {
                ReverseRotations();
                m_iLiftState = 0;
                m_iTriggered = 0;
                m_iTurningBack = 0;
            } else {
                m_vMoveFrom = m_oEntries.Data()[m_iEntry].m_oPosition.m_oPos;
                m_vMoveTo = m_oEntries.Data()[--m_iEntry].m_oPosition.m_oPos;
                GetStep(m_vMoveFrom, m_vMoveTo, &m_vStep,
                            m_oEntries.Data()[m_iEntry + 1].m_afValues[0]);
            }
        }
    }

    if (m_iTurningBack == 1 && m_iMoving == 2) {
        if (m_iLiftState == 0) {
            m_vMoveFrom = m_vTranslation;
            m_vMoveTo = m_oEntries.Data()[++m_iEntry].m_oPosition.m_oPos;
            GetStep(m_vMoveFrom, m_vMoveTo, &m_vStep,
                        m_oEntries.Data()[m_iEntry].m_afValues[0]);
        } else {
            m_vMoveFrom = m_vTranslation;
            m_vMoveTo = m_oEntries.Data()[--m_iEntry].m_oPosition.m_oPos;
            GetStep(m_vMoveFrom, m_vMoveTo, &m_vStep,
                        m_oEntries.Data()[m_iEntry].m_afValues[0]);
        }
        m_iTurningBack = 0;
    }

    MoveTowards(m_vMoveFrom, m_vMoveTo, a_fDeltaTime);
    UpdateDelay(m_oEntries.Data()[m_iEntry], a_fDeltaTime);
    if (m_iRotationDone == 0)
        UpdateRotation(m_oEntries.Data()[m_iEntry], a_fDeltaTime);

    if (m_iTurningBack == 1) {
        ReverseRotations();
        if (m_iLiftState == 0)
            m_iLiftState = 1;
        else
            m_iLiftState = 0;
    }
}
