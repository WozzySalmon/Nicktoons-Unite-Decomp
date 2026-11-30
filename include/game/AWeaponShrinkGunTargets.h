#ifndef GAME_AWEAPONSHRINKGUNTARGETS_H
#define GAME_AWEAPONSHRINKGUNTARGETS_H

#include "toshi/Defines.h"
#include "toshi/TClass.h"
#include "toshi/TVector4.h"
#include "game/ANTCharEntity.h"
#include "game/TUnk80195C40.h"
#include "game/TUnk8019599C.h"
#include "game/TUnk801959A0.h"
#include "game/AWeaponFlareGunImpl.h"

// The objects the gun aims at are ANTWorldEntity's: its first vptr is at
// +0x14 (slot 28 gives the aiming radius, slot 33 the target notification,
// slot 41 the boolean test) and TObject's vptr is at +0x18 for GetClass.

// No header for this global yet; address-named placeholder.
class TUnk80195D50 {
public:
    // fn_7F1E0B30 reads only r4-r7 and f1-f4; r8/r9 at its call sites are
    // leftovers (a constant address and a zero), not arguments.
    void Unk7F1E0B30(ANTCharEntity *a_pEntity, TINT a_iUnk, TVector4 *a_pPos, TINT a_iUnk2,
        TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4) __asm__("fn_7F1E0B30");
};

// Static data of the aiming code.
extern TUnk80195D50 *lbl_80195D50 __asm__("lbl_80195D50");
extern TFLOAT lbl_801984EC __asm__("lbl_801984EC");
extern TUINT8 lbl_8019711C __asm__("lbl_8019711C");

// AJellyFishHarvester's TClass is the type test made before aiming.
class AJellyFishHarvester {
public:
    static TClass ms_oClass;
};

#endif
