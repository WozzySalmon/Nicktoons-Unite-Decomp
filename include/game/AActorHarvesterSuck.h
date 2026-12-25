#ifndef GAME_AACTORHARVESTERSUCK_H
#define GAME_AACTORHARVESTERSUCK_H

#include "game/AActor.h"
#include "game/APopperVacuum.h"

// A 0x210-byte actor: AActor plus a 0xA0-byte harvester/vacuum state at
// 0x170. Its four changed virtual slots (1, 11, 18, 22) are the ones
// tools/vtdiff.py lists between _vt.19AActorHarvesterSuck and AActor's _vt.6AActor.
class AActorHarvesterSuck : public AActor {
    TDECLARE_CLASS();

public:
    AActorHarvesterSuck();
    virtual ~AActorHarvesterSuck();


    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetVisible(TINT a_iVisible); // slot 18
    virtual void PreRenderUpdate(); // slot 22

    // Stand-in for the empty string the original's .rodata keeps just after
    // "bad_alloc": the function that used it was removed by the linker.
    const TCHAR *UnkStripped() TSTRIPPED;

    APopperVacuum m_oVacuum; // 0x170
};

inline const TCHAR *AActorHarvesterSuck::UnkStripped() { return ""; }

#endif
