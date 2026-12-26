#ifndef GAME_AGODDARDISDBEHAVIOUR_H
#define GAME_AGODDARDISDBEHAVIOUR_H

#include "game/AEnemyBehaviour.h"
#include "game/AGoddardISDData.h"

// Goddard's 0x120-byte enemy behaviour (src/game/AGoddardISDBehaviour.cpp).
// Its vtable differs from AEnemyBehaviour's in slots 3, 12, 14, 29, 33, 39
// and 60 (tools/vtdiff.py _vt.20AGoddardISDBehaviour _vt.15AEnemyBehaviour). Slot 14
// reacts to the enemy's movement state and starts one of the schedules in
// the owner's component list; slot 33 maps the schedule's task ids to the
// enemy's animation states and slot 60 provides three range values from
// the singleton at g_pGoddardISDData. All names but the class's come from the
// parent headers or from the functions' addresses.
class AGoddardISDBehaviour : public AEnemyBehaviour {
    TDECLARE_CLASS();

public:
    AGoddardISDBehaviour();
    virtual ~AGoddardISDBehaviour();

    virtual void OnScheduleFinished(TINT a_iSchedule, TBOOL a_bFailed);   // slot 12
    virtual void SelectSchedule();                            // slot 14
    virtual TFLOAT GetSightRange();                          // slot 29
    virtual TBOOL HandleTaskStart(TINT a_iArg1, TINT a_iArg2); // slot 33
    virtual TBOOL NeedsNewEnemy();                          // slot 39
    virtual TBOOL GetPreferredRange(TFLOAT *a_pf1, TFLOAT *a_pf2, TFLOAT *a_pf3, TINT a_iWeapon); // slot 60

    // Chooses an animation state from a squared distance and the three
    // ranges in g_pGoddardISDData; writes it to the owner's slot 95.
    TINT ChooseWeapon(TFLOAT a_fDistSq);

    // Stand-ins for functions the original linker removed: their floats
    // are in this unit's .rodata after the retained functions' constants.
    TFLOAT UnkStripped() TSTRIPPED;
    TFLOAT UnkStripped2() TSTRIPPED;
};

// Inline: emitted after the static initialiser.
inline TFLOAT AGoddardISDBehaviour::GetSightRange()
{
    return g_pGoddardISDData->m_pTuning->m_fSightRange;
}

#endif
