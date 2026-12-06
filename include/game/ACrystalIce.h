#ifndef GAME_ACRYSTALICE_H
#define GAME_ACRYSTALICE_H

#include "game/ACrystal.h"
#include "toshi/TVector4.h"

// An ice crystal (0x190 bytes): an ACrystal whose two keyframed values make
// it grow and melt. Its code is in src/game/ACrystalIce.cpp. The overrides
// keep the slot names of ACrystal.h and ANTWorldEntity.h; the new slot has no
// name in the game or in a Toshi decompilation, so it keeps its address.
class ACrystalIce : public ACrystal {
    TDECLARE_CLASS();

public:
    ACrystalIce();

    virtual void Unk7F1FA050(const TString8 &a_rModelName); // slot 72
    virtual void Unk7F1FB784(const TVector4 &a_rcVec, const TVector4 &a_rcDirection); // slot 73

    // An inline member the original linker removed: its "" is the four
    // zero bytes after "bad_alloc" in this unit's .rodata (as in AActorGary.h).
    const TCHAR *UnkStripped() TSTRIPPED;
};

inline const TCHAR *ACrystalIce::UnkStripped() { return ""; }

#endif
