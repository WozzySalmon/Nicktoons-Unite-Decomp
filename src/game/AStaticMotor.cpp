// Unit 0x7F0BC670-0x7F0BC9B8 (was game/AStaticMotor.cpp): AStaticMotor
// (include/game/AStaticMotor.h).

#include <new>
#include "game/AStaticMotor.h"

TDEFINE_CLASS(AStaticMotor, AMotorComponent, 0x10000, 16);

AStaticMotor::AStaticMotor()
{
    m_vFacing = TVector4::VEC_POSZ;
}

AStaticMotor::~AStaticMotor()
{
}
