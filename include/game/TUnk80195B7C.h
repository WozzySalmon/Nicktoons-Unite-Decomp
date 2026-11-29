#ifndef GAME_TUNK80195B7C_H
#define GAME_TUNK80195B7C_H

#include "toshi/Defines.h"

// What the grunt units show of the object pointed to by lbl_80195B7C:
// the melee grunts read +4, the bombers +8.
struct TUnk80195B7CA {
    TUINT8 m_aUnk0[4];
    TINT m_iUnk4; // read by ASyndicateGruntMelee's constructor
    TINT m_iUnk8; // read by ASyndicateGruntBomber's constructor
    TINT m_iUnkC; // read by ASyndicateGruntW's constructor
};

struct TUnk80195B7CB {
    TUINT8 m_aUnk0[4];
    TFLOAT m_fUnk4; // read by ASyndicateGruntMelee::Unk7F0CB044
    TFLOAT m_fUnk8; // read by ASyndicateGruntBomber::Unk7F0CB044
};

// The grunt schedule's slot 19 reads four floats from the object at +8.
struct TUnk7F0CCF44Data {
    TFLOAT m_fUnk0;
    TFLOAT m_fUnk4;
    TFLOAT m_fUnk8;
    TUINT8 m_aUnkC[8];
    TFLOAT m_fUnk14;
};

struct TUnk80195B7C {
    TUnk80195B7CA *m_pUnk0;
    TUnk80195B7CB *m_pUnk4;
    TUnk7F0CCF44Data *m_pUnk8; // ASyndicateGruntSchedule::Unk7F0C7600
    TUnk80195B7CB *m_pUnkC; // ASyndicateGruntSchedule::Unk7F1C0358
    TUnk7F0CCF44Data *m_pUnk10; // ASyndicateGruntSchedule::Unk7F0CCEA0
};

extern TUnk80195B7C *g_pUnk80195B7C __asm__("lbl_80195B7C");

#endif
