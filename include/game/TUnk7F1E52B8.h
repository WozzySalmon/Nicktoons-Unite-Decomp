#ifndef GAME_TUNK7F1E52B8_H
#define GAME_TUNK7F1E52B8_H

#include "toshi/Defines.h"

class TVector4;
class TPString8;
class AParticleSystemGeneric;

// Two particle effects started, moved and stopped together (0x10 bytes; at
// AWeaponGhostFist+0x10 and +0x20 and AVlad+0x49C). The default names are
// the ghost fist's "ghost_fist_fire" and "ghost_fist_chargeup".
// fn_7F1E52F8 is its destructor (bit 0 of its in-charge flag frees the
// object).
class TUnk7F1E52B8 {
public:
    TUnk7F1E52B8();
    TUnk7F1E52B8(const TPString8 *a_pName1, const TPString8 *a_pName2);
    ~TUnk7F1E52B8();
    // Starts both effects at a_rPosition (stopping any running ones first).
    void Unk7F1E5320(const TVector4 &a_rPosition);
    // Stops both effects.
    void Unk7F1E53A8();
    // Moves both effects to a_rPosition.
    void Unk7F1E5410(const TVector4 &a_rPosition);

    AParticleSystemGeneric *m_pEffect1; // 0x0
    AParticleSystemGeneric *m_pEffect2; // 0x4
    const TPString8 *m_pName1;          // 0x8
    const TPString8 *m_pName2;          // 0xC
};

#endif
