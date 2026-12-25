#ifndef GAME_AFLARECOLLISIONFUNCTOR_H
#define GAME_AFLARECOLLISIONFUNCTOR_H

#include "toshi/TClass.h"
#include "toshi/TObject.h"
#include "game/APropTrigger.h"
#include "game/ACollisionFunctor.h"
#include "game/ANTWorldEntity.h"

class AProjectileFlare;

// The callback's vtable has slot 5 and slot 8 replaced. All its virtual
// functions are inline, so it has no key function: its vtable and the copies
// of the destructor and HitNonSolidObject are local to AProjectileFlare's unit, emitted
// after the static initialiser, and AProjectileFlare::Update inlines the destructor.
class AFlareCollisionFunctor : public ACollisionFunctor {
public:
    inline virtual TBOOL HitNonSolidObject(ACollisionObject *a_pHit);
    virtual ~AFlareCollisionFunctor() {}

    AProjectileFlare *m_pOwner; // 0x4
};

#endif
