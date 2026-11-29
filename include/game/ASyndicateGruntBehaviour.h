#ifndef GAME_ASYNDICATEGRUNT_BEHAVIOUR_H
#define GAME_ASYNDICATEGRUNT_BEHAVIOUR_H

#include "game/AEnemyBehaviour.h"

// Placeholder for ASyndicateGruntBehaviour (game/Unk7F0CB0C8.cpp): its
// TClass parent is AEnemyBehaviour (0x120 bytes) and its vtable adds slot 67.
class ASyndicateGruntBehaviour : public AEnemyBehaviour {
public:
    static TClass ms_oClass;

    virtual void Unk67(TVector4 *a_pOut, TINT a_iUnk) __asm__("fn_7F0CB9A8"); // slot 67
};

#endif
