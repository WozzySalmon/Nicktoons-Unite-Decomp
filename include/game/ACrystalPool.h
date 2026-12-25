#ifndef GAME_ACRYSTALPOOL_H
#define GAME_ACRYSTALPOOL_H

#include "toshi/Defines.h"
#include "toshi/TSingleton.h"
#include "toshi/TVector4.h"

class ACrystalIce;
class ACrystalFire;
class ACrystalFireCrack;
class AParticleEmitter;

// The crystal pools built by fn_7F1FBA84 (0x28C bytes), named after their
// destructor at fn_7F1FBFBC. A TSingleton (its empty base takes 0x0-0x3);
// the destructor is its only virtual function, so GCC 2.95 puts the vtable
// pointer after the data, at 0x288.
class ACrystalPool : public TSingleton<ACrystalPool> {
public:
    ACrystalPool();
    virtual ~ACrystalPool();

    void SpawnIce(const TVector4 &a_rUnk1, const TVector4 &a_rUnk2);
    void SpawnFire(const TVector4 &a_rUnk1, const TVector4 &a_rUnk2, const TVector4 &a_rUnk3);
    void SpawnFireCrack(const TVector4 &a_rUnk1, const TVector4 &a_rUnk2, const TVector4 &a_rUnk3);
    void Update(TFLOAT a_fDeltaTime);
    ACrystalIce *FindFreeIce();
    ACrystalFire *FindFreeFire();
    ACrystalFireCrack *FindFreeFireCrack();

    ACrystalIce *m_apIce[0x60];        // 0x04
    ACrystalFire *m_apFires[0x20];      // 0x184
    ACrystalFireCrack *m_apFireCracks[0x20]; // 0x204
    AParticleEmitter *m_pEmitter;         // 0x284
};

#endif
