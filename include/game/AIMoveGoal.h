#ifndef GAME_AIMOVEGOAL_H
#define GAME_AIMOVEGOAL_H

#include "toshi/TVector4.h"

// OpenToshi's AIMoveGoal_t, 0x30 bytes in this game. Reset is
// fn_7F1AD0C4 and the empty GetGoal copy is fn_7F1AD0C0.
struct AIMoveGoal_t {
    const TVector4 &GetGoal() const __asm__("fn_7F1AD0C0");
    void Reset() __asm__("fn_7F1AD0C4");

    TVector4 m_vGoal;       // 0x00
    TVector4 m_vFacing;     // 0x10
    TINT m_iUnk20;          // 0x20
    TINT m_eMoveType;       // 0x24
    TFLOAT m_fRadius;       // 0x28
    TUINT8 m_aUnk2C[4];     // 0x2C: assignments copy all 0x30 bytes
};

#endif
