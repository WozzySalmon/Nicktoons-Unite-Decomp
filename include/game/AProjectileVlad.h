#ifndef GAME_APROJECTILEVLAD_H
#define GAME_APROJECTILEVLAD_H

#include "game/AProjectile.h"

class AActor;

// AProjectileVlad is projectile type 0x13: fn_7F16D5C4 allocates 0x90 bytes
// for it, but this view declares only the inherited 0x40-byte AProjectile
// data and the vtable needed for the call. Its vtable is
// lbl_8008A7F0: slots 3-10 are the parent's destructor and Unk03-Unk09
// (fn_7F1730CC, fn_7F173240, fn_7F173CF8, fn_7F174054, fn_7F173DEC,
// fn_7F174020, fn_7F16C714 and fn_7F16C720), and slot 11 is this class's
// Unk7F174A54, which stores the actor at +0x40. The unit that owns the
// class is still the original's code, so no vtable is emitted here.
class AProjectileVlad : public AProjectile {
public:
    AProjectileVlad() __asm__("fn_7F172E68");
    virtual ~AProjectileVlad() __asm__("fn_7F1730CC");

    virtual void Unk7F174A54(AActor *a_pActor) __asm__("fn_7F174A54"); // slot 11
};

#endif
