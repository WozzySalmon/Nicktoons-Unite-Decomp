#ifndef GAME_ADOOMSDAYTROOPERDATA_H
#define GAME_ADOOMSDAYTROOPERDATA_H

#include "toshi/Defines.h"

// Placeholder for the object whose pointer is at g_pDoomsdayTrooperData. Only the
// members the Doomsday trooper's code reads are described here.
struct TUnk80195AFCEntry {
    TFLOAT m_afUnk0[4]; // 0x00..0x0F: three axis values read by slot 19
};

struct TUnk80195AFCObject {
    TFLOAT m_afUnk0[4];   // 0x00..0x0F: the three target positions slot 60 reads
    TFLOAT m_fUnk10;      // 0x10: near distance of the Doomsday trooper's attack
    TFLOAT m_fUnk14;      // 0x14: its Chosen target
    TFLOAT m_fUnk18;      // 0x18
    TFLOAT m_fUnk1C;      // 0x1C
    TFLOAT m_fUnk20;      // 0x20: minimum distance
    TFLOAT m_fUnk24;      // 0x24
    TFLOAT m_fUnk28;      // 0x28
    TFLOAT m_fUnk2C;      // 0x2C
    TFLOAT m_fUnk30;      // 0x30: charging target
    TFLOAT m_fUnk34;      // 0x34
    TFLOAT m_fUnk38;      // 0x38: squared radius used by slot 17
};

struct ADoomsdayTrooperData {
    TINT *m_pUnk0; // 0x00
    TINT m_iUnk4;               // 0x04
    TUnk80195AFCEntry *m_pUnk8; // 0x08
    TUnk80195AFCObject *m_pUnkC; // 0x0C
};

extern ADoomsdayTrooperData *g_pDoomsdayTrooperData __asm__("g_pDoomsdayTrooperData");

#endif
