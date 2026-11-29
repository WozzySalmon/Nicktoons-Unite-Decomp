#ifndef GAME_AWALKERBEHAVIOUR_H
#define GAME_AWALKERBEHAVIOUR_H

#include "game/AAIBehaviour.h"

// Placeholder for the walking enemy's behaviour, whose constructor is
// fn_7F0F5DD0. Only the field AWalkerSchedule's slot 16 writes is here.
class AWalkerBehaviour : public AAIBehaviour {
public:
    TUINT8 m_aUnkE0[0x124 - 0xE0]; // 0xE0..0x123
    TFLOAT m_fUnk124; // 0x124: set to 4.0f on task 0x82
};

#endif
