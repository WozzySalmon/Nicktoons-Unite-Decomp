#ifndef GAME_TUNK7F1FBFBC_H
#define GAME_TUNK7F1FBFBC_H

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
class TUnk7F1FBFBC : public TSingleton<TUnk7F1FBFBC> {
public:
    TUnk7F1FBFBC();
    virtual ~TUnk7F1FBFBC();

    void Unk7F1FBC1C(const TVector4 &a_rUnk1, const TVector4 &a_rUnk2);
    void Unk7F1FBC74(const TVector4 &a_rUnk1, const TVector4 &a_rUnk2, const TVector4 &a_rUnk3);
    void Unk7F1FBD28(const TVector4 &a_rUnk1, const TVector4 &a_rUnk2, const TVector4 &a_rUnk3);
    void Unk7F1FBD74(TFLOAT a_fDeltaTime);
    ACrystalIce *Unk7F1FBEB4();
    ACrystalFire *Unk7F1FBF64();
    ACrystalFireCrack *Unk7F1FBF90();

    ACrystalIce *m_apUnk04[0x60];        // 0x04
    ACrystalFire *m_apUnk184[0x20];      // 0x184
    ACrystalFireCrack *m_apUnk204[0x20]; // 0x204
    AParticleEmitter *m_pUnk284;         // 0x284
};

#endif
