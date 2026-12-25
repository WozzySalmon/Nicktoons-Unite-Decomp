#ifndef GAME_ACRYSTALCENTRE_H
#define GAME_ACRYSTALCENTRE_H

#include "game/ACrystalIce.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"

// A crystal centre (0x1F0 bytes): an ACrystalIce that starts an effect when
// the parent updates it. The code is in src/game/ACrystalCentre.cpp.
class ACrystalCentre : public ACrystalIce {
    TDECLARE_CLASS();

public:
    ACrystalCentre();

    virtual void Tick(TFLOAT a_fTime); // slot 11
    virtual void Spawn(const TVector4 &a_rUnk1, const TVector4 &a_rDirection); // slot 73

    void LoadModelWithTime(const TString8 &a_rModelName, TFLOAT a_fTime);
    void Hide();

    TFLOAT m_fScaleFactor;                     // 0x190
    TUINT8 m_aUnk194[0xC];                // 0x194
    TMatrix44 m_mtx1A0;                   // 0x1A0
    TINT m_iEffectState;                       // 0x1E0
    AParticleEmitter *m_pEmitter;           // 0x1E4
    TUINT8 m_aUnk1E8[0x8];                // 0x1E8
};

#endif
