#ifndef GAME_ASYNDICATEGRUNTMELEE_H
#define GAME_ASYNDICATEGRUNTMELEE_H

#include "game/ASyndicateGrunt.h"

// ASyndicateGruntMelee is 0x430 bytes, the same size as its parent. Its
// three vtable pointers are at 0x24, 0x28 and 0x2F4, and it gives the
// parent's vtable the same three bases ASyndicateGruntBomber does. Its
// changes to the parent's vtable are slots 145 (1 instead of 0) and
// 179 (a different global offset).
class ASyndicateGruntMelee : public ASyndicateGrunt {
public:

    TDECLARE_CLASS();

public:
    ASyndicateGruntMelee();
    virtual ~ASyndicateGruntMelee() {}

    virtual TINT GetEnemyType();
    virtual TFLOAT GetAttackMemoryTime();
};

#endif
