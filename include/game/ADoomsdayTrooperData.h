#ifndef GAME_ADOOMSDAYTROOPERDATA_H
#define GAME_ADOOMSDAYTROOPERDATA_H

#include "toshi/Defines.h"

// Placeholder for the object whose pointer is at g_pDoomsdayTrooperData. Only the
// members the Doomsday trooper's code reads are described here.
struct ADoomsdayTrooperRangesView {
    TFLOAT m_afAttackWaits[4]; // 0x00..0x0F: three axis values read by slot 19
};

struct ADoomsdayTrooperRanges {
    TFLOAT m_afPreferredRange1[4];   // 0x00..0x0F: the three target positions slot 60 reads
    TFLOAT m_fNearDistance;      // 0x10: near distance of the Doomsday trooper's attack
    TFLOAT m_fPreferredMin2;      // 0x14: its Chosen target
    TFLOAT m_fPreferredMax2;      // 0x18
    TFLOAT m_fPreferredTolerance2;      // 0x1C
    TFLOAT m_fChargeMinDistance;      // 0x20: minimum distance
    TFLOAT m_fUnk24;      // 0x24
    TFLOAT m_fPreferredMin3;      // 0x28
    TFLOAT m_fPreferredMax3;      // 0x2C
    TFLOAT m_fPreferredTolerance3;      // 0x30: charging target
    TFLOAT m_fUnk34;      // 0x34
    TFLOAT m_fChargeMaxDistance;      // 0x38: squared radius used by slot 17
};

struct ADoomsdayTrooperData {
    TINT *m_pStartHealth; // 0x00
    TINT m_iUnk4;               // 0x04
    ADoomsdayTrooperRangesView *m_pWaitTimes; // 0x08
    ADoomsdayTrooperRanges *m_pRanges; // 0x0C
};

extern ADoomsdayTrooperData *g_pDoomsdayTrooperData __asm__("g_pDoomsdayTrooperData");

#endif
