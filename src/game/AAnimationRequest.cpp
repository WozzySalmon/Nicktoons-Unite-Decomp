// Unit 0x7F022DFC-0x7F022F6C: the events an animation update makes (include/game/AAnimationEvent.h).

#include <new>
#include "game/AAnimationEvent.h"

AAnimationEvent::AAnimationEvent()
    : m_iKind(NONE), m_iOverlay(0), m_pBreakpoint(TNULL), m_fTime(0.0f)
{
}

void AAnimationEvent::Set(TINT a_iKind, TINT a_iOverlay, const TPString8 &a_rName, TFLOAT a_fTime)
{
    m_iKind = a_iKind;
    m_iOverlay = a_iOverlay;
    m_strName = a_rName;
    m_pBreakpoint = TNULL;
    m_fTime = a_fTime;
}

void AAnimationEvent::SetBreakpoint(AAnimationBreakpoint *a_pBreakpoint, TINT a_iOverlay, const TPString8 &a_rName, TFLOAT a_fTime)
{
    m_iKind = BREAKPOINT;
    m_iOverlay = a_iOverlay;
    m_strName = a_rName;
    m_pBreakpoint = a_pBreakpoint;
    m_fTime = a_fTime;
}
