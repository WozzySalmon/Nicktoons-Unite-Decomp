#ifndef GAME_AGORILLA_H
#define GAME_AGORILLA_H

#include "game/AFriendEntity.h"
#include "game/AAnimationBreakpointFrame.h"

class AAIBehaviour;
class AAnimatableObject;
class AAnimationBreakpoint;
class AAnimationEvent;
class TVector4;

// A gorilla (0x300 bytes): its TClass derives from AFriendEntity's. The
// overrides come from tools/vtdiff.py on _vt.8AGorilla against AFriendEntity's
// _vt.13AFriendEntity, with the slots' names from the parent headers. Slot 150 is
// new here. The code is in src/game/AGorilla.cpp.
class AGorilla : public AFriendEntity {
    TDECLARE_CLASS();

public:
    AGorilla();
    virtual ~AGorilla();

    virtual TFLOAT GetGroundCheckRadius(); // slot 27
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual TINT CanBeControlled(); // slot 111, inline after the static initialiser
    virtual void PossessedAttack(); // slot 113
    virtual void PossessedChargeAttack(TINT a_iReleased); // slot 114
    virtual void PlayStateAnimation(TINT a_iState); // slot 133
    virtual AAIBehaviour *CreateBehaviour(); // slot 134
    virtual void CreateSchedule(); // slot 136
    virtual void OnAnimationBreakpoint(AAnimatableObject *a_pObject, AAnimationBreakpoint *a_pBreakpoint); // slot 138
    virtual void OnAnimationEnd(AAnimatableObject *a_pObject, AAnimationEvent *a_pEvent); // slot 140
    virtual void UpdateStateAnimation(TFLOAT a_fDeltaTime); // slot 141
    virtual TBOOL IsIgnoredByEnemies(); // slot 145, inline after the static initialiser
    virtual TINT HitCharactersInFront(const TVector4 &a_rcDirection, TFLOAT a_f1, TFLOAT a_f2, TINT a_iMessage); // slot 150
    // Stripped; only its -1.0f survives in the original's .rodata.
    TFLOAT UnkStripped() TSTRIPPED;

    // Called by slot 138 for the "smashImpact" animation breakpoint.
    void SmashGround();

    TFLOAT m_fCountdown;    // 0x2F0: countdown reduced by slot 141
    TINT m_iLeftHandBone;      // 0x2F4: "c_l_hand" bone
    TINT m_iRightHandBone;      // 0x2F8: "c_r_hand" bone
    TINT m_iUnk2FC;      // 0x2FC
};

inline TINT AGorilla::CanBeControlled() { return 1; }
inline TBOOL AGorilla::IsIgnoredByEnemies() { return TTRUE; }

#endif
