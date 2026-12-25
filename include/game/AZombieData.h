#ifndef GAME_AZOMBIEDATA_H
#define GAME_AZOMBIEDATA_H

#include "toshi/Defines.h"

class TTRB;

// The zombies' tuning data (the "Main" symbol of
// data/Enemies/ZombieData.trb, which AZombieBase::InitialiseClass loads; the
// pointer is AZombieData::ms_pSingleton in .sdata). Its class is unknown, so it is named
// after the pointer.
class AZombieData {
public:
    TFLOAT m_fSpeed; // 0x0: AZombieBase's speed at 0x158
    TFLOAT m_fPossessedSpeed; // 0x4: its speed (0x15C) while possessed
    TFLOAT m_fMoveSpeed; // 0x8: its speed (0x15C) otherwise
    TFLOAT m_fSummonTime; // 0xC: the time before the next summon
    TFLOAT m_fStunTime; // 0x10: the time after a stun
    TFLOAT m_fRange; // 0x14: AZombieBehaviour's range

    static AZombieData *ms_pSingleton;
};

// The file they come from and its name (game/AZombieData.cpp).
extern TTRB *g_pZombieDataTRB;
extern const TCHAR *g_szZombieDataFile;

#endif
