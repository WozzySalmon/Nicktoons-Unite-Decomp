#ifndef GAME_ASYNDICATEGRUNTBOMBER_H
#define GAME_ASYNDICATEGRUNTBOMBER_H

#include "game/ASyndicateGrunt.h"

// ASyndicateGruntBomber is 0x430 bytes, the same size as its parent. Its
// three vtable pointers are at 0x24, 0x28 and 0x2F4. The only slots it
// changes are 145 (0 instead of 2) and 179 (a different global offset).
class ASyndicateGruntBomber : public ASyndicateGrunt {
public:

    TDECLARE_CLASS();

public:
    ASyndicateGruntBomber();
    virtual ~ASyndicateGruntBomber() {}

    virtual TINT GetEnemyType(); // returns 2
    virtual TFLOAT GetAttackMemoryTime();
};

#endif
