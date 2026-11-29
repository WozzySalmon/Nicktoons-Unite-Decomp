#ifndef GAME_AJELLYFISH_HARVESTER_SCHEDULE_H
#define GAME_AJELLYFISH_HARVESTER_SCHEDULE_H

#include "toshi/Defines.h"
#include "game/AEnemySchedule.h"

// A jellyfish harvester's enemy schedule (0x58 bytes). InitialiseClass
// registers "JFHarvesterSchedule_Face", "_Chase" and "_SpitOut" in the table
// at 0x80128CDC. The code is in src/game/AJellyFishHarvesterSchedule.cpp.
class AJellyFishHarvesterSchedule : public AEnemySchedule {
    TDECLARE_CLASS();

public:
    AJellyFishHarvesterSchedule();

    virtual void *Unk7F1C1D6C(TINT a_iUnk); // slot 11
    virtual void Unk7F1C0B78(TINT a_iUnk, TBOOL a_bUnk); // slot 14
    virtual TBOOL Unk7F1C0EC0(TINT a_iUnk); // slot 16
    virtual void Unk7F1C0358(TINT a_iUnk, TFLOAT a_fDeltaTime); // slot 17
    virtual void Unk7F0E8364(TINT a_iUnk); // slot 27 (new)

    // Stand-in for an inline member removed by the linker.
    static TSTRIPPED TFLOAT StrippedConstant();
};

// The schedule's own definition table.
extern TUnk7F1C27E4Table<3> g_oUnk80128CDC;

#endif
