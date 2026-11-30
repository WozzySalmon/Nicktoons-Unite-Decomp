#ifndef GAME_AWEAPONDOODLEBOB_H
#define GAME_AWEAPONDOODLEBOB_H

#include "game/AWeapon.h"
#include "game/AProjectileDoodleBob.h"
#include "game/TUnk80195C20.h"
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

    virtual TINT Unk7F18BA04();
    virtual void Unk7F18BA0C(TFLOAT a_fDeltaTime);
    virtual void Unk7F18BA10(const TVector4 &a_rDirection, TBOOL a_bUnk);
    virtual void Unk7F18BA14(void *a_pEntity);
    virtual void Unk7F18BA1C();
    virtual void Unk7F18F3D0();

    TFLOAT m_fUnk10; // 0x10
    TINT m_iUnk14;   // 0x14: 0 before a throw, 1 while it flies, 2 when spent
    TINT m_iUnk18;   // 0x18
    AProjectileDoodleBob *m_pUnk1C; // 0x1C: the thrown plane
};

// GCC (with -fno-weak) emits a copy of this inline virtual function in the
// unit that writes the class's vtable, after the static initialiser.
inline TINT AWeaponDoodleBob::Unk7F18BA04() { return 6; }

#endif
