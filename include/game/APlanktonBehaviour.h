#ifndef GAME_APLANKTONBEHAVIOUR_H
#define GAME_APLANKTONBEHAVIOUR_H

#include "game/AEnemyBehaviour.h"

class ANTWorldEntity;

// The plankton boss's AI behaviour (0x120 bytes, like AEnemyBehaviour). Its
// unit is src/game/APlanktonBehaviour.cpp (was game/APlanktonBehaviour.cpp).
// tools/vtdiff.py against _vt.15AEnemyBehaviour shows overrides of slots 14,
// 29, 33, 41, 49, 59 and 60; the names are those of the shared declarations.
class APlanktonBehaviour : public AEnemyBehaviour {
    TDECLARE_CLASS();

public:
    APlanktonBehaviour();
    virtual ~APlanktonBehaviour();

    virtual void SelectSchedule(); // slot 14
    virtual TFLOAT GetSightRange(); // slot 29: inline
    virtual TBOOL HandleTaskStart(TINT a_iArg1, TINT a_iArg2); // slot 33
    virtual AAIEnemyNode *ChooseEnemy(); // slot 41
    virtual TBOOL FaceTarget(ANTWorldEntity *a_pTarget, TINT a_iUnk); // slot 49
    virtual TBOOL TurnsToAttacker(); // slot 59: inline
    virtual TBOOL GetPreferredRange(TFLOAT *a_pf1, TFLOAT *a_pf2, TFLOAT *a_pf3, TINT a_iWeapon); // slot 60

    // Stand-in for a stripped inline member: its -1.0f is in this unit's
    // .rodata after slot 60's constants.
    TFLOAT UnkStripped() TSTRIPPED;
};

// Inline: emitted after the static initialiser.
inline TFLOAT APlanktonBehaviour::GetSightRange()
{
    return 20.0f;
}

inline TBOOL APlanktonBehaviour::TurnsToAttacker() { return TFALSE; }

#endif
