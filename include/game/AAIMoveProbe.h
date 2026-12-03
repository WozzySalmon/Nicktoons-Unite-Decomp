#ifndef GAME_AAIMOVEPROBE_H
#define GAME_AAIMOVEPROBE_H

#include "game/ANTEntityComponent.h"
#include "toshi/TClass.h"
#include "toshi/TVector4.h"
#include "game/TUnk7F068444.h"

class ANTCharEntity;

// AAIMoveProbe (OpenToshi's class of the same name). The unit's code needs
// its CheckGroundMove and the obstruction it recorded at 0x20.
class AAIMoveProbe : public ANTEntityComponent {
    TDECLARE_CLASS();

public:
    // OpenToshi's AAIMoveProbe::CheckGroundMove; the game's copy is in
    // game/Unk7F1B9EFC.cpp. 5 means a clear move.
    TINT CheckGroundMove(const TVector4 &a_rvStart, TVector4 &a_rvGoal, TUINT a_uiFlags) __asm__("fn_7F1BA540");
    // OpenToshi's AAIMoveProbe::CheckJumpMove and CheckFlyMove.
    TINT CheckJumpMove(const TVector4 &a_rvStart, TVector4 &a_rvGoal, TUINT a_uiFlags) __asm__("fn_7F1BBC4C");
    TINT CheckFlyMove(const TVector4 &a_rvStart, TVector4 &a_rvGoal, TUINT a_uiFlags) __asm__("fn_7F1BC054");
    // OpenToshi's AAIMoveProbe::IsStandablePosition (the arguments match:
    // ABob's karate lunge passes the target, a distance, 2 and 1.0f).
    TBOOL IsStandablePosition(const TVector4 &a_rvPosition, TFLOAT a_fProbeDist, TINT a_iUnk, TFLOAT a_fUnk) __asm__("fn_7F1BBA34");

    TUINT8 m_aUnk18[0x8];    // 0x18..0x1F
    // 0x20: the collision object of the last obstruction; its owner (0x34)
    // is the entity, its owner kind (0x3C) 2 for a moving one.
    TUnk7F068444 *m_pUnk20;
    TUINT8 m_aUnk24[0xC];    // 0x24..0x2F
    // 0x30: the obstruction's normal, zero when there is none (AAISteer).
    TVector4 m_vObstructionNormal;
};

#endif
