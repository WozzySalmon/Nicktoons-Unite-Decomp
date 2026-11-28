// Unit 0x7F238528-0x7F238680 (was game/Unk7F238528.cpp): AParticleTest
// (include/game/AParticleTest.h). The unit has no "bad_alloc" string in
// .rodata, so it doesn't include <new>.

#include "game/AParticleTest.h"

TDEFINE_CLASS_NORUNTIME(AParticleTest, TObject, 0x10000, 1);

void AParticleTest::Create(TINT a_iUnk, const PProperties *a_pProperties)
{
    m_iUnk4 = a_iUnk;
}
