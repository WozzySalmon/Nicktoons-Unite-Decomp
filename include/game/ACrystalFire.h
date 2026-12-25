#ifndef GAME_ACRYSTALFIRE_H
#define GAME_ACRYSTALFIRE_H

#include "game/ACrystal.h"
#include "game/AParticle.h"
#include "toshi/TMatrix44.h"

// A fire crystal (0x1E0 bytes): an ACrystal that grows, sheds a particle and
// fades out. Its code is in src/game/ACrystalFire.cpp. The two overrides keep
// the slot names of ACrystal.h; the other functions have no name in a Toshi
// decompilation, so they keep their addresses.
class ACrystalFire : public ACrystal {
    TDECLARE_CLASS();

public:
    ACrystalFire();
    virtual ~ACrystalFire() {}

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void LoadModel(const TString8 &a_rModelName);                    // slot 72

    void Spawn(const TVector4 &a_rcVec, const TVector4 &a_rcDirection, const TVector4 &a_rcUp,
                     AParticle *a_pParticle);

    TMatrix44 m_oFireTransform;  // 0x190
    AParticle *m_pParticle; // 0x1D0
    TFLOAT m_fScaleFactor;     // 0x1D4
    TUINT8 m_aUnk1D8[0x8]; // 0x1D8
};

#endif
