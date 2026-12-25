#ifndef GAME_ATWINPARTICLEEFFECT_H
#define GAME_ATWINPARTICLEEFFECT_H

#include "toshi/Defines.h"

class TVector4;
class TPString8;
class AParticleSystemGeneric;

// Two particle effects started, moved and stopped together (0x10 bytes; at
// AWeaponGhostFist+0x10 and +0x20 and AVlad+0x49C). The default names are
// the ghost fist's "ghost_fist_fire" and "ghost_fist_chargeup".
// ATwinParticleEffect::~ATwinParticleEffect is its destructor (bit 0 of its in-charge flag frees
// the object).
class ATwinParticleEffect {
public:
    ATwinParticleEffect();
    ATwinParticleEffect(const TPString8 *a_pName1, const TPString8 *a_pName2);
    ~ATwinParticleEffect();
    // Starts both effects at a_rPosition (stopping any running ones first).
    void Start(const TVector4 &a_rPosition);
    // Stops both effects.
    void Stop();
    // Moves both effects to a_rPosition.
    void SetPosition(const TVector4 &a_rPosition);

    AParticleSystemGeneric *m_pEffect1; // 0x0
    AParticleSystemGeneric *m_pEffect2; // 0x4
    const TPString8 *m_pName1;          // 0x8
    const TPString8 *m_pName2;          // 0xC
};

#endif
