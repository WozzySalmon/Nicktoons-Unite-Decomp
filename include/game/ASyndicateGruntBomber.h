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
    ASyndicateGruntBomber() __asm__("fn_7F0CC2EC");
    virtual ~ASyndicateGruntBomber() {}

    virtual TINT Unk145() __asm__("fn_7F0CC43C"); // returns 2
    virtual TFLOAT Unk7F0CB044() __asm__("fn_7F0CC444");
};

#endif
