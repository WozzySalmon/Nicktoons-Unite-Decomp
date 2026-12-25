#ifndef GAME_APROJECTILECOLLISIONFUNCTOR_H
#define GAME_APROJECTILECOLLISIONFUNCTOR_H

#include "toshi/TVector4.h"
#include "game/APropTrigger.h"
#include "game/APropWater.h"
#include "game/ACollisionHitView.h"
#include "game/AFlareCollisionFunctor.h"
#include "game/AProjectile.h"

// The callback passed to the collision query fn_7F063540. It is the same
// interface as AProjectileFlare's callback: main's ACollisionFunctor supplies
// slots 0-3, 5 (fn_7F069900), 6 (fn_7F069940) and the destructor's slot;
// this vtable is at 0x8008C780 and replaces slot 4 with fn_7F18AC54. Its
// own functions are inline and there is no constructor (the original has
// no out-of-line copy of one), so ProDG writes the vtable, the destructor
// and Unk5 as local copies after the static initialiser.
class AProjectileCollisionFunctor : public ACollisionFunctor {
public:
    inline virtual TBOOL HitNonSolidObject(ACollisionObject *a_pHit);
    virtual ~AProjectileCollisionFunctor() {}

    // The spray projectile: its TObject part (at +8) is passed to what it
    // hits.
    AProjectile *m_pProjectile; // 0x4
};

#endif
