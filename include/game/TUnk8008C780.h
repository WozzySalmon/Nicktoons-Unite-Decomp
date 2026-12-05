#ifndef GAME_TUNK8008C780_H
#define GAME_TUNK8008C780_H

#include "toshi/TVector4.h"
#include "game/APropTrigger.h"
#include "game/APropWater.h"
#include "game/TUnk7F063540.h"
#include "game/TUnk7F1808E0.h"

// The object the callback's word at +4 points at: its vector is at +8, which
// is what fn_7F18AC54 passes to slot 31. Data members only, no spacer base.
class TUnk8008C780InnerData {
public:
    TUINT8 m_aUnk00[8]; // 0x0..0x7
    TVector4 m_vec08;   // 0x8
};

// The callback passed to the collision query fn_7F063540. It is the same
// interface as AProjectileFlare's callback: main's TUnk7F1808E0Base supplies
// slots 0-3, 5 (fn_7F069900) and the destructor's slot; this vtable is at
// 0x8008C780 and replaces slot 4 with fn_7F18AC54 and slot 6 with
// fn_7F069940.
class TUnk8008C780Obj : public TUnk7F1808E0Base {
public:
    virtual TBOOL Unk5(TUnk7F068444 *a_pHit);
    virtual TBOOL Unk7(ANTWorldEntity *a_pEntity) __asm__("Unk7__19TUnk8004FF50DeleterP14ANTWorldEntity");
    virtual ~TUnk8008C780Obj() {}

    TUnk8008C780InnerData *m_pUnk04; // 0x4
};

#endif
