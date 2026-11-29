#ifndef GAME_AWEAPONFLAREGUN_H
#define GAME_AWEAPONFLAREGUN_H

#include "game/AWeapon.h"
#include "toshi/TVector4.h"

// Jimmy's flare gun (0x1C bytes). The two model instances are the gun and
// the goggles; the third field is the "nozzle" joint of the gun, looked up
// once in the constructor. The code is in src/game/AWeaponFlareGun.cpp.
// The base class's unit is still the original's code, so the inherited
// virtual functions keep their addresses' names.
class AWeaponFlareGun : public AWeapon {
    TDECLARE_CLASS();

public:
    AWeaponFlareGun();
    virtual ~AWeaponFlareGun();

    // Inline: emitted after the static initialiser (fn_7F18FB78).
    TINT Unk7F18BA04() { return 0xA; }
    void Unk7F18BA0C(TFLOAT a_fDeltaTime) __asm__("fn_7F18F8CC");
    void Unk7F18B490(TBOOL a_bUnk) __asm__("fn_7F18FAA0");
    virtual void Unk7F18F8D0(const TVector4 &a_rDirection, const TVector4 *a_pOffset) __asm__("fn_7F18F8D0");

    TINT m_iUnk10;              // 0x10
    TINT m_iUnk14;              // 0x14: the joint found by the "nozzle" name
    TRef<AModelInstance> m_pUnk18; // 0x18: the goggles model
};

#endif
