#ifndef GAME_AWEAPONDOODLEBOB_H
#define GAME_AWEAPONDOODLEBOB_H

#include "game/AWeapon.h"
#include "game/AProjectileDoodleBob.h"
#include "game/AProjectileManager.h"
#include "toshi/TVector4.h"

// DoodleBob's paper-plane weapon (0x20 bytes). It holds a model, a timer,
// the state of the throw and the plane it has spawned. Its unit is
// src/game/AWeaponDoodleBob.cpp. The virtual functions keep the address names
// from AWeapon.h; the last slot is new in this class.
class AWeaponDoodleBob : public AWeapon {
    TDECLARE_CLASS();

public:
    AWeaponDoodleBob();
    virtual ~AWeaponDoodleBob();

    virtual TINT GetWeaponType();
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void Fire(const TVector4 &a_rDirection, TBOOL a_bUnk);
    virtual void SetOwner(void *a_pEntity);
    virtual void StopCharge();
    virtual void StartCharge();

    TFLOAT m_fChargeTime; // 0x10
    TINT m_iThrowState;   // 0x14: 0 before a throw, 1 while it flies, 2 when spent
    TINT m_iHandBone;   // 0x18
    AProjectileDoodleBob *m_pPlane; // 0x1C: the thrown plane
};

// GCC (with -fno-weak) emits a copy of this inline virtual function in the
// unit that writes the class's vtable, after the static initialiser.
inline TINT AWeaponDoodleBob::GetWeaponType() { return 6; }

#endif
