#ifndef GAME_TUNK7F1808E0_H
#define GAME_TUNK7F1808E0_H

#include "toshi/TClass.h"
#include "toshi/TObject.h"
#include "game/APropTrigger.h"
#include "game/TUnk7F1808E0Base.h"
#include "game/TUnk7F180558.h"

class AProjectileFlare;

// The callback's vtable has slot 5 and slot 8 replaced. All its virtual
// functions are inline, so it has no key function: its vtable and the copies
// of the destructor and Unk5 are local to AProjectileFlare's unit, emitted
// after the static initialiser, and Unk03 inlines the destructor.
class TUnk7F1808E0 : public TUnk7F1808E0Base {
public:
    inline virtual TBOOL HitNonSolidObject(ACollisionObject *a_pHit);
    virtual ~TUnk7F1808E0() {}

    AProjectileFlare *m_pOwner; // 0x4
};

#endif
