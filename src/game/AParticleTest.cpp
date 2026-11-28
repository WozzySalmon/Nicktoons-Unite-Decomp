// Unit 0x7F238528-0x7F238680 (was game/Unk7F238528.cpp): AParticleTest
// (include/game/AParticleTest.h). The unit has no "bad_alloc" string in
// .rodata, so it doesn't include <new>.

#include "game/AParticleTest.h"

TDEFINE_CLASS_NORUNTIME(AParticleTest, TObject, 0x10000, 1);

void AParticleTest::Unk7F23854C(TINT a_iValue)
{
    m_iUnk4 = a_iValue;
}
