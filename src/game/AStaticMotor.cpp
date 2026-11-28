// Unit 0x7F0BC670-0x7F0BC9B8 (was game/Unk7F0BC670.cpp): AStaticMotor
// (include/game/AStaticMotor.h).

#include <new>
#include "game/AStaticMotor.h"

TDEFINE_CLASS(AStaticMotor, AMotorComponent, 0x10000, 16);

AStaticMotor::AStaticMotor()
{
    m_vUnk20 = TVector4::VEC_POSZ;
}

AStaticMotor::~AStaticMotor()
{
}
