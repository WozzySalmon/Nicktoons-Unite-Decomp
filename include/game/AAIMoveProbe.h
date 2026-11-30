#ifndef GAME_AAIMOVEPROBE_H
#define GAME_AAIMOVEPROBE_H

#include "game/ANTEntityComponent.h"
#include "toshi/TClass.h"
#include "toshi/TVector4.h"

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

    TUINT8 m_aUnk18[0x8];    // 0x18..0x1F
    ANTCharEntity *m_pUnk20; // 0x20: the last obstruction entity
};

#endif
