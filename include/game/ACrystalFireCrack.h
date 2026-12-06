#ifndef GAME_ACRYSTALFIRECRACK_H
#define GAME_ACRYSTALFIRECRACK_H

#include "game/ACrystal.h"
#include "toshi/TVector4.h"

// A crack in a fire crystal (0x190 bytes): an ACrystal whose keyframed
// values make it flare up and then shatter. Its code is in
// src/game/ACrystalFireCrack.cpp. The overrides keep the slot names of
// ANTWorldEntity.h and ACrystal.h; Unk7F1FB274 has no name in the game or
// in a Toshi decompilation, so it keeps its address.
class ACrystalFireCrack : public ACrystal {
    TDECLARE_CLASS();

public:
    ACrystalFireCrack();

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F1FA050(const TString8 &a_rModelName);                   // slot 72

    void Unk7F1FB274(const TVector4 &a_rcVec, const TVector4 &a_rcDirection, const TVector4 &a_rcUp);
};

#endif
