#ifndef GAME_AGIANTCLAMBEHAVIOUR_H
#define GAME_AGIANTCLAMBEHAVIOUR_H

#include "game/AEnemyBehaviour.h"
#include "game/AGiantClam.h"

// The giant clam's enemy behaviour (0x120 bytes, like its parent). Its
// slot-14 override chooses one of the schedules in AGiantClamSchedule from
// the target's height, distance and bearing. The names and slots come from
// tools/vtdiff.py against AEnemyBehaviour's vtable; the body is in
// src/game/AGiantClamBehaviour.cpp.
class AGiantClamBehaviour : public AEnemyBehaviour {
    TDECLARE_CLASS();

public:
    AGiantClamBehaviour();
    virtual ~AGiantClamBehaviour();

    virtual void SelectSchedule(); // slot 14
    virtual T2GenericDList::Node *FindBestEnemy(); // slot 22
    virtual TINT IsTargetValid(ANTCharEntity *a_pEntity); // slot 27
    virtual TFLOAT GetSightRange(); // slot 29: inline, after the static initialiser
    virtual void HandleMessage(TObject *a_pSender, TINT a_iMessage, const TVector4 &a_rcPosition); // slot 35: inline, empty
    virtual AAIEnemyNode *ChooseEnemy(); // slot 41
    virtual TINT IsEnemy(ANTCharEntity *a_pEntity); // slot 42

    // Stand-ins for inline functions whose data the original linker left in
    // this unit's .rodata: the empty string before "[ERROR] ..." and the
    // -1.0f after slot 22's constants.
    const TCHAR *UnkStrippedEmpty() TSTRIPPED;
    TFLOAT UnkStrippedFloat() TSTRIPPED;
};

inline const TCHAR *AGiantClamBehaviour::UnkStrippedEmpty() { return ""; }


#endif
