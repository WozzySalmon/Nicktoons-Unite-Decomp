#ifndef GAME_APARTICLETEST_H
#define GAME_APARTICLETEST_H

#include "toshi/TObject.h"

// A small abstract class (8 bytes) whose name says it tests particles. No
// Toshi decomp has it and nothing in the unit uses its value, so its
// virtual functions keep their addresses' names. The code is in
// src/game/AParticleTest.cpp.
class AParticleTest : public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AParticleTest() {}

    virtual void Unk7F23854C(TINT a_iValue) __asm__("fn_7F23854C");
    virtual void Unk80012EBC() = 0;
    virtual TFLOAT Unk7F23861C() __asm__("fn_7F23861C");

    TINT m_iUnk4; // 0x4
};

// Inline, emitted after the static initialiser (after the destructor).
inline TFLOAT AParticleTest::Unk7F23861C()
{
    return 0.0f;
}

#endif
