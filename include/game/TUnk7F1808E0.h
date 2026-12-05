#ifndef GAME_TUNK7F1808E0_H
#define GAME_TUNK7F1808E0_H

#include "toshi/TClass.h"
#include "toshi/TObject.h"
#include "game/APropTrigger.h"
#include "game/TUnk7F1808E0Base.h"
#include "game/TUnk7F180558.h"

class AProjectileFlare;

// The callback's vtable has slot 5 and slot 8 replaced; slot 7 is the copy in
// this unit (fn_7F069940). The two functions defined in this unit's .cpp are
// emitted after its static initialiser.
class TUnk7F1808E0 : public TUnk7F1808E0Base {
public:
    virtual TBOOL Unk5(TUnk7F068444 *a_pHit);
    virtual TBOOL Unk7(ANTWorldEntity *a_pEntity) __asm__("Unk7__19TUnk8004FF50DeleterP14ANTWorldEntity");
    virtual ~TUnk7F1808E0();

    AProjectileFlare *m_pOwner; // 0x4
};

#endif
