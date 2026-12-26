#ifndef GAME_ADOOMSDAYTROOPERDATA_H
#define GAME_ADOOMSDAYTROOPERDATA_H

#include "toshi/Defines.h"
#include "game/AAttackRange.h"

class TTRB;

// The object g_pDoomsdayTrooperData points to. Only the
// members the Doomsday trooper's code reads are described here.
struct ADoomsdayTrooperWaitTimes {
    TFLOAT m_afAttackWaits[4]; // 0x00: ADoomsdayTrooperSchedule::GetAttackWaitTime reads them
};

struct ADoomsdayTrooperRanges {
    AAttackRange m_oWeapon9;  // 0x0
    AAttackRange m_oWeapon10; // 0x14
    AAttackRange m_oWeapon8;  // 0x28: the charge
};

struct ADoomsdayTrooperData {
    TINT *m_pStartHealth; // 0x00: four
    TFLOAT *m_pfUnusedSightRanges;       // 0x04: not read: four times 15.0, where the grunts have their sight ranges
    ADoomsdayTrooperWaitTimes *m_pWaitTimes; // 0x08
    ADoomsdayTrooperRanges *m_pRanges; // 0x0C
    TFLOAT *m_pfUnusedTuning;            // 0x10: not read: one number, 1.7, like the grunts' speed
};

extern ADoomsdayTrooperData *g_pDoomsdayTrooperData;

// The file they come from and its name (game/ADoomsdayTrooperData.cpp).
extern TTRB *g_pDoomsdayTrooperDataTRB;
extern const TCHAR *g_szDoomsdayTrooperDataFile;

#endif
