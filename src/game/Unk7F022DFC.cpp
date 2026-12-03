// Unit 0x7F022DFC-0x7F022F6C: the request an animated object is given to play
// an animation (include/game/TUnk7F022DFC.h).

#include <new>
#include "game/TUnk7F022DFC.h"

TUnk7F022DFC::TUnk7F022DFC()
    : m_iKind(3), m_iUnk4(0), m_iUnkC(0), m_fTime(0.0f)
{
}

void TUnk7F022DFC::Unk7F022E28(TINT a_iKind, TINT a_iUnk4, const TPString8 &a_rName, TFLOAT a_fTime)
{
    m_iKind = a_iKind;
    m_iUnk4 = a_iUnk4;
    m_oName = a_rName;
    m_iUnkC = 0;
    m_fTime = a_fTime;
}

void TUnk7F022DFC::Unk7F022EC8(TINT a_iUnkC, TINT a_iUnk4, const TPString8 &a_rName, TFLOAT a_fTime)
{
    m_iKind = 2;
    m_iUnk4 = a_iUnk4;
    m_oName = a_rName;
    m_iUnkC = a_iUnkC;
    m_fTime = a_fTime;
}
