#ifndef GAME_AACTORHARVESTERSUCK_H
#define GAME_AACTORHARVESTERSUCK_H

#include "game/AActor.h"
#include "game/TUnk7F1E5474.h"

// A 0x210-byte actor: AActor plus a 0xA0-byte harvester/vacuum state at
// 0x170. Its four changed virtual slots (1, 11, 18, 22) are the ones
// tools/vtdiff.py lists between lbl_80090198 and AActor's lbl_8008E6D0.
class AActorHarvesterSuck : public AActor {
    TDECLARE_CLASS();

public:
    AActorHarvesterSuck();
    virtual ~AActorHarvesterSuck();


    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F08461C(TINT a_iUnk); // slot 18
    virtual void Unk7F083C50(); // slot 22

    // Stand-in for the empty string the original's .rodata keeps just after
    // "bad_alloc": the function that used it was removed by the linker.
    const TCHAR *UnkStripped() TSTRIPPED;

    TUnk7F1E5474 m_oUnk170; // 0x170
};

inline const TCHAR *AActorHarvesterSuck::UnkStripped() { return ""; }

#endif
