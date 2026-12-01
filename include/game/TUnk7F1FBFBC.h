#ifndef GAME_TUNK7F1FBFBC_H
#define GAME_TUNK7F1FBFBC_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"

class ACrystalIce;
class ACrystalFire;
class ACrystalFireCrack;
class AParticleEmitter;

// The data preceding the crystal manager's vtable (0x288 bytes).
class TUnk7F1FBFBCData {
public:
    TUINT32 m_iUnk00;
    ACrystalIce *m_apUnk04[0x60];         // 0x04
    ACrystalFire *m_apUnk184[0x20];       // 0x184
    ACrystalFireCrack *m_apUnk204[0x20]; // 0x204
    AParticleEmitter *m_pUnk284;
};

// The crystal pools built by fn_7F1FBA84 (0x28C bytes), named after their
// destructor at fn_7F1FBFBC. The first virtual slot is pure; the destructor
// is the second slot.
class TUnk7F1FBFBC : public TUnk7F1FBFBCData {
public:
    virtual void Unk0() = 0;
    TUnk7F1FBFBC();
    virtual ~TUnk7F1FBFBC();

    void Unk7F1FBC1C(const TVector4 &a_rUnk1, const TVector4 &a_rUnk2);
    void Unk7F1FBC74(const TVector4 &a_rUnk1, const TVector4 &a_rUnk2, const TVector4 &a_rUnk3);
    void Unk7F1FBD28(const TVector4 &a_rUnk1, const TVector4 &a_rUnk2, const TVector4 &a_rUnk3);
    void Unk7F1FBD74(TFLOAT a_fDeltaTime);
    ACrystalIce *Unk7F1FBEB4();
    ACrystalFire *Unk7F1FBF64();
    ACrystalFireCrack *Unk7F1FBF90();

    static TUnk7F1FBFBC *ms_pSingleton;
};

#endif
