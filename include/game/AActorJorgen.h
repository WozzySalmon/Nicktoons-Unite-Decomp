#ifndef GAME_AACTORJORGEN_H
#define GAME_AACTORJORGEN_H

#include "game/AActorTokenMiniGame.h"

// One of the actors of the mini-games (0x4c0 bytes). Its main vtable is
// _vt.12AActorJorgen and differs from AActorTokenMiniGame's (_vt.19AActorTokenMiniGame) in
// three slots (tools/vtdiff.py): the destructor, slot 35 and slot 96.
// The code is in src/game/AActorJorgen.cpp.
class AActorJorgen : public AActorTokenMiniGame {
    TDECLARE_CLASS();

public:
    AActorJorgen();
    virtual ~AActorJorgen();

    virtual void PostCreate(); // slot 35: the parent name from ANTWorldEntity.h
    virtual TINT GetPortrait(); // slot 96: the parent name from AActorTokenMiniGame.h

    static TFLOAT UnkStripped() TSTRIPPED;
};

// Inline: the original emits these after the static initialiser.
inline AActorJorgen::~AActorJorgen() {}
inline TINT AActorJorgen::GetPortrait() { return 0x1a; }

#endif
