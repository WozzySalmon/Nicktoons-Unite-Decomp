#ifndef GAME_AENTITYANIMUNITTEST_H
#define GAME_AENTITYANIMUNITTEST_H

#include "game/ANTWorldEntity.h"

// A world entity (0xE0 bytes) that carries the player standing on it when it
// moves: slot 11 casts a ray along -Y from its collision filter, moves the
// entity it hits, then copies that entity's position back into the filter.
// vtdiff.py _vt.19AEntityAnimUnitTest _vt.14ANTWorldEntity gives three overrides (slots 1, 11 and
// 31), all with the names of the parent's slots.
class AEntityAnimUnitTest : public ANTWorldEntity {
    TDECLARE_CLASS();

public:
    AEntityAnimUnitTest();
    virtual ~AEntityAnimUnitTest();

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual TVector4 GetReactionForce(const TVector4 &a_rVec, AMotorComponent *a_pMotor); // slot 31

    // Inline members removed by the linker: only their constants remain in
    // the original's .rodata.
    static TFLOAT UnkStripped1() TSTRIPPED;
    static void UnkStripped2() TSTRIPPED;

    TFLOAT m_fGroundHeight;         // 0xD0: the lower bound of the carried position
    TUINT8 m_aUnkD4[0xC];    // 0xD4..0xDF
};

#endif
