// Unit 0x7F022DFC-0x7F022F6C: the request an animated object is given to play
// an animation (include/game/AAnimationRequest.h).

#include <new>
#include "game/AAnimationRequest.h"

AAnimationRequest::AAnimationRequest()
    : m_iKind(3), m_iUnk4(0), m_iBreakpoint(0), m_fTime(0.0f)
{
}

void AAnimationRequest::Set(TINT a_iKind, TINT a_iUnk4, const TPString8 &a_rName, TFLOAT a_fTime)
{
    m_iKind = a_iKind;
    m_iUnk4 = a_iUnk4;
    m_oName = a_rName;
    m_iBreakpoint = 0;
    m_fTime = a_fTime;
}

void AAnimationRequest::SetBreakpoint(TINT a_iUnkC, TINT a_iUnk4, const TPString8 &a_rName, TFLOAT a_fTime)
{
    m_iKind = 2;
    m_iUnk4 = a_iUnk4;
    m_oName = a_rName;
    m_iBreakpoint = a_iUnkC;
    m_fTime = a_fTime;
}
