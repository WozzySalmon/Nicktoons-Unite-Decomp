#ifndef GAME_AATTACKRANGE_H
#define GAME_AATTACKRANGE_H

#include "toshi/Defines.h"

// Where an enemy stands for one of its weapons (0x14 bytes). The files of the grunts, the
// Doomsday trooper, the ghosts and Goddard all have these five numbers for each weapon.
// The names are ours: the first three are what GetPreferredRange gives.
struct AAttackRange {
    TFLOAT m_fPreferredMin;       // 0x0
    TFLOAT m_fPreferredMax;       // 0x4
    TFLOAT m_fPreferredTolerance; // 0x8
    TFLOAT m_fMinDistance;        // 0xC: the weapon is for enemies between these two distances
    TFLOAT m_fMaxDistance;        // 0x10
};

#endif
