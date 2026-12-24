#ifndef GAME_AZOMBIEBEHAVIOUR_H
#define GAME_AZOMBIEBEHAVIOUR_H

#include "game/AAIBehaviour.h"
#include "game/ANTWorldEntity.h"

class ANTCharEntity;
class AZombieBase;

// The behaviour of the zombies (0xE0 bytes, aligned to 16, all of it in
// AAIBehaviour). Its vtable is _vt.16AZombieBehaviour; tools/vtdiff.py
// against lbl_800977B0 (AAIBehaviour) gives four overrides, slots 14, 27,
// 33 and 41, besides GetClass and the inline destructor. The code is in
// game/AZombieBehaviour.cpp.
class AZombieBehaviour : public AAIBehaviour {
    TDECLARE_CLASS();

public:
    AZombieBehaviour();
    virtual ~AZombieBehaviour() {}

    AZombieBase *GetZombie();

    virtual void SelectSchedule(); // slot 14
    virtual TINT IsTargetValid(ANTCharEntity *a_pEntity); // slot 27 (fn_7F1A6D08)
    virtual TBOOL HandleTaskStart(TINT a_iArg1, TINT a_iArg2); // slot 33
    virtual TUnk7F0AEBDCNode *ChooseEnemy(); // slot 41

    TINT ChoosePossessedSchedule();
    TINT ChooseFreeSchedule();
    TFLOAT GetSelectedEnemyDistanceSq();

    TFLOAT UnkStripped() TSTRIPPED;
};

#endif
