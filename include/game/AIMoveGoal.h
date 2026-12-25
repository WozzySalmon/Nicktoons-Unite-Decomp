#ifndef GAME_AIMOVEGOAL_H
#define GAME_AIMOVEGOAL_H

#include "toshi/TVector4.h"

// OpenToshi's AIMoveGoal_t, 0x30 bytes in this game: 0x2C bytes of members
// aligned to 16. Assignments (bitwise) copy all 0x30 bytes
// (AAINavigator::AttemptSteer); a copy construction copies the members only
// (AAISteer::AttemptSteer). Reset is AIMoveGoal_t::Reset and the empty GetGoal copy
// is AIMoveGoal_t::GetGoal.
struct __attribute__((aligned(16))) AIMoveGoal_t {
    const TVector4 &GetGoal() const;
    void Reset();

    TVector4 m_vGoal;       // 0x00
    TVector4 m_vFacing;     // 0x10
    TINT m_iUnk20;          // 0x20
    TINT m_eMoveType;       // 0x24
    TFLOAT m_fRadius;       // 0x28
};

#endif
