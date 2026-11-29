#ifndef GAME_AGHOSTRATBEHAVIOUR_H
#define GAME_AGHOSTRATBEHAVIOUR_H

#include "game/AEnemyBehaviour.h"

// Placeholder for AGhostRat's behaviour (its class registration is in
// game/Unk7F0F81E8.cpp, still the original's code). AGhostRat creates one in
// slot 134 and inserts it into the entity's component list.
class AGhostRatBehaviour : public AEnemyBehaviour {
public:
    static TClass ms_oClass;

};

#endif
